"""build_site.py: assemble the public site, served by GitHub Pages from master/docs at https://ecbrown.github.io/QTAIM/.

The pages are made in rfwb, the research code. A page comes here only after an independent review has passed: its
entry in site.json reads "review": {"status": "passed"}, and its record exists in reviews/. For each such page the build:
- wraps it in a full HTML document (doctype, UTF-8, viewport), because claude.ai supplied the skeleton before;
- replaces the opening quote with the page's neutral question, and applies the page's other exact edits;
- points the shared scripts at docs/assets/, and copies the page's scene files beside it;
- rewrites links between pages to site-relative ones (a link to a page not yet live becomes plain text);
- checks that the scene's agreement test passed in rfwb (Python and JavaScript resolve the scene identically);
- fails if any link to claude.ai, any "Eric", or any missing file remains in the output.

Large data: a page with any data file above site.json's data_host.threshold_bytes fetches all its data from
data_host.base/<slug>/ (Eric's Caddy server), and the build stages those files in upload/<slug>/ instead of docs/. Nothing
is uploaded by the build; tools/upload.py does that, on the maintainer's go. --preview keeps every file local.

--preview builds every page, reviewed or not, into preview/ for local viewing only. It never writes docs/.

Usage: tools/build_site.py [--rfwb ~/src/rfwb] [--preview]
"""
import argparse
import hashlib
import html
import json
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

SKELETON = """<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
{head}
</head>
<body>
{body}
</body>
</html>
"""


