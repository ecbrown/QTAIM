"""upload.py: copy the staged large data (upload/<slug>/, written by build_site.py) into the folder Caddy serves as
https://ftp.ericcbrown.com/pub/QTAIM/, then fetch every file back over HTTPS to check it.

Only on the maintainer's go: --go is required. Files whose SHA-256 already matches are skipped. Nothing on the server is deleted
unless --prune is given, and then only files under a page's own folder that the build no longer stages. Each file is
fetched back with the GitHub Pages origin; a missing Access-Control-Allow-Origin header is reported, because browsers
will then refuse the data. The record goes to upload/UPLOADED.json.

Usage: tools/upload.py --go [--prune]
"""
import argparse
import hashlib
import json
import os
import shutil
import sys
import urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ORIGIN = "https://ecbrown.github.io"


def sha(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def load_local():
    """This machine's values, kept out of git: the link ids the source pages use for each other, and the folder the data
    host serves. Start from site.local.example.json."""
    path = os.path.join(ROOT, "site.local.json")
    if not os.path.exists(path):
        sys.exit("site.local.json is missing: it holds this machine's link ids and data folder (copy site.local.example.json)")
    return json.load(open(path, encoding="utf-8"))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--go", action="store_true", help="required: the maintainer's go to publish the staged data")
    ap.add_argument("--prune", action="store_true", help="also remove server files the build no longer stages (per page folder)")
    args = ap.parse_args()
    if not args.go:
        sys.exit("refusing: uploading publishes data; pass --go only with the maintainer's go")
    host = json.load(open(os.path.join(ROOT, "site.json"), encoding="utf-8"))["data_host"]
    src, dst, base = os.path.join(ROOT, "upload"), load_local().get("data_host", {}).get("local_dir"), host["base"].rstrip("/") + "/"
    if not os.path.isdir(src):
        sys.exit("nothing staged: run tools/build_site.py first")
    if not (dst and os.path.isdir(dst)):
        sys.exit(f"the served folder {dst!r} is missing")
    record, problems = [], []
    for slug in sorted(d for d in os.listdir(src) if os.path.isdir(os.path.join(src, d))):
        os.makedirs(os.path.join(dst, slug), exist_ok=True)
        staged = sorted(os.listdir(os.path.join(src, slug)))
        for name in staged:
            a, b = os.path.join(src, slug, name), os.path.join(dst, slug, name)
            h = sha(a)
            action = "unchanged" if os.path.exists(b) and sha(b) == h else "copied"
            if action == "copied":
                shutil.copy2(a, b)
            url = base + slug + "/" + name
            req = urllib.request.Request(url, method="HEAD", headers={"Origin": ORIGIN})
            try:
                with urllib.request.urlopen(req, timeout=30) as r:
                    status, length, acao = r.status, r.headers.get("Content-Length"), r.headers.get("Access-Control-Allow-Origin")
            except Exception as e:      # noqa: BLE001 -- report any failure to reach the file
                status, length, acao = f"error: {e}", None, None
            ok = status == 200 and str(os.path.getsize(a)) == str(length)
            if not ok:
                problems.append(f"{url}: status {status}, length {length}")
            if acao not in (ORIGIN, "*"):
                problems.append(f"{url}: no Access-Control-Allow-Origin for {ORIGIN} (browsers will refuse it)")
            record.append({"url": url, "sha256": h, "bytes": os.path.getsize(a), "action": action, "status": status, "cors": acao})
        if args.prune:
            for name in os.listdir(os.path.join(dst, slug)):
                if name not in staged:
                    os.remove(os.path.join(dst, slug, name))
                    record.append({"url": base + slug + "/" + name, "action": "removed"})
    json.dump({"base": base, "files": record, "problems": problems}, open(os.path.join(src, "UPLOADED.json"), "w"), indent=1)
    for pr in problems:
        print("PROBLEM", pr)
    print(f"{sum(1 for r in record if r.get('action') == 'copied')} copied, {sum(1 for r in record if r.get('action') == 'unchanged')} unchanged; "
          f"{len(problems)} problem(s)")
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()
