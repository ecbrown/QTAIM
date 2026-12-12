"""build_site.py: assemble the public site, served by GitHub Pages from master/docs at https://ecbrown.github.io/QTAIM/.

The site is organized as a multi-section landing portal (/) linking to dedicated section pages (/introduction/, /iqa/,
/ladder/, /research/, /commentary/, /essays/, /questions/, /background/, /library/) while preserving flat /<slug>/ URLs for every
article and interactive study.

Two page origins are supported:
- "rfwb": reviewed interactive studies reproduced from the local public bundle. Pass --rfwb to refresh a build
  from the originating study sources and their scene data;
- "qtaim": foundational math/prose articles authored in site/articles/<slug>.html using native MathML.

Static diagrams redrawn with TikZ live in site/figures/ (see tools/build_figures.py). The build only copies their
committed SVGs into the pages, so it needs no TeX.

Static article assets under site/assets/ are copied into docs/assets/ and preview/assets/. Fonts and third-party
scripts are served from there (see the PROVENANCE.txt files); the build fails if a page loads anything from another
host. The one exception is data fetched from data_host.base; hyperlinks are not loads.

Every page (both "rfwb" and "qtaim") goes live in docs/ only after an independent review has passed ("review.status" ==
"passed" with a corresponding record in reviews/<slug>.md). --preview builds every available page into preview/ for
local inspection without touching docs/.

Usage: tools/build_site.py [--preview] [--rfwb /path/to/research-checkout]
"""
import argparse
import hashlib
import html
import html.parser
import json
import os
import posixpath
import re
import shutil
import subprocess
import sys
import xml.etree.ElementTree as ET
import zipfile

from build_text_site import build_text_site

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

FONT_LINK = '<link rel="stylesheet" href="../assets/fonts/fonts.css">\n'
FONT_SERVICE_LINK = re.compile(r'<link\b[^>]*\bhref="https://fonts\.(?:googleapis|gstatic)\.com[^>]*>\n?')

# scripts that page sources name on another host, and the copy the site serves instead (under site/assets/)
VENDORED = {
    "https://cdnjs.cloudflare.com/ajax/libs/KaTeX/0.16.9/katex.min.js": "vendor/katex-0.16.9/katex.min.js",
    "https://cdnjs.cloudflare.com/ajax/libs/three.js/r128/three.min.js": "vendor/three-0.128.0/three.min.js",
}

REMOTE = re.compile(r"\s*(?:(?:https?|wss?):)?//", re.I)
CSS_LOAD = re.compile(r"""(?:url\(\s*["']?|@import\s+["'])\s*((?:https?:)?//[^"')\s]+)""", re.I)
JS_LOAD = re.compile(r"""(\bfetch\s*\(|\bimportScripts\s*\(|\bimport\s*\(?|\bfrom\s|\bnew\s+(?:Shared)?Worker\s*\(|"""
                     r"""\bnew\s+(?:WebSocket|EventSource)\s*\(|\bsendBeacon\s*\(|\.src\s*=|\bQTAIM_DATA\s*=)"""
                     r"""\s*["'`]((?:(?:https?|wss?):)?//[^"'`\s]+)""")

SITE_CSS = """
:root { --body: Georgia, "Noto Serif", "Times New Roman", serif; --display: var(--body); }
.site-nav { max-width: var(--reading-width, 1120px); margin: 0 auto 22px auto; padding: 10px 14px; background: var(--surface);
  border: 1px solid var(--rule); border-radius: 10px; display: flex; flex-wrap: wrap; align-items: center;
  justify-content: space-between; gap: 8px 16px; font-family: var(--display); font-size: 13.5px; }
.site-nav .nav-brand { font-weight: 600; color: var(--fg); text-decoration: none; letter-spacing: -0.01em; }
.site-nav .nav-brand:hover { text-decoration: underline; }
.site-nav .nav-links { display: flex; flex-wrap: wrap; gap: 4px 6px; align-items: center; }
.site-nav .nav-links a { color: var(--muted); text-decoration: none; padding: 4px 9px; border-radius: 999px; font-weight: 500; }
.site-nav .nav-links a:hover { color: var(--fg); background: var(--inset); }
.site-nav .nav-links a[aria-current="page"] { color: var(--fg); background: var(--chip); font-weight: 600; }
.site-crumb { max-width: var(--reading-width, 1120px); margin: -12px auto 18px auto; padding: 0 4px; font: 500 12.5px var(--mono); color: var(--muted); }
.site-crumb a { color: var(--cm); text-decoration: none; }
.site-crumb a:hover { text-decoration: underline; }
@media (max-width: 600px) {
  main { grid-template-columns: minmax(0, 1fr); }
  main .panel, main .pair, main .pair2, main .col { grid-template-columns: minmax(0, 1fr); }
  main .col p:has(> math) { overflow-x: auto; }
  .controls label, .slider-wrap { max-width: 100%; min-width: 0; flex-wrap: wrap; }
  .slider-wrap input[type="range"] { min-width: 0; }
}
""".strip()