def sha(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def git_describe(path):
    try:
        return subprocess.run(["git", "-C", path, "describe", "--always", "--dirty"], capture_output=True, text=True, check=True).stdout.strip()
    except (OSError, subprocess.CalledProcessError):
        return "unknown"


def split_page(src):
    """rfwb's pages are fragments: <title>, <meta>, <link> and <style> first, then <main> and the scripts."""
    i = src.index("<main")
    head, body = src[:i].strip(), src[i:].strip()
    head = re.sub(r'<meta name="claude:[^"]*"[^>]*>\s*', "", head)
    return head, body


def agreement_ok(scene_path):
    """scene.py's agree() writes agreement*.json beside each scene: the back ends must resolve it identically."""
    d, name = os.path.split(scene_path)
    rec = os.path.join(d, name.replace("scene", "agreement", 1))
    if not os.path.exists(rec):
        return False, f"no agreement record for {name}"
    ok = bool(json.load(open(rec)).get("pass"))
    return ok, ("passed" if ok else "failed") + f" ({os.path.basename(rec)})"


def build_page(p, site, rfwb, out_dir, live, preview):
    src = open(os.path.join(rfwb, p["source"]), encoding="utf-8").read()
    problems = []
    # the opening quote becomes the page's neutral question
    quote = re.compile(r"Eric: “[^”]*”\.?\s*")
    n = len(quote.findall(src))
    if p.get("question"):
        if n != 1:
            problems.append(f"expected one opening quote, found {n}")
        src = quote.sub(lambda m: p["question"] + " ", src, count=1)
    elif n:
        problems.append(f"{n} quote(s) but no neutral question in site.json")
    for old, new in p.get("edits", []):
        if src.count(old) != 1:
            problems.append(f"edit not found exactly once: {old[:50]!r}")
        src = src.replace(old, new)
    # links between pages: site-relative when the target is live, plain text otherwise
    by_id = {q["artifact"]: q for q in site["pages"] if q.get("artifact")}

    def relink(m):
        q = by_id.get(m.group(1))
        if q and q["slug"] in live:
            return m.group(0).replace(f"https://claude.ai/artifact/{m.group(1)}", f"../{q['slug']}/").replace(' target="_blank" rel="noopener"', "")
        return f'<span class="unlinked" title="in review">{m.group(2)}</span>'
    src = re.sub(r'<a href="https://claude\.ai/artifact/([A-Za-z0-9]+)"[^>]*>(.*?)</a>', relink, src, flags=re.S)

    def rebare(m):            # a bare URL (e.g. in a JavaScript list of links): the page if live, else its card on the landing page
        q = by_id.get(m.group(1))
        return f"../{q['slug']}/" if (q and q["slug"] in live) else "../#in-review"
    src = re.sub(r'https://claude\.ai/artifact/([A-Za-z0-9]+)', rebare, src)
    # the shared scripts live once, in docs/assets/
    for js in site["shared_js"]:
        src = src.replace(f'src="{js}"', f'src="../assets/{js}"')
    # large data lives on Eric's server: the page fetches it from data_host.base/<slug>/
    host = site.get("data_host") or {}
    sizes = {k: os.path.getsize(os.path.join(rfwb, v)) for k, v in p["files"].items() if os.path.exists(os.path.join(rfwb, v))}
    external = bool(host.get("base")) and not preview and any(sz > host.get("threshold_bytes", 1 << 62) for sz in sizes.values())
    if external:
        n_fetch = len(re.findall(r'fetch\((["`])scene', src))
        if n_fetch == 0:
            problems.append("large data, but no fetch(\"scene… call to redirect")
        src = re.sub(r'fetch\((["`])scene', r'fetch((window.QTAIM_DATA || "") + \1scene', src)
        base = host["base"].rstrip("/") + "/" + p["slug"] + "/"
        src = src.replace("<script>", f'<script>window.QTAIM_DATA = "{base}";</script>\n<script>', 1)
    head, body = split_page(src)
    doc = SKELETON.format(head=head, body=body)
    for bad in ("claude.ai", "Eric"):
        if bad in doc:
            ctx = doc[max(0, doc.index(bad) - 60): doc.index(bad) + 60].replace("\n", " ")
            problems.append(f"{bad!r} remains: …{ctx}…")
    if 'charset="utf-8"' not in doc:
        problems.append("no UTF-8 charset")
    page_dir = os.path.join(out_dir, p["slug"])
    os.makedirs(page_dir, exist_ok=True)
    open(os.path.join(page_dir, "index.html"), "w", encoding="utf-8").write(doc)
    data_dir = os.path.join(ROOT, "upload", p["slug"]) if external else page_dir
    os.makedirs(data_dir, exist_ok=True)
    files = {}
    for published, rel in p["files"].items():
        path = os.path.join(rfwb, rel)
        if not os.path.exists(path):
            problems.append(f"missing scene {rel}")
            continue
        ok, why = agreement_ok(path)
        if not ok:
            problems.append(f"agreement: {why}")
        shutil.copy2(path, os.path.join(data_dir, published))
        files[published] = {"from": rel, "sha256": sha(path), "bytes": sizes.get(published), "agreement": why,
                            "hosted": (host["base"].rstrip("/") + "/" + p["slug"] + "/" + published) if external else "beside the page"}
    for m in re.finditer(r'src="\.\./assets/([^"]+)"', doc):
        if not os.path.exists(os.path.join(out_dir, "assets", m.group(1))):
            problems.append(f"missing asset {m.group(1)}")
    return {"slug": p["slug"], "title": p["title"], "source": p["source"], "files": files, "review": p["review"], "problems": problems}


def landing(site, live, preview):
    tpl = open(os.path.join(ROOT, "site", "index.template.html"), encoding="utf-8").read()
    cards = []
    for g in site["groups"]:
        items = []
        for p in (q for q in site["pages"] if q["group"] == g["id"]):
            is_live = p["slug"] in live
            badge = "preview" if (preview and is_live) else ("live" if is_live else "in review")
            title = f'<a href="{p["slug"]}/">{html.escape(p["title"])}</a>' if is_live else html.escape(p["title"])
            items.append(f'<li class="card {"live" if is_live else "pending"}"><div class="card-top"><h3>{title}</h3>'
                         f'<span class="badge">{badge}</span></div><p>{html.escape(p["card"])}</p></li>')
        cards.append(f'<section class="group"><h2>{html.escape(g["title"])}</h2><ul class="cards">{"".join(items)}</ul></section>')
    coming = "".join(f'<li class="card pending"><div class="card-top"><h3>{html.escape(c["title"])}</h3><span class="badge">coming</span></div>'
                     f'<p>{html.escape(c["card"])}</p></li>' for c in site["coming"])
    return tpl.replace("{{GROUPS}}", "".join(cards)).replace("{{COMING}}", coming)


def load_local():
    """This machine's values, kept out of git: the link ids the source pages use for each other, and the folder the data
    host serves. Start from site.local.example.json."""
    path = os.path.join(ROOT, "site.local.json")
    if not os.path.exists(path):
        sys.exit("site.local.json is missing: it holds this machine's link ids and data folder (copy site.local.example.json)")
    return json.load(open(path, encoding="utf-8"))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--rfwb", default=os.path.expanduser("~/src/rfwb"))
    ap.add_argument("--preview", action="store_true", help="build every page into preview/ (local viewing only)")
    args = ap.parse_args()
    site = json.load(open(os.path.join(ROOT, "site.json"), encoding="utf-8"))
    ids = load_local().get("artifacts", {})
    for p in site["pages"]:
        p["artifact"] = ids.get(p["slug"])
    passed = [p for p in site["pages"] if p["review"]["status"] == "passed"]
    for p in passed:
        if not os.path.exists(os.path.join(ROOT, p["review"]["record"])):
            sys.exit(f"{p['slug']}: review marked passed but {p['review']['record']} is missing")
    chosen = site["pages"] if args.preview else passed
    live = {p["slug"] for p in chosen}
    out_dir = os.path.join(ROOT, "preview" if args.preview else "docs")
    if os.path.isdir(out_dir):
        shutil.rmtree(out_dir)
    os.makedirs(os.path.join(out_dir, "assets"))
    open(os.path.join(out_dir, ".nojekyll"), "w").close()
    for js in site["shared_js"]:
        shutil.copy2(os.path.join(args.rfwb, "tools", "research", "web", js), os.path.join(out_dir, "assets", js))
    if not args.preview and os.path.isdir(os.path.join(ROOT, "upload")):
        shutil.rmtree(os.path.join(ROOT, "upload"))
    built = [build_page(p, site, args.rfwb, out_dir, live, args.preview) for p in chosen]
    open(os.path.join(out_dir, "index.html"), "w", encoding="utf-8").write(landing(site, live, args.preview))
    manifest = {"site": site["url"], "rfwb": git_describe(args.rfwb), "qtaim": git_describe(ROOT), "preview": args.preview,
                "assets": {js: sha(os.path.join(out_dir, "assets", js)) for js in site["shared_js"]}, "pages": built}
    json.dump(manifest, open(os.path.join(out_dir, "manifest.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    bad = [(b["slug"], pr) for b in built for pr in b["problems"]]
    for slug, pr in bad:
        print(f"PROBLEM {slug}: {pr}")
    print(f"{'preview' if args.preview else 'docs'}: {len(built)} page(s) built, {len(site['pages']) - len(passed)} awaiting review; "
          f"rfwb {manifest['rfwb']}; {len(bad)} problem(s)")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