SKELETON = """<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="color-scheme" content="light dark">
<meta name="darkreader-lock">
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 32 32'%3E%3Ccircle cx='11' cy='16' r='5' fill='%236a3fb0'/%3E%3Ccircle cx='21' cy='16' r='5' fill='%232459a6'/%3E%3Cline x1='16' y1='4' x2='16' y2='28' stroke='%23d08a2e' stroke-width='2.4'/%3E%3C/svg%3E">
{head}
<style>{site_css}</style>
</head>
<body>
{site_nav}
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


def zoo_scene_inventory(catalogue, scenes, details, data_url):
    """Summarize scene availability from validated records for text browsers."""
    by_id = {row["case"]: row for row in scenes}
    lines = [f"DIRAC Zoo scene availability ({len(scenes)} cases)",
             "Case inputs, archive locations, and raw basin values are in cases.txt.",
             "Reflection counts use the recorded geometry centers, including embedding centers where present.",
             "Sampled density reflection is listed separately.", ""]
    for case in catalogue:
        case_id = case["case"]
        row = by_id[case_id]
        detail = details.get(case_id, {})
        analysis = case.get("analysis") or {}
        if analysis:
            topology = f"basin replay ({analysis['status'].replace('_', ' ')})"
        elif graph := row.get("topology_status"):
            flags = graph["search_flags"]
            status = " with search warning" if graph["status"] == "topology_with_warning" else ""
            topology = f"topology-only replay{status}, flags {flags}, Euler {graph['euler']}"
        else:
            topology = "unavailable"
        geometry = row["geometry_status"]["status"].replace("_", " ")
        ias = row["ias"]["status"].replace("_", " ")
        planes = detail.get("planes", [])
        contours = str(len(planes)) if planes else row["planes_status"]["status"].replace("_", " ")
        lines.extend([f"{case_id} {case['label']}", f"  Geometry: {geometry} | Graph: {topology}",
                      f"  IAS: {ias} | Density slices: {contours}"])
        if planes:
            lines.append(f"  Density field: {planes[0]['field']} ({planes[0]['unit']})")
        mirrors = len(detail.get("symmetry_planes", []))
        families = len(detail.get("symmetry_plane_families", []))
        reflected_slices = [item["plane"] for item in detail.get("plane_symmetry_annotations", [])
                            if item["density"]["status"] == "sampled_agreement_within_tolerance"]
        if mirrors or families:
            lines.append(f"  Geometry mirror planes: {mirrors} | Continuous mirror families: {families}")
        if reflected_slices:
            lines.append("  Sampled density reflection: " + ", ".join(reflected_slices))
        if "detail_file" in row:
            lines.append("  Scene data: " + data_url + row["detail_file"])
        lines.append("")
    return "\n".join(lines)


def load_zoo_cache(page, data_host, slug, site_url):
    """Validate the small frozen catalogue and immutable hosted ZIP descriptor."""
    cache = page.get("data_cache") or {}
    required = ("cases_json", "cases_json_sha256", "cases_txt", "cases_txt_sha256", "bundle")
    missing = [name for name in required if name not in cache]
    if missing:
        sys.exit(f"{slug}: site.json data_cache is missing {', '.join(missing)}")
    files = {}
    descriptors = ["cases_json", "cases_txt"]
    if "scenes_json" in cache or "scenes_json_sha256" in cache:
        if not all(key in cache for key in ("scenes_json", "scenes_json_sha256")):
            sys.exit(f"{slug}: the 3D scene cache requires its filename and SHA-256")
        descriptors.append("scenes_json")
    for name in descriptors:
        digest_name = name + "_sha256"
        path = os.path.join(ROOT, cache[name])
        if not os.path.isfile(path):
            sys.exit(f"{slug}: frozen cache file is missing: {cache[name]}")
        actual = sha(path)
        if actual != cache[digest_name]:
            sys.exit(f"{slug}: frozen cache hash mismatch for {cache[name]}: {actual}")
        files[name] = path
    bundle = cache["bundle"]
    filename = bundle.get("filename")
    bundle_sha = bundle.get("sha256")
    bundle_bytes = bundle.get("bytes")
    bundle_url = bundle.get("url")
    if not filename or os.path.basename(filename) != filename:
        sys.exit(f"{slug}: invalid frozen ZIP filename")
    if not isinstance(bundle_bytes, int) or bundle_bytes < 1:
        sys.exit(f"{slug}: invalid frozen ZIP byte count")
    if not re.fullmatch(r"[0-9a-f]{64}", str(bundle_sha or "")):
        sys.exit(f"{slug}: invalid frozen ZIP SHA-256")
    host_base = (data_host or {}).get("base")
    expected_url = (host_base.rstrip("/") + "/" + slug.strip("/") + "/" + filename) if host_base else None
    if not expected_url or bundle_url != expected_url:
        sys.exit(f"{slug}: frozen ZIP URL must match data_host.base and page slug ({expected_url})")
    try:
        catalogue = json.load(open(files["cases_json"], encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        sys.exit(f"{slug}: frozen case catalogue is invalid: {exc}")
    if catalogue.get("data_bundle") != filename:
        sys.exit(f"{slug}: catalogue names {catalogue.get('data_bundle')!r}, expected {filename!r}")
    scene_details = {}
    scenes_txt = None
    if "scenes_json" in files:
        try:
            with open(files["scenes_json"], encoding="utf-8") as source:
                scenes = json.load(source)
            if scenes["schema"] != "aim.dirac-zoo.scenes.v1":
                raise ValueError("unexpected 3D scene schema")
            if scenes["catalogue_sha256"] != cache["cases_json_sha256"]:
                raise ValueError("3D scenes target a different catalogue")
            scene_ids = [row["case"] for row in scenes["cases"]]
            case_ids = [row["case"] for row in catalogue["cases"]]
            if len(scene_ids) != len(set(scene_ids)) or set(scene_ids) != set(case_ids):
                raise ValueError("the scene cache must account for every catalogue case exactly once")
            details = {}
            for row in scenes["cases"]:
                if "detail_file" not in row and "detail_sha256" not in row:
                    continue
                case_id = row["case"]
                relative = row["detail_file"]
                if not re.fullmatch(r"[0-9]+", case_id) or relative != f"scenes/{case_id}.json":
                    raise ValueError(f"{case_id}: invalid scene detail path")
                detail_source = os.path.join(os.path.dirname(files["scenes_json"]), *relative.split("/"))
                if sha(detail_source) != row["detail_sha256"]:
                    raise ValueError(f"{case_id}: scene detail hash mismatch")
                with open(detail_source, encoding="utf-8") as source:
                    detail = json.load(source)
                if (detail["schema"] != "aim.dirac-zoo.scene.v1" or detail["case"] != case_id
                        or detail["catalogue_sha256"] != cache["cases_json_sha256"]):
                    raise ValueError(f"{case_id}: scene detail points to a different case or catalogue")
                scene_details[relative] = detail_source
                details[case_id] = detail
            scene_data_url = site_url.rstrip("/") + "/" + slug.strip("/") + "/data/"
            scenes_txt = zoo_scene_inventory(catalogue["cases"], scenes["cases"], details, scene_data_url)
        except (OSError, KeyError, TypeError, ValueError) as exc:
            sys.exit(f"{slug}: frozen 3D scene cache is invalid: {exc}")
    return {
        **files,
        "cases_json_sha256": cache["cases_json_sha256"],
        "cases_txt_sha256": cache["cases_txt_sha256"],
        "scene_details": scene_details,
        "scenes_txt": scenes_txt,
        "bundle": {"filename": filename, "url": bundle_url, "sha256": bundle_sha, "bytes": bundle_bytes},
    }


def set_zoo_bundle_url(html_path, bundle):
    """Point the download link and viewer at the configured immutable ZIP URL."""
    with open(html_path, encoding="utf-8") as source:
        article = source.read()
    download_url = bundle["url"]
    article, n_links = re.subn(
        r'(<a\b(?=[^>]*\sid=["\']download-data["\'])[^>]*\shref=["\'])[^"\']*(["\'])',
        lambda match: match.group(1) + html.escape(download_url, quote=True) + match.group(2),
        article,
        count=1,
        flags=re.I | re.S,
    )
    if n_links != 1:
        sys.exit("zoo/dirac is missing its static #download-data link")
    data_base = download_url.rsplit("/", 1)[0] + "/"
    inject = f"<script>window.QTAIM_DIRAC_DATA = {json.dumps(data_base)};</script>\n"
    marker = '<script src="../../assets/dirac-zoo.js"></script>'
    if article.count(marker) != 1:
        sys.exit("zoo/dirac is missing its static viewer script")
    article = article.replace(marker, inject + marker, 1)
    with open(html_path, "w", encoding="utf-8") as output:
        output.write(article)


def load_conventions():
    conv_path = os.path.join(ROOT, "CONVENTIONS.md")
    if not os.path.exists(conv_path):
        sys.exit("CONVENTIONS.md is missing at repository root")
    raw = open(conv_path, encoding="utf-8").read()
    m = re.search(
        r"<!--\s*QTAIM_CONVENTIONS_JSON_BEGIN\s*-->\s*```json\s*(\{.*?\})\s*```\s*<!--\s*QTAIM_CONVENTIONS_JSON_END\s*-->",
        raw,
        flags=re.S,
    )
    if not m:
        sys.exit("CONVENTIONS.md is missing valid QTAIM_CONVENTIONS_JSON_BEGIN/END block")
    spec = json.loads(m.group(1))
    if spec.get("schema") != "qtaim.conventions.v1":
        sys.exit(f"Unexpected conventions schema: {spec.get('schema')!r}")
    if spec.get("triple_stack", {}).get("notebook_forbidden_in_source"):
        for sdir in ("include", "src", "wolfram", "site", "tools", "tests", "examples"):
            dpath = os.path.join(ROOT, sdir)
            if os.path.isdir(dpath):
                for rdir, _, fnames in os.walk(dpath):
                    for fn in fnames:
                        if fn.endswith(".nb"):
                            sys.exit(f"CONVENTIONS violation: Wolfram Notebook {os.path.join(rdir, fn)} forbidden in source tree")
    return spec, sha(conv_path)


def git_describe(path):
    try:
        r = subprocess.run(["git", "-C", path, "describe", "--always"],
                           capture_output=True, text=True, check=True)
        st = subprocess.run(["git", "-C", path, "status", "--porcelain", "--untracked-files=no"],
                            capture_output=True, text=True, check=True)
        changed = [ln[3:] for ln in st.stdout.splitlines() if not ln[3:].strip().startswith("docs/status/")]
        return (r.stdout.strip() or "unknown") + ("-dirty" if changed else "")
    except (OSError, subprocess.CalledProcessError):
        return "unknown"


def serve_vendored(src):
    """Point <script> tags that name a vendored file on another host at the site's own copy. The integrity, crossorigin
    and referrerpolicy attributes belonged to the remote load and are dropped. Any other URL is left for external_loads."""
    def repl(m):
        tag = m.group(0)
        for url, local in VENDORED.items():
            new, n = re.subn(r"""(\ssrc\s*=\s*["'])""" + re.escape(url) + r"""(?=["'])""", rf"\g<1>../assets/{local}", tag)
            if n:
                return re.sub(r"""\s(?:integrity|crossorigin|referrerpolicy)(?:\s*=\s*(?:"[^"]*"|'[^']*'|[^\s>]+))?(?=[\s/>])""",
                              "", new)
        return tag
    return re.sub(r"""<script\b(?:[^>"']|"[^"]*"|'[^']*')*>""", repl, src)


def script_loads(text, data_base):
    return [url for how, url in JS_LOAD.findall(text)
            if not (data_base and url.startswith(data_base) and how.startswith(("fetch", "QTAIM_DATA")))]


class LoadFinder(html.parser.HTMLParser):
    """Collect what a browser would fetch from another host for this document. <a> and <area> are hyperlinks."""

    def __init__(self, data_base):
        super().__init__()
        self.data_base, self.found, self.inside = data_base, [], None

    def handle_starttag(self, tag, attrs):
        a = {k: v or "" for k, v in attrs}
        if tag in ("script", "style"):
            self.inside = tag
        names = ["src", "poster", "background"]
        if tag == "link":
            if not set(a.get("rel", "").lower().split()) & {"canonical", "alternate", "author", "license", "next", "prev"}:
                names += ["href", "imagesrcset"]
        elif tag not in ("a", "area"):
            names += ["href", "xlink:href", "srcset"]
        if tag == "object":
            names.append("data")
        for k in names:
            values = a.get(k, "").split(",") if k.endswith("srcset") else [a.get(k, "")]
            self.found += [v.split()[0] for v in values if REMOTE.match(v)]
        if tag == "meta" and a.get("http-equiv", "").lower() == "refresh":
            self.found += re.findall(r"""url\s*=\s*["']?((?:https?:)?//[^"'\s]+)""", a.get("content", ""), flags=re.I)
        self.found += CSS_LOAD.findall(a.get("style", ""))

    def handle_endtag(self, tag):
        if tag == self.inside:
            self.inside = None

    def handle_data(self, data):
        if self.inside == "style":
            self.found += CSS_LOAD.findall(data)
        elif self.inside == "script":
            self.found += script_loads(data, self.data_base)
            if re.match(r'\s*\{\s*"(?:imports|scopes)"', data):
                self.found += re.findall(r'"((?:https?:)?//[^"]+)"', data)


def external_loads(out_dir, data_base):
    """(file, URL) for every load from another host in the built pages, style sheets, scripts and SVG files. Scripts
    are searched for URLs written literally in a loading call; a URL assembled at run time is not seen."""
    found = []
    for folder, _, names in sorted(os.walk(out_dir)):
        for name in sorted(names):
            ext = os.path.splitext(name)[1].lower()
            if ext not in (".html", ".svg", ".css", ".js", ".mjs"):
                continue
            path = os.path.join(folder, name)
            text = open(path, encoding="utf-8").read()
            if ext == ".css":
                urls = CSS_LOAD.findall(text)
            elif ext in (".js", ".mjs"):
                urls = script_loads(text, data_base)
            else:
                finder = LoadFinder(data_base)
                finder.feed(text)
                finder.close()
                urls = finder.found
            found += [(os.path.relpath(path, out_dir), url) for url in urls]
    return found


def split_page(src):
    """Pages are HTML fragments: <title>, <meta>, <link> and <style> first, then <main> and optional scripts."""
    i = src.index("<main")
    head, body = src[:i].strip(), src[i:].strip()
    head = re.sub(r'<meta name="claude:[^"]*"[^>]*>\s*', "", head)
    return head, body


def _bold_math_char(ch):
    o = ord(ch)
    if 0x41 <= o <= 0x5A:
        return chr(0x1D400 + (o - 0x41))
    if 0x61 <= o <= 0x7A:
        return chr(0x1D41A + (o - 0x61))
    if 0x30 <= o <= 0x39:
        return chr(0x1D7CE + (o - 0x30))
    if 0x0391 <= o <= 0x03A9:
        return chr(0x1D6A8 + (o - 0x0391))
    if 0x03B1 <= o <= 0x03C9:
        return chr(0x1D6C2 + (o - 0x03B1))
    if ch == "∇":
        return "𝛁"
    if ch == "∂":
        return "𝛛"
    return ch


def upgrade_mathml_bold(src):
    """Convert deprecated MathML <mi/mn mathvariant='bold'>x</mi/mn> to W3C MathML Core Unicode Mathematical Bold."""
    def repl(m):
        tag, inner = m.group(1), m.group(2)
        converted = "".join(_bold_math_char(c) for c in inner)
        if converted != inner:
            return f"<{tag}>{converted}</{tag}>"
        return m.group(0)
    return re.sub(r'<(mi|mn)\s+mathvariant="bold">([^<]+)</\1>', repl, src)


def route_prefix(slug):
    return "../" * len([part for part in slug.strip("/").split("/") if part])


def render_nav(site, active_section=None, prefix="", crumb=None, text_slug=None, glossary=None):
    links = []
    sections = {sec["id"]: sec for sec in site["sections"]}
    for sid in site["navigation"]:
        sec = sections[sid]
        cur = ' aria-current="page"' if sec["id"] == active_section else ""
        links.append(f'<a href="{prefix}{sec["slug"]}/"{cur}>{html.escape(sec["nav"])}</a>')
    links.append(f'<a href="{prefix}first-principles/">First Principles</a>')
    if glossary:
        links.append(f'<a href="{prefix}{glossary}/">Glossary</a>')
    if text_slug:
        links.append(f'<a href="{prefix}text/{text_slug}/">Text version</a>')
    else:
        links.append(f'<a href="{prefix}text/">Text edition</a>')
    home_cur = ' aria-current="page"' if active_section == "home" else ""
    nav = (f'<nav class="site-nav" aria-label="Site sections">'
           f'<a class="nav-brand" href="{prefix or "./"}"{home_cur}>AIM</a>'
           f'<div class="nav-links">{"".join(links)}</div></nav>')
    if crumb:
        sec_slug, sec_title = crumb
        nav += f'\n<div class="site-crumb"><a href="{prefix}{sec_slug}/">← {html.escape(sec_title)}</a></div>'
    return nav


def edition_nav(site, page, live):
    sec = next((section for section in site["sections"] if section["id"] == page.get("section")), None)
    crumb = (sec["slug"], sec["title"]) if sec else None
    glossary = site.get("glossary")
    return render_nav(site, active_section=page.get("section"), prefix=route_prefix(page["slug"]), crumb=crumb,
                      text_slug=page["slug"], glossary=glossary if glossary in live else None)


def unpack_reviewed_study(archive, record, page, out_dir, site, live):
    slug = page["slug"]
    if not record or record["review"] != page["review"] or record["source"] != page["source"]:
        return {"slug": slug, "review": page["review"], "files": {},
                "problems": ["missing or out-of-date reviewed study snapshot"]}
    review_path = os.path.join(ROOT, page["review"]["record"])
    if record["review_record_sha256"] != sha(review_path):
        return {**record, "problems": ["review record changed since the study snapshot was made"]}
    studio_dir = os.path.join(out_dir, slug)
    os.makedirs(studio_dir, exist_ok=True)
    for name, digest in record["archive_files"].items():
        if not name or "/" in name or "\\" in name or name in (".", ".."):
            raise ValueError(f"Invalid reviewed-web archive file: {name!r}")
        target_path = os.path.join(studio_dir, name)
        with archive.open(f"{slug}/{name}") as source, open(target_path, "wb") as target:
            shutil.copyfileobj(source, target)
        if sha(target_path) != digest:
            return {**record, "problems": [f"reviewed study file checksum mismatch: {name}"]}

    # Carry the science, figures, and default scene through verbatim. A fresh outer
    # navigation connects the frozen article to the current edition.
    page_path = os.path.join(studio_dir, "index.html")
    if not os.path.isfile(page_path):
        return {**record, "problems": ["reviewed study snapshot has no article"]}
    with open(page_path, encoding="utf-8") as source:
        doc = source.read()
    head, body_mark, body = doc.partition("<body>\n")
    nav_pattern = re.compile(r'\A<nav class="site-nav"[^>]*>.*?</nav>(?:\s*<div class="site-crumb">.*?</div>)?', re.S)
    body, changed = nav_pattern.subn(lambda _: edition_nav(site, page, live), body, count=1)
    if not body_mark or changed != 1:
        return {**record, "problems": ["reviewed study snapshot has no recognizable site navigation"]}
    with open(page_path, "w", encoding="utf-8") as target:
        target.write(head + body_mark + body)
    return {**record, "section": page.get("section"), "title": page["title"]}


def prerender_scene_page(index_path, out_dir, scene_json_path):
    """Pre-render default-state SVGs, buttons, and tables into static HTML so graphs appear at t=0ms even without JS/fetch."""
    jsdom_pkg = "/home/ecbrown/.hermes/hermes-agent/package.json"
    if not os.path.exists(jsdom_pkg):
        return
    script = r"""
const fs = require("node:fs");
const path = require("node:path");
const { createRequire } = require("node:module");
const requirePkg = createRequire(process.argv[1]);
const { JSDOM } = requirePkg("jsdom");

const [indexPath, assetsDir, scenePath] = process.argv.slice(2);
const html = fs.readFileSync(indexPath, "utf8");
const sceneJson = JSON.parse(fs.readFileSync(scenePath, "utf8"));
const sceneRenderJs = fs.readFileSync(path.join(assetsDir, "scene-render.js"), "utf8");
const rfwbViewsJs = fs.readFileSync(path.join(assetsDir, "rfwb-views.js"), "utf8");
const toyViewsPath = path.join(assetsDir, "toy-views.js");
const toyViewsJs = fs.existsSync(toyViewsPath) ? fs.readFileSync(toyViewsPath, "utf8") : "";

const dom = new JSDOM(html, { runScripts: "outside-only", url: "https://ecbrown.github.io/QTAIM/page/" });
const { window } = dom;
window.__QTAIM_SCENE = sceneJson;
window.fetch = async () => ({ ok: true, json: async () => sceneJson });
window.ResizeObserver = class { observe() {} unobserve() {} disconnect() {} };
window.HTMLCanvasElement.prototype.getContext = () => ({
  setTransform() {}, clearRect() {}, beginPath() {}, closePath() {}, moveTo() {}, lineTo() {},
  quadraticCurveTo() {}, bezierCurveTo() {}, stroke() {}, arc() {}, rect() {}, fill() {},
  fillText() {}, fillRect() {}, strokeRect() {}, save() {}, restore() {}, clip() {},
  setLineDash() {}, translate() {}, scale() {}, rotate() {},
  measureText: () => ({ width: 0 }),
  createImageData: (w, h) => ({ data: new Uint8ClampedArray(Math.max(1, (w || 1) * (h || 1) * 4)) }),
  putImageData() {}
});
window.eval(sceneRenderJs);
window.eval(rfwbViewsJs);
if (toyViewsJs) window.eval(toyViewsJs);
const scripts = [...window.document.querySelectorAll("script:not([src])")];
for (const s of scripts) window.eval(s.textContent);

setTimeout(() => {
  const sp = window.document.getElementById("space3d");
  const pDef = (sceneJson.parameters || []).find(p => p.name === "r_index");
  const pts = sceneJson.tables && Array.isArray(sceneJson.tables.points) ? sceneJson.tables.points : null;
  if (sp && window.RfwbScene && pDef && pts) {
    sp.innerHTML = "";
    const rIdx = Number.isInteger(pDef.default) ? pDef.default : 0;
    const pt = pts[rIdx] || pts[0];
    const centerZ = pt && Number.isFinite(pt.R) ? 0.5 * pt.R : 0.0;
    const prims = window.RfwbScene.resolve(sceneJson, "space", { r_index: rIdx });
    const W = 520, H = 390, yaw = -0.62, pitch = 0.36;
    const span = Math.max(5.5, centerZ * 2 + 4.4);
    const scale = (Math.min(W, H) / span) * 0.92;
    const cy = Math.cos(yaw), sy = Math.sin(yaw), cp = Math.cos(pitch), spc = Math.sin(pitch);
    const proj = (x, y, z) => {
      const cz = z - centerZ;
      const x1 = cy * cz + sy * x, z1 = -sy * cz + cy * x;
      const y2 = cp * y - spc * z1, z2 = spc * y + cp * z1;
      const persp = 18 / Math.max(6, 18 - z2 * 0.35);
      return [(W * 0.5 + x1 * scale * persp).toFixed(1), (H * 0.5 - y2 * scale * persp).toFixed(1)];
    };
    const NS = "http://www.w3.org/2000/svg";
    const svg = window.document.createElementNS(NS, "svg");
    svg.setAttribute("viewBox", `0 0 ${W} ${H}`);
    svg.setAttribute("style", "width:100%;height:100%;display:block");
    const addPath = (d, stroke, sw, op) => {
      const el = window.document.createElementNS(NS, "path");
      el.setAttribute("d", d); el.setAttribute("fill", "none");
      el.setAttribute("stroke", stroke); el.setAttribute("stroke-width", sw);
      if (op < 1) el.setAttribute("stroke-opacity", op);
      svg.appendChild(el);
    };
    const contours = prims.filter(p => p.kind === "polyline" && p.role === "contour");
    const pick = [contours[1] || contours[0], contours[6] || contours[contours.length - 1]].filter(Boolean);
    pick.forEach((c, ic) => {
      for (let k = 0; k < 12; k++) {
        const ang = (k / 12) * Math.PI * 2;
        const d = "M" + c.points.map(q => proj(q[1] * Math.cos(ang), q[1] * Math.sin(ang), q[0]).join(" ")).join(" L");
        addPath(d, "var(--iso2)", 0.9, ic === 0 ? 0.28 : 0.48);
      }
    });
    const surf = prims.find(p => p.kind === "polyline" && p.role === "surface");
    if (surf && surf.points.length > 1) {
      const step = Math.max(1, Math.floor(surf.points.length / 7));
      for (let ir = step; ir < surf.points.length; ir += step) {
        const [tz, sr] = surf.points[ir];
        const pts = [];
        for (let k = 0; k <= 40; k++) {
          const ang = (k / 40) * Math.PI * 2;
          pts.push(proj(sr * Math.cos(ang), sr * Math.sin(ang), tz).join(" "));
        }
        addPath("M" + pts.join(" L"), "var(--ias)", 1.35, 0.74);
      }
      for (let k = 0; k < 8; k++) {
        const ang = (k / 8) * Math.PI * 2;
        addPath("M" + surf.points.map(q => proj(q[1] * Math.cos(ang), q[1] * Math.sin(ang), q[0]).join(" ")).join(" L"), "var(--ias)", 1.35, 0.74);
      }
    }
    const bpath = prims.find(p => p.kind === "polyline" && p.role === "bond-path");
    if (bpath && bpath.points.length > 1) {
      addPath("M" + bpath.points.map(q => proj(q[1], 0, q[0]).join(" ")).join(" L"), "var(--fg)", 2.6, 1);
    }
    for (const q of prims.filter(x => x.kind === "point")) {
      const [px, py] = proj(q.at[1], 0, q.at[0]);
      if (q.role === "nucleus") {
        const c = window.document.createElementNS(NS, "circle");
        c.setAttribute("cx", px); c.setAttribute("cy", py); c.setAttribute("r", q.label === "He" ? "7.2" : "6");
        c.setAttribute("fill", q.label === "He" ? "var(--atom)" : "var(--fg)");
        svg.appendChild(c);
        const t = window.document.createElementNS(NS, "text");
        t.setAttribute("x", String(Number(px) - 6)); t.setAttribute("y", String(Number(py) - 11));
        t.setAttribute("fill", "var(--fg)"); t.setAttribute("font-size", "13"); t.setAttribute("font-weight", "600");
        t.textContent = q.label || "";
        svg.appendChild(t);
      } else if (q.role === "cp-bond") {
        const r = window.document.createElementNS(NS, "rect");
        r.setAttribute("x", String(Number(px) - 4.5)); r.setAttribute("y", String(Number(py) - 4.5));
        r.setAttribute("width", "9"); r.setAttribute("height", "9"); r.setAttribute("fill", "var(--charge)");
        svg.appendChild(r);
      }
    }
    sp.appendChild(svg);
  }
  fs.writeFileSync(indexPath, dom.serialize());
}, 20);
"""
    subprocess.run(
        ["node", "-e", script, jsdom_pkg, index_path, os.path.join(out_dir, "assets"), scene_json_path],
        check=True,
    )


def agreement_ok(scene_path):
    """scene.py's agree() writes agreement*.json beside each scene: the back ends must resolve it identically."""
    d, name = os.path.split(scene_path)
    rec = os.path.join(d, name.replace("scene", "agreement", 1))
    if not os.path.exists(rec):
        return False, f"no agreement record for {name}"
    ok = bool(json.load(open(rec, encoding="utf-8")).get("pass"))
    return ok, ("passed" if ok else "failed") + f" ({os.path.basename(rec)})"


def replace_figures(slug, src, problems):
    """Swap the static inline SVGs listed in site/figures/figures.json for their committed TikZ redrawings.

    An entry identifies the original by the SHA-256 of its whole <svg> element in the page source, so a corrected
    original stops the build instead of being hidden behind a stale redrawing. SVGs inside scripts are not considered."""
    manifest_path = os.path.join(ROOT, "site", "figures", "figures.json")
    if not os.path.exists(manifest_path):
        return src
    entries = [f for f in json.load(open(manifest_path, encoding="utf-8"))["figures"] if f["page"] == slug]
    if not entries:
        return src
    parts = re.split(r"(<script\b.*?</script>)", src, flags=re.S)
    found = [(i, m) for i in range(0, len(parts), 2) for m in re.finditer(r"<svg\b.*?</svg>", parts[i], flags=re.S)]
    swaps = {}
    for f in entries:
        hits = [(i, m) for i, m in found if hashlib.sha256(m.group(0).encode("utf-8")).hexdigest() == f["sha256"]]
        if len(hits) != 1:
            sys.exit(f"{slug}: figure {f['name']} matches {len(hits)} SVGs ({f.get('original_aria') or 'no aria-label'}); "
                     f"update {os.path.relpath(manifest_path, ROOT)}")
        if hits[0] in swaps.values():
            sys.exit(f"{slug}: two figure entries match the SVG of {f['name']}")
        if sha(os.path.join(ROOT, f["tex"])) != f.get("tex_sha256"):
            problems.append(f"figure {f['name']}: {f['tex']} changed; run tools/build_figures.py {f['name']}")
        swaps[f["name"]] = hits[0]
    for name, (i, m) in sorted(swaps.items(), key=lambda kv: (kv[1][0], kv[1][1].start()), reverse=True):
        f = next(e for e in entries if e["name"] == name)
        svg = open(os.path.join(ROOT, f["svg"]), encoding="utf-8").read().strip()
        parts[i] = parts[i][:m.start()] + svg + parts[i][m.end():]
    return "".join(parts)


def build_page(p, site, rfwb, out_dir, live, preview, article_css, conventions):
    origin = p.get("origin", "rfwb")
    input_root = ROOT if origin == "qtaim" else rfwb
    src_path = os.path.join(input_root, p["source"])
    if not os.path.exists(src_path):
        if preview and p["review"]["status"] != "passed":
            return None
        return {"slug": p["slug"], "title": p["title"], "source": p["source"], "files": {},
                "review": p["review"], "problems": [f"missing source {p['source']}"]}

    src = open(src_path, encoding="utf-8").read()
    problems = []
    if origin == "qtaim":
        try:
            ET.fromstring(f"<article-source>\n{src}\n</article-source>")
        except ET.ParseError as exc:
            line, column = exc.position
            problems.append(f"article source is not well-formed XML at {p['source']}:{max(1, line - 1)}:{column}")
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
    src = replace_figures(p["slug"], src, problems)

    by_id = {q["artifact"]: q for q in site["pages"] if q.get("artifact")}

    def relink(m):
        q = by_id.get(m.group(1))
        if q and q["slug"] in live:
            return (m.group(0).replace(f"https://claude.ai/artifact/{m.group(1)}", f"../{q['slug']}/")
                    .replace(' target="_blank" rel="noopener"', ""))
        return f'<span class="unlinked" title="in review">{m.group(2)}</span>'
    src = re.sub(r'<a href="https://claude\.ai/artifact/([A-Za-z0-9]+)"[^>]*>(.*?)</a>', relink, src, flags=re.S)

    def rebare(m):
        q = by_id.get(m.group(1))
        return f"../{q['slug']}/" if (q and q["slug"] in live) else "../ladder/#in-review"
    src = re.sub(r'https://claude\.ai/artifact/([A-Za-z0-9]+)', rebare, src)

    # Rewrite internal page links data-slug="foo" or href="../foo/" when target is not yet live
    def check_rel_page(m):
        target_slug = m.group(1)
        sec_slugs = {s["slug"] for s in site["sections"]}
        if target_slug in live or target_slug in sec_slugs or target_slug == "assets":
            return m.group(0)
        return f'<span class="unlinked" title="in review">{m.group(2)}</span>'
    src = re.sub(r'<a href="\.\./([a-z0-9-]+)/(?:[?#][^"]*)?"[^>]*>(.*?)</a>', check_rel_page, src, flags=re.S)

    page_prefix = route_prefix(p["slug"])
    for js in site["shared_js"]:
        js_path = os.path.join(out_dir, "assets", js)
        js_ver = f"?v={sha(js_path)[:8]}" if os.path.exists(js_path) else ""
        src = src.replace(f'src="{js}"', f'src="{page_prefix}assets/{js}{js_ver}"')

    host = site.get("data_host") or {}
    p_files = p.get("files") or {}
    sizes = {k: os.path.getsize(os.path.join(input_root, v))
             for k, v in p_files.items() if os.path.exists(os.path.join(input_root, v))}
    external = bool(host.get("base")) and not preview and any(
        sz > host.get("threshold_bytes", 1 << 62) for sz in sizes.values()
    )
    inline_scene_js = None
    prerender_scene_src = None
    if external:
        n_fetch = len(re.findall(r'fetch\((["`])scene', src))
        if n_fetch == 0:
            problems.append("large data, but no fetch(\"scene… call to redirect")
        src = re.sub(r'fetch\((["`])scene', r'fetch((window.QTAIM_DATA || "") + \1scene', src)
        base = host["base"].rstrip("/") + "/" + p["slug"] + "/"
        src = src.replace("<script>", f'<script>window.QTAIM_DATA = "{base}";</script>\n<script>', 1)
    elif len(p_files) == 1:
        pub_name, rel_name = next(iter(p_files.items()))
        scene_src_path = os.path.join(input_root, rel_name)
        if pub_name.endswith(".json") and os.path.exists(scene_src_path) and f'fetch("{pub_name}")' in src:
            h8 = sha(scene_src_path)[:8]
            prerender_scene_src = scene_src_path
            if sizes.get(pub_name, 0) <= 5_000_000:
                js_scene_name = pub_name[:-5] + ".js"
                inline_scene_js = (js_scene_name, scene_src_path)
                src = src.replace("<script>", f'<script src="{js_scene_name}?v={h8}"></script>\n<script>', 1)
                old_fetch = f'fetch("{pub_name}").then(r => {{ if (!r.ok) throw new Error(r.status); return r.json(); }})'
                new_fetch = (
                    f'(window.__QTAIM_SCENE ? Promise.resolve(window.__QTAIM_SCENE) : '
                    f'fetch("{pub_name}?v={h8}").then(r => {{ if (!r.ok) throw new Error(r.status); return r.json(); }}))'
                )
                if old_fetch in src:
                    src = src.replace(old_fetch, new_fetch, 1)
            else:
                src = src.replace(f'fetch("{pub_name}")', f'fetch("{pub_name}?v={h8}")', 1)

    head, body = split_page(upgrade_mathml_bold(serve_vendored(src)))
    # fonts are served from site/assets/fonts: replace any link a page source carries to the font service
    head, n_font_links = FONT_SERVICE_LINK.subn("", head)
    if origin == "qtaim":
        font_link = FONT_LINK.replace("../assets/", f"{page_prefix}assets/")
        head = font_link + head + f"\n<style>{article_css}</style>"
    elif n_font_links:
        head = FONT_LINK.replace("../assets/", f"{page_prefix}assets/") + head

    doc = SKELETON.format(head=head, site_css=SITE_CSS, site_nav=edition_nav(site, p, live), body=body)

    bad_terms = tuple(conventions.get("honesty_and_site", {}).get("site_forbidden_substrings", ["claude.ai", "Eric", "DMN"])) + (
        "Claude", "Anthropic", "OpenAI", "ChatGPT", "Codex", "Gemini", "LLM", "AI reviewer", "AI agent", "AI assistance",
        "zero-flux wall", "Zero-flux wall", "Zero-Flux Wall", "interatomic wall", "Interatomic wall",
        "held wall", "moving wall", "moving-wall", "tied wall", "wall-tied", "displaced wall",
        "wall term", "wall integral", "Wall A", "Wall B", "Wall S", "Wall M", "Wall C",
    )
    for bad in bad_terms:
        if bad in doc:
            ctx = doc[max(0, doc.index(bad) - 60): doc.index(bad) + 60].replace("\n", " ")
            problems.append(f"{bad!r} remains: …{ctx}…")
    if 'charset="utf-8"' not in doc:
        problems.append("no UTF-8 charset")
    if re.search(r"fonts\.(googleapis|gstatic)\.com", doc):
        problems.append("external font reference remains")

    page_dir = os.path.join(out_dir, p["slug"])
    os.makedirs(page_dir, exist_ok=True)
    open(os.path.join(page_dir, "index.html"), "w", encoding="utf-8").write(doc)

    files = {}
    if p_files:
        stale_upload = os.path.join(ROOT, "upload", p["slug"])
        if not external and not preview and os.path.isdir(stale_upload):
            shutil.rmtree(stale_upload)
        data_dir = stale_upload if external else page_dir
        os.makedirs(data_dir, exist_ok=True)
        for published, rel in p_files.items():
            path = os.path.join(input_root, rel)
            if not os.path.exists(path):
                problems.append(f"missing scene {rel}")
                continue
            ok, why = agreement_ok(path)
            if not ok:
                problems.append(f"agreement: {why}")
            shutil.copy2(path, os.path.join(data_dir, published))
            files[published] = {
                "from": rel,
                "sha256": sha(path),
                "bytes": sizes.get(published),
                "agreement": why,
                "hosted": (host["base"].rstrip("/") + "/" + p["slug"] + "/" + published) if external else "beside the page",
            }
        if inline_scene_js is not None:
            js_scene_name, scene_src_path = inline_scene_js
            js_out_path = os.path.join(page_dir, js_scene_name)
            with open(js_out_path, "w", encoding="utf-8") as jf:
                jf.write("window.__QTAIM_SCENE = ")
                jf.write(open(scene_src_path, encoding="utf-8").read().strip())
                jf.write(";\n")
        else:
            for pub_name in p_files:
                if pub_name.endswith(".json"):
                    stale_js = os.path.join(page_dir, pub_name[:-5] + ".js")
                    if os.path.exists(stale_js):
                        os.remove(stale_js)
        if prerender_scene_src is not None and not preview:
            prerender_scene_page(os.path.join(page_dir, "index.html"), out_dir, prerender_scene_src)
    for m in re.finditer(r'src="(?:\.\./)+assets/([^"?]+)', doc):
        if not os.path.exists(os.path.join(out_dir, "assets", m.group(1))):
            problems.append(f"missing asset {m.group(1)}")
    return {"slug": p["slug"], "section": p.get("section"), "origin": origin, "title": p["title"],
            "source": p["source"], "files": files, "review": p["review"], "problems": problems}


def typeset(doc):
    """Show _ and ^ notation in the listing pages' visible text as subscripts and superscripts."""
    def script(text):
        def wrap(tag):
            return lambda m: f"<{tag}>{script(m.group(1) if m.group(1) is not None else m.group(2))}</{tag}>"
        text = re.sub(r"(?<=[^\W\d_]|\u27e9)_(?:\{((?:[^{}]|\{[^{}]*\})*)\}|([^\W_]+))", wrap("sub"), text)
        return re.sub(r"(?<=[^\s^])\^(?:\{([^{}]*)\}|([A-Za-z0-9+]+|\u2020))", wrap("sup"), text)

    parts = re.split(r"(<(?:style|script|math|code|pre|title)\b.*?</(?:style|script|math|code|pre|title)>|<[^<>]*>)", doc, flags=re.S)
    return "".join(part if i % 2 else script(part) for i, part in enumerate(parts))


MINOR = {"a", "an", "and", "as", "at", "but", "by", "for", "from", "in", "into", "nor", "of", "on", "or", "per",
         "than", "the", "to", "via", "vs", "with", "without", "across", "within"}
KEEP = {"libqtaim", "ab", "initio", "ch", "chs", "eq", "ct", "dt", "osp", "rad", "bohr", "au", "fs"}


def title_case(text):
    """Title case for the visible words of one heading; tags, math, code, symbols and formulas are left alone."""
    parts = re.split(r"(<(?:math|code|pre|sub|sup|script|style)\b.*?</(?:math|code|pre|sub|sup|script|style)>|<[^<>]*>|&[#\w]+;"
                     r"|[\w\-]+\.(?:md|c|h|wl|py|json|wfn|wfx)\b)",
                     text, flags=re.S)
    words = []
    for i in range(0, len(parts), 2):
        # Use the short name in headings, including the reviewed snapshots.
        heading = re.sub(r"(?<![\w/-])QTAIM(?![\w/-])", "AIM", parts[i])
        tokens = re.split(r"([\s\-\u2013\u2014/()]+)", heading)
        words.extend((i, j, tokens) for j in range(0, len(tokens), 2) if tokens[j])
        parts[i] = tokens
    for k, (i, j, tokens) in enumerate(words):
        m = re.fullmatch(r"([\u201c\u2018\"']*)([a-z][a-z\u2019']+|a)([,:;.?\u201d\u2019\"']*)", tokens[j])
        if not m or m.group(2) in KEEP:
            continue
        before = ""
        if k:
            pi, pj, pt = words[k - 1]
            before = pt[pj] + (pt[pj + 1] if pj + 1 < len(pt) else "")
        last = k == len(words) - 1 and not any(isinstance(p, str) and p.startswith("<math") for p in parts[i + 1:])
        edge = k == 0 or last or re.search(r"[:.?\u2014]\s*$", before)
        if m.group(2) in MINOR and not edge:
            continue
        tokens[j] = m.group(1) + m.group(2)[0].upper() + m.group(2)[1:] + m.group(3)
    return "".join("".join(p) if isinstance(p, list) else (p or "") for p in parts)


def title_case_page(doc):
    blocks = re.split(r"(<(?:script|style)\b.*?</(?:script|style)>)", doc, flags=re.S)
    for i in range(0, len(blocks), 2):
        blocks[i] = re.sub(r"(<(h[1-3]|title)\b[^>]*>)(.*?)(</\2>)",
                           lambda m: m.group(1) + title_case(m.group(3)) + m.group(4), blocks[i], flags=re.S)
    return "".join(blocks)


LAG = re.compile(r"(?<![A-Za-z])[L\u2112]_\{?(chem|BO)\}?")


def lagrangian_names(doc):
    """Written as plain text, L_chem and L_BO mean the Lagrangian: set them as script L with a downstairs label.
    Upright L in markup (the space integral) is left as authored; code, scripts and MathML are not touched."""
    def svg_block(m):
        return LAG.sub(lambda n: f'\u2112<tspan dy="3" font-size="72%">{n.group(1)}</tspan><tspan dy="-3">\u200b</tspan>', m.group(0))

    parts = re.split(r"(<(?:script|style|math|code|pre|title|svg)\b.*?</(?:script|style|math|code|pre|title|svg)>|<[^<>]*>)", doc, flags=re.S)
    for i, part in enumerate(parts):
        if i % 2 == 0:
            parts[i] = LAG.sub(lambda n: f"\u2112<sub>{n.group(1)}</sub>", part)
        elif part.startswith("<svg"):
            parts[i] = re.sub(r"<text\b.*?</text>", svg_block, part, flags=re.S)
        elif part.startswith("<title"):
            parts[i] = LAG.sub(lambda n: "\u2112" + n.group(1), part)
        elif part.startswith("<meta"):
            parts[i] = LAG.sub(lambda n: "\u2112" + n.group(1), part)
    return "".join(parts)


def mtext_scripts(doc):
    """Formula captions written as text with underscores (V_ne, n_A) become real subscripts."""
    pat = re.compile(r"([^\W\d_]\u0302?)_([A-Za-z0-9]+)")

    def one(m):
        attrs, text = m.group(1), m.group(2)
        if not pat.search(text):
            return m.group(0)
        def plain(t):
            if not t:
                return ""
            t = ("\u00a0" + t[1:]) if t.startswith(" ") else t
            t = (t[:-1] + "\u00a0") if t.endswith(" ") else t
            return f"<mtext{attrs}>{t}</mtext>"
        out, k = [], 0
        for n in pat.finditer(text):
            out.append(plain(text[k:n.start()]))
            out.append(f"<msub><mi>{n.group(1)}</mi><mtext>{n.group(2)}</mtext></msub>")
            k = n.end()
        out.append(plain(text[k:]))
        return "<mrow>" + "".join(out) + "</mrow>"

    return re.sub(r"<mtext([^>]*)>([^<]*)</mtext>", one, doc)


def render_card_li(page, pending=False, from_slug=""):
    slug = page["slug"]
    label = page.get("label", page["title"])
    badge = '<span class="badge preview">In review</span>' if pending else ""
    cls = "pending" if pending else "live"
    href = posixpath.relpath(slug, start=from_slug or ".") + "/"
    return (f'<li class="card {cls}"><div class="card-top">'
            f'<h3><a href="{html.escape(href, quote=True)}">{html.escape(label)}</a></h3>{badge}</div>'
            f'<p>{html.escape(page["card"])}</p></li>')


def build_sections(site, out_dir, live, preview):
    tpl = open(os.path.join(ROOT, "site", "section.template.html"), encoding="utf-8").read()
    pages = {page["slug"]: page for page in site["pages"]}
    sections = {sec["id"]: sec for sec in site["sections"]}
    reviewed = {slug for slug in live if pages[slug]["review"]["status"] == "passed"}

    for sec in site["sections"]:
        sid = sec["id"]
        parts = []
        if sid == "library":
            parts.append(open(os.path.join(ROOT, "site", "library.fragment.html"), encoding="utf-8").read())

        featured = set()
        for group in sec.get("reading", []):
            featured.update(group["pages"])
            cards = "".join(render_card_li(pages[slug], pending=slug not in reviewed,
                                            from_slug=sec["slug"])
                            for slug in group["pages"] if slug in reviewed or (preview and slug in live))
            if not cards:
                continue
            note = f'<p>{html.escape(group["text"])}</p>' if group.get("text") else ""
            cards = f'<ul class="cards">{cards}</ul>' if cards else ""
            parts.append(f'<section class="group" id="{group["id"]}"><h2>{html.escape(group["title"])}</h2>'
                         f'{note}{cards}</section>')

        remaining = [page for slug, page in pages.items()
                     if slug in reviewed and page["section"] == sid and slug not in featured]
        if remaining:
            cards = "".join(render_card_li(page, from_slug=sec["slug"]) for page in remaining)
            if featured:
                parts.append(f'<details class="group"><summary>More reviewed articles</summary>'
                             f'<ul class="cards">{cards}</ul></details>')
            else:
                parts.append(f'<section class="group"><h2>Articles</h2><ul class="cards">{cards}</ul></section>')

        if sec.get("related"):
            links = "".join(f'<li><a href="../{sections[ref]["slug"]}/">{html.escape(sections[ref]["title"])}</a></li>'
                            for ref in sec["related"])
            parts.append(f'<section class="group"><h2>Related reading</h2><ul class="related-links">{links}</ul></section>')

        pending = [page for slug, page in pages.items()
                   if preview and slug in live and slug not in reviewed and slug not in featured and page["section"] == sid]
        if pending:
            cards = "".join(render_card_li(page, pending=True, from_slug=sec["slug"]) for page in pending)
            parts.append(f'<details class="group" id="in-review"><summary>Working papers in review</summary>'
                         f'<ul class="cards">{cards}</ul></details>')
        elif sid == "climb":
            parts.append('<span id="in-review"></span>')

        glossary = site.get("glossary")
        doc = (tpl.replace("{{SITE_CSS}}", SITE_CSS)
                  .replace("{{SITE_NAV}}", render_nav(site, active_section=sid, prefix="../",
                                                     glossary=glossary if glossary in live else None))
                  .replace("{{SECTION_EYEBROW}}", html.escape(sec["eyebrow"]))
                  .replace("{{SECTION_TITLE}}", html.escape(sec["title"]))
                  .replace("{{SECTION_DESC}}", html.escape(sec["card"]))
                  .replace("{{SECTION_LEDE}}", html.escape(sec["lede"]))
                  .replace("{{SECTION_BODY}}", "\n\n".join(parts)))
        sec_dir = os.path.join(out_dir, sec["slug"])
        os.makedirs(sec_dir, exist_ok=True)
        open(os.path.join(sec_dir, "index.html"), "w", encoding="utf-8").write(typeset(doc))


def landing(site, live):
    tpl = open(os.path.join(ROOT, "site", "index.template.html"), encoding="utf-8").read()
    pages = {page["slug"]: page for page in site["pages"]}
    sections = {sec["id"]: sec for sec in site["sections"]}
    entry_steps = []
    for slug in site["start"]:
        page = pages[slug]
        if slug in live and page["review"]["status"] == "passed":
            label = html.escape(page["label"])
            card = html.escape(page["card"])
            entry_steps.append(f'<li><a href="{slug}/">{label}</a><span>{card}</span></li>')
    start_here = (
        '<section class="start-card" aria-labelledby="start-h">'
        '<h2 id="start-h">From density to a regional action</h2>'
        f'<ol class="start-steps">{"".join(entry_steps)}</ol></section>'
    )

    sec_cards = []
    for sid in site["navigation"]:
        sec = sections[sid]
        sec_cards.append(
            f'<li class="sec-card"><h3><a href="{sec["slug"]}/">{html.escape(sec["nav"])}</a></h3>'
            f'<p>{html.escape(sec["card"])}</p></li>'
        )
    glossary = site.get("glossary")
    return (tpl.replace("{{SITE_CSS}}", SITE_CSS)
               .replace("{{SITE_NAV}}", render_nav(site, active_section="home",
                                                  glossary=glossary if glossary in live else None))
               .replace("{{START_HERE}}", start_here)
               .replace("{{SECTIONS_GRID}}", "".join(sec_cards)))


def load_local():
    path = os.path.join(ROOT, "site.local.json")
    if not os.path.exists(path):
        sys.exit("site.local.json is missing: it holds this machine's link ids and data folder (copy site.local.example.json)")
    return json.load(open(path, encoding="utf-8"))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--rfwb", help="build study pages from external research sources instead of the local reviewed bundle")
    ap.add_argument("--preview", action="store_true", help="build every available page into preview/ (local viewing only)")
    ap.add_argument("--output-dir", help="with --preview, replace a subdirectory of preview/ instead of preview/")
    ap.add_argument("--dirac-campaign", help="campaign root used to build the DIRAC Zoo data bundle")
    ap.add_argument("--dirac-source", help="DIRAC checkout used to include source decks and geometries in the Zoo bundle")
    ap.add_argument("--dirac-library-hash", help="QTAIM library SHA-256 selecting the DIRAC Zoo analyses")
    ap.add_argument("--dirac-zip-source", help="stage the already-reviewed DIRAC Zoo ZIP byte-for-byte during a non-preview build")
    args = ap.parse_args()

    conventions, conv_sha = load_conventions()
    site = json.load(open(os.path.join(ROOT, "site.json"), encoding="utf-8"))
    article_css = open(os.path.join(ROOT, "site", "article.css"), encoding="utf-8").read()
    ids = load_local().get("artifacts", {}) if args.rfwb else {}
    for p in site["pages"]:
        p["artifact"] = ids.get(p["slug"])

    bundle = None
    reviewed_studies = {}
    if args.rfwb:
        shared_source = os.path.join(args.rfwb, "tools", "research", "web")
        study_revision = git_describe(args.rfwb)
    else:
        shared_source = os.path.join(ROOT, "site", "shared")
        bundle_file = os.path.join(ROOT, "site", "reviewed-web.zip")
        if not os.path.isfile(bundle_file):
            sys.exit("site/reviewed-web.zip is missing from the checkout")
        bundle = zipfile.ZipFile(bundle_file)
        bundle_manifest = json.loads(bundle.read("manifest.json"))
        if bundle_manifest["preview"] is not False:
            sys.exit("site/reviewed-web.zip must contain a reviewed public build")
        study_revision = bundle_manifest["rfwb"]
        reviewed_studies = {entry["slug"]: entry for entry in bundle_manifest["pages"]
                            if entry["review"]["status"] == "passed" and not entry["problems"]}

    notice_path = os.path.join(ROOT, "site", "audit-notices.json")
    notices = json.load(open(notice_path, encoding="utf-8")) if os.path.exists(notice_path) else {"pages": {}}
    active_notices = {slug: items for slug, items in notices.get("pages", {}).items() if items}
    page_by_slug = {p["slug"]: p for p in site["pages"]}
    unknown_notices = set(active_notices) - set(page_by_slug)
    if unknown_notices:
        sys.exit(f"audit notices name pages missing from site.json: {', '.join(sorted(unknown_notices))}")
    conflicting = sorted(slug for slug in active_notices
                         if page_by_slug[slug]["review"]["status"] == "passed")
    if conflicting:
        sys.exit("active audit notices conflict with passed reviews: "
                 + ", ".join(conflicting)
                 + "; clear each resolved notice or set the page to a non-passed status")

    manifest_path = os.path.join(ROOT, "site", "figures", "figures.json")
    if os.path.exists(manifest_path):
        unknown = {f["page"] for f in json.load(open(manifest_path, encoding="utf-8"))["figures"]} - {p["slug"] for p in site["pages"]}
        if unknown:
            sys.exit(f"site/figures/figures.json names pages that site.json lacks: {', '.join(sorted(unknown))}")

    passed = [p for p in site["pages"] if p["review"]["status"] == "passed"]
    for p in passed:
        if not os.path.exists(os.path.join(ROOT, p["review"]["record"])):
            sys.exit(f"{p['slug']}: review marked passed but {p['review']['record']} is missing")

    if args.preview:
        chosen = [
            p for p in site["pages"]
            if (p.get("origin") == "qtaim" and os.path.exists(os.path.join(ROOT, p["source"])))
            or (p.get("origin") != "qtaim" and args.rfwb and os.path.exists(os.path.join(args.rfwb, p["source"])))
            or (p.get("origin") != "qtaim" and not args.rfwb and p["slug"] in reviewed_studies)
        ]
    else:
        chosen = passed

    live = {p["slug"] for p in chosen}
    zoo_slug = "zoo/dirac"
    zoo_page = next((page for page in site["pages"] if page["slug"] == zoo_slug), None)
    zoo_cache = None
    zoo_zip_source = None
    if (args.dirac_source or args.dirac_library_hash) and not args.dirac_campaign:
        sys.exit("--dirac-source and --dirac-library-hash require --dirac-campaign")
    if args.dirac_campaign:
        if not args.preview:
            sys.exit("--dirac-campaign is preview-only; ordinary builds use the frozen Zoo cache")
        if zoo_page is None or zoo_slug not in live:
            sys.exit("--dirac-campaign requires the Zoo DIRAC page in the selected build")
        if not args.dirac_library_hash:
            sys.exit("--dirac-campaign requires --dirac-library-hash")
    elif zoo_page is not None and zoo_slug in live:
        zoo_cache = load_zoo_cache(zoo_page, site.get("data_host"), zoo_slug, site["url"])
    if args.dirac_zip_source:
        if args.preview or args.dirac_campaign:
            sys.exit("--dirac-zip-source is for ordinary builds and cannot be combined with --preview or --dirac-campaign")
        if zoo_page is None or zoo_slug not in live or zoo_cache is None:
            sys.exit("--dirac-zip-source requires the Zoo DIRAC page in the selected ordinary build")
        zoo_zip_source = os.path.abspath(args.dirac_zip_source)
        if os.path.basename(zoo_zip_source) != zoo_cache["bundle"]["filename"]:
            sys.exit("--dirac-zip-source must have the frozen bundle filename")
        if not os.path.isfile(zoo_zip_source):
            sys.exit(f"--dirac-zip-source is missing: {zoo_zip_source}")
        if os.path.getsize(zoo_zip_source) != zoo_cache["bundle"]["bytes"] or sha(zoo_zip_source) != zoo_cache["bundle"]["sha256"]:
            sys.exit("--dirac-zip-source does not match the frozen Zoo ZIP SHA-256 and byte count")
    # read the versions before anything is written: the build deletes and rewrites the tracked docs/ folder, so a
    # description taken afterwards marks a clean tree "-dirty"
    versions = {"rfwb": study_revision, "qtaim": git_describe(ROOT)}
    if args.output_dir and not args.preview:
        sys.exit("--output-dir is available only with --preview")
    if args.output_dir:
        out_dir = os.path.abspath(os.path.join(ROOT, args.output_dir))
        preview_root = os.path.abspath(os.path.join(ROOT, "preview"))
        if os.path.commonpath((out_dir, preview_root)) != preview_root or out_dir == preview_root:
            sys.exit("--output-dir must be a subdirectory of preview/")
    else:
        out_dir = os.path.join(ROOT, "preview" if args.preview else "docs")
    if os.path.isdir(out_dir):
        shutil.rmtree(out_dir)
    os.makedirs(os.path.join(out_dir, "assets"))
    open(os.path.join(out_dir, ".nojekyll"), "w").close()
    static_assets = os.path.join(ROOT, "site", "assets")
    if os.path.isdir(static_assets):
        page_assets = {asset for page in chosen for asset in page.get("assets", [])}
        public_assets = live | set(site["shared_assets"]) | page_assets

        def skip_draft_assets(path, names):
            return set(names) - public_assets if not args.preview and path == static_assets else ()

        shutil.copytree(static_assets, os.path.join(out_dir, "assets"), dirs_exist_ok=True, ignore=skip_draft_assets)
    for js in site["shared_js"]:
        shutil.copy2(os.path.join(shared_source, js), os.path.join(out_dir, "assets", js))
    if not args.preview and os.path.isdir(os.path.join(ROOT, "upload")):
        shutil.rmtree(os.path.join(ROOT, "upload"))

    built = []
    for p in chosen:
        if bundle and p.get("origin") != "qtaim":
            res = unpack_reviewed_study(bundle, reviewed_studies.get(p["slug"]), p, out_dir, site, live)
        else:
            res = build_page(p, site, args.rfwb, out_dir, live, args.preview, article_css, conventions)
        if res is not None:
            built.append(res)
    if bundle:
        bundle.close()

    for b in built:
        page = os.path.join(out_dir, b["slug"], "index.html")
        if os.path.exists(page):
            text = open(page, encoding="utf-8").read()
            fixed = re.sub(r"(<h[12]\b[^>]*>)(.*?)(</h[12]>)", lambda m: m.group(1) + typeset(m.group(2)) + m.group(3), text, flags=re.S)
            if fixed != text:
                open(page, "w", encoding="utf-8").write(fixed)

    build_sections(site, out_dir, live, args.preview)
    if not any(s["slug"] == "commentary" for s in site["sections"]):
        os.makedirs(os.path.join(out_dir, "commentary"), exist_ok=True)
        open(os.path.join(out_dir, "commentary", "index.html"), "w", encoding="utf-8").write(
            '<!doctype html><html lang="en"><head><meta charset="utf-8">'
            '<meta http-equiv="refresh" content="0; url=../research/">'
            '<link rel="canonical" href="../research/"><title>Spacetime · QTAIM</title></head>'
            '<body><p>Read the <a href="../research/">Spacetime research</a>.</p></body></html>\n'
        )
    if not any(s["slug"] == "climb" for s in site["sections"]):
        os.makedirs(os.path.join(out_dir, "climb"), exist_ok=True)
        open(os.path.join(out_dir, "climb", "index.html"), "w", encoding="utf-8").write(
            '<!doctype html><html lang="en"><head><meta charset="utf-8">'
            '<meta http-equiv="refresh" content="0; url=../ladder/">'
            '<link rel="canonical" href="../ladder/"><title>Benchmarks · QTAIM</title></head>'
            '<body><p>Browse the <a href="../ladder/">Benchmarks</a>.</p></body></html>\n'
        )
    if "research-dirac-walls" not in live:
        os.makedirs(os.path.join(out_dir, "research-dirac-walls"), exist_ok=True)
        open(os.path.join(out_dir, "research-dirac-walls", "index.html"), "w", encoding="utf-8").write(
            '<!doctype html><html lang="en"><head><meta charset="utf-8">'
            '<meta http-equiv="refresh" content="0; url=../research-dirac-surfaces/">'
            '<link rel="canonical" href="../research-dirac-surfaces/"><title>Moved · QTAIM</title></head>'
            '<body><p>This page has moved to <a href="../research-dirac-surfaces/">research-dirac-surfaces</a>.</p></body></html>\n'
        )
    open(os.path.join(out_dir, "index.html"), "w", encoding="utf-8").write(typeset(landing(site, live)))

    zoo_entry = next((record for record in built if record["slug"] == zoo_slug), None)
    if args.dirac_campaign:
        zoo_dir = os.path.join(out_dir, *zoo_slug.split("/"))
        zoo_command = [
            sys.executable,
            os.path.join(ROOT, "tools", "build_dirac_zoo.py"),
            args.dirac_campaign,
            "--library-hash", args.dirac_library_hash,
            "--output", os.path.join(zoo_dir, "data"),
        ]
        if args.dirac_source:
            zoo_command.extend(("--dirac-source", args.dirac_source))
        subprocess.run(zoo_command, check=True)
        bundle_path = os.path.join(zoo_dir, "dirac-zoo-data.zip")
        bundle_sha256 = sha(bundle_path)
        bundle_bytes = os.path.getsize(bundle_path)
        hosted = "beside the page"
        if not args.preview and bundle_bytes > (site.get("data_host") or {}).get("threshold_bytes", 1 << 62):
            host = site.get("data_host") or {}
            if not host.get("base"):
                sys.exit("the DIRAC Zoo bundle exceeds the page limit but data_host.base is unset")
            upload_dir = os.path.join(ROOT, "upload", *zoo_slug.split("/"))
            os.makedirs(upload_dir, exist_ok=True)
            upload_path = os.path.join(upload_dir, os.path.basename(bundle_path))
            shutil.move(bundle_path, upload_path)
            data_base = host["base"].rstrip("/") + "/" + zoo_slug.strip("/") + "/"
            hosted = data_base + os.path.basename(upload_path)
            set_zoo_bundle_url(os.path.join(zoo_dir, "index.html"),
                               {"url": hosted})
        if zoo_entry is None:
            sys.exit("zoo/dirac data bundle was built without a page manifest entry")
        zoo_entry["dirac_zoo_bundle"] = {
            "sha256": bundle_sha256,
            "bytes": bundle_bytes,
            "hosted": hosted,
        }
    elif zoo_cache is not None and zoo_entry is not None:
        zoo_dir = os.path.join(out_dir, *zoo_slug.split("/"))
        data_dir = os.path.join(zoo_dir, "data")
        os.makedirs(data_dir, exist_ok=True)
        data_files = {"cases.json": zoo_cache["cases_json"], "cases.txt": zoo_cache["cases_txt"],
                      **zoo_cache["scene_details"]}
        if "scenes_json" in zoo_cache:
            data_files["scenes.json"] = zoo_cache["scenes_json"]
        for filename, source in data_files.items():
            target = os.path.join(data_dir, *filename.split("/"))
            os.makedirs(os.path.dirname(target), exist_ok=True)
            shutil.copy2(source, target)
            zoo_entry["files"]["data/" + filename] = {
                "from": os.path.relpath(source, ROOT).replace(os.sep, "/"),
                "sha256": sha(source),
                "bytes": os.path.getsize(source),
                "hosted": "beside the page",
            }
        if zoo_cache["scenes_txt"] is not None:
            target = os.path.join(data_dir, "scenes.txt")
            with open(target, "w", encoding="utf-8") as destination:
                destination.write(zoo_cache["scenes_txt"])
            zoo_entry["files"]["data/scenes.txt"] = {
                "from": os.path.relpath(zoo_cache["scenes_json"], ROOT).replace(os.sep, "/"),
                "sha256": sha(target), "bytes": os.path.getsize(target), "hosted": "beside the page",
            }
        set_zoo_bundle_url(os.path.join(zoo_dir, "index.html"), zoo_cache["bundle"])
        zoo_entry["dirac_zoo_bundle"] = {
            "sha256": zoo_cache["bundle"]["sha256"],
            "bytes": zoo_cache["bundle"]["bytes"],
            "hosted": zoo_cache["bundle"]["url"],
        }
        if zoo_zip_source:
            upload_dir = os.path.join(ROOT, "upload", *zoo_slug.split("/"))
            os.makedirs(upload_dir, exist_ok=True)
            staged_zip = os.path.join(upload_dir, zoo_cache["bundle"]["filename"])
            shutil.copy2(zoo_zip_source, staged_zip)
            if (os.path.getsize(staged_zip) != zoo_cache["bundle"]["bytes"]
                    or sha(staged_zip) != zoo_cache["bundle"]["sha256"]):
                sys.exit("staged DIRAC Zoo ZIP changed while copying; remove the staged file and retry")
            zoo_entry["dirac_zoo_bundle"]["staged"] = os.path.relpath(staged_zip, ROOT).replace(os.sep, "/")

    if active_notices:
        for slug, items in active_notices.items():
            page = os.path.join(out_dir, slug, "index.html")
            if not os.path.exists(page):
                continue
            text = open(page, encoding="utf-8").read()
            box = ('<div class="callout" style="border-left-color:#b8342a"><b>Open review findings ('
                   + html.escape(notices["date"]) + ').</b><ul>'
                   + "".join("<li>" + html.escape(item, quote=False) + "</li>" for item in items) + "</ul></div>\n")
            start = text.find("<main")
            end = text.find("</header>", start)
            if start < 0 or end < 0:
                sys.exit(f"{slug}: no place for the audit notice")
            end += len("</header>")
            open(page, "w", encoding="utf-8").write(text[:end] + "\n" + box + text[end:])

    invite = ('<p class="contribute" style="max-width:1060px;margin:28px auto 0;padding:14px 0;border-top:1px solid var(--rule);'
              'font-size:13.5px;color:var(--muted)">Comments, questions or contributions? Please open an '
              '<a href="https://github.com/ecbrown/QTAIM/issues">issue</a> or a '
              '<a href="https://github.com/ecbrown/QTAIM/pulls">pull request</a> on GitHub.</p>')
    for folder, _, names in os.walk(out_dir):
        for name in names:
            if name.endswith(".html"):
                path = os.path.join(folder, name)
                text = open(path, encoding="utf-8").read()
                if "</main>" in text and 'class="contribute"' not in text:
                    k = text.rfind("</main>") + len("</main>")
                    open(path, "w", encoding="utf-8").write(text[:k] + "\n" + invite + text[k:])

    font_version = sha(os.path.join(out_dir, "assets", "fonts", "fonts.css"))[:12]
    for folder, _, names in os.walk(out_dir):
        for name in names:
            if name.endswith(".html"):
                path = os.path.join(folder, name)
                text = open(path, encoding="utf-8").read()
                fixed = mtext_scripts(lagrangian_names(title_case_page(text)))
                fixed = fixed.replace("<span>QTAIM · ", "<span>AIM · ")
                fixed = fixed.replace('assets/fonts/fonts.css"', f'assets/fonts/fonts.css?v={font_version}"')
                if fixed != text:
                    open(path, "w", encoding="utf-8").write(fixed)

    diagram_path = os.path.join(ROOT, "site", "text-diagrams.json")
    diagrams = {}
    if os.path.isfile(diagram_path):
        with open(diagram_path, encoding="utf-8") as source:
            diagrams = json.load(source)
    text_pages = build_text_site(out_dir, site, {page["slug"] for page in built}, args.preview, diagrams)
    if zoo_slug in live:
        for basename in ("cases.txt", "scenes.txt"):
            visual_text_data = os.path.join(out_dir, *zoo_slug.split("/"), "data", basename)
            if os.path.isfile(visual_text_data):
                mirror_text_data = os.path.join(out_dir, "text", *zoo_slug.split("/"), "data", basename)
                os.makedirs(os.path.dirname(mirror_text_data), exist_ok=True)
                shutil.copy2(visual_text_data, mirror_text_data)

    manifest = {
        "site": site["url"],
        "rfwb": versions["rfwb"],
        "qtaim": versions["qtaim"],
        "conventions_sha256": conv_sha,
        "preview": args.preview,
        "sections": [s["slug"] for s in site["sections"]],
        "assets": {js: sha(os.path.join(out_dir, "assets", js)) for js in site["shared_js"]},
        "pages": built,
        "text_pages": text_pages,
    }
    json.dump(manifest, open(os.path.join(out_dir, "manifest.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    bad = [(b["slug"], pr) for b in built for pr in b["problems"]]
    bad_wall_re = re.compile(
        r"(?i:\b(?:zero-flux[- ]wall|interatomic[- ]wall|basin[- ]wall|held[- ,]+(?:regular[- ]+)?wall|"
        r"fixed(?:-time)?[- ]wall|moving[- ]wall|static[- ]wall|tied[- ]wall|wall-tied|"
        r"displaced[- ]wall|wall[- ](?:term|integral|integrand|velocity|sweep))s?\b)"
        r"|\bWall [ABSMC]\b"
    )
    for folder, _, names in sorted(os.walk(out_dir)):
        for name in sorted(names):
            if name.endswith(".html"):
                path = os.path.join(folder, name)
                text = open(path, encoding="utf-8").read()
                m_wall = bad_wall_re.search(text)
                if m_wall:
                    line = 1 + text.count("\n", 0, m_wall.start())
                    bad.append((os.path.relpath(path, out_dir),
                                f"line {line} uses legacy AIM-boundary wording. Use surface or boundary."))
    data_base = (site.get("data_host") or {}).get("base")
    bad += [(path, f"loads from another host: {url}") for path, url in external_loads(out_dir, data_base)]
    hosted = [b["slug"] for b in built if any(f["hosted"] != "beside the page" for f in b["files"].values())]
    if hosted:
        print(f"data fetched from {data_base} (allowed, data only): {', '.join(hosted)}")
    for slug, pr in bad:
        print(f"PROBLEM {slug}: {pr}")
    print(f"{'preview' if args.preview else 'docs'}: {len(site['sections'])} section(s), {len(built)} page(s) built, "
          f"{len(site['pages']) - len(passed)} awaiting review; rfwb {manifest['rfwb']}; {len(bad)} problem(s)")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
