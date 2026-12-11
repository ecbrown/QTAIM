"""Publish the local personal landing pages and a reviewed QTAIM text build."""

import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory, mkdtemp


ROOT = Path(__file__).resolve().parents[2]


def copy_personal(source, target):
    if not source.is_dir():
        raise ValueError(f"missing personal site directory: {source}")
    for path in source.rglob("*"):
        if any(part.startswith(".") for part in path.relative_to(source).parts):
            continue
        if path.is_symlink() or not (path.is_dir() or path.is_file()):
            raise ValueError(f"personal site entries must be regular files or directories: {path}")
    shutil.copytree(source, target, ignore=shutil.ignore_patterns(".*"))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--docs", type=Path, default=ROOT / "docs",
                        help="reviewed HTML build containing manifest.json and text/")
    parser.add_argument("--data", type=Path, default=Path.home() / ".local/share/qtaim-protocols")
    args = parser.parse_args()
    docs = args.docs.resolve()
    manifest = json.loads((docs / "manifest.json").read_text(encoding="utf-8"))
    pages = manifest.get("pages", [])
    if manifest.get("preview") is not False or not pages or any(
        p["review"]["status"] != "passed" or p["problems"] for p in pages
    ):
        parser.error("build the reviewed docs tree before publication")
    if manifest.get("text_pages") != len(pages):
        parser.error("the reviewed HTML build is missing text versions")

    data = args.data.resolve()
    releases = data / "releases"
    releases.mkdir(mode=0o700, parents=True, exist_ok=True)
    release = Path(mkdtemp(prefix="site-", dir=releases))
    for protocol in ("gemini", "gopher"):
        copy_personal(data / "personal" / protocol, release / protocol)
    if not (release / "gemini/index.gmi").is_file() or not (release / "gopher/gophermap").is_file():
        parser.error("personal roots require Gemini index.gmi and Gopher gophermap")
    for reserved in ("gemini/qtaim", "gopher/qtaim", "gopher/qtaim.gophermap"):
        if (release / reserved).exists():
            parser.error(f"{reserved} is reserved for the QTAIM project")

    output = subprocess.check_output([
        sys.executable, str(ROOT / "tools/build_capsule_exports.py"),
        "--text-root", str(docs / "text"),
        "--site-manifest", str(ROOT / "site.json"),
        "--gemini-root", str(release / "gemini/qtaim"),
        "--gopher-root", str(release / "gopher/qtaim"),
        "--mount-prefix", "/qtaim",
    ], text=True)
    result = json.loads(output)
    if result["reviewed_pages_missing_text"] or result["reviewed_articles_exported"] != len(pages):
        parser.error("text export and reviewed build contain different page sets")
    shutil.copyfile(release / "gopher/qtaim/gophermap", release / "gopher/qtaim.gophermap")
    for protocol in ("gemini", "gopher"):
        (release / protocol / "qtaim/.qtaim-capsule-manifest.json").replace(
            release / f"{protocol}-manifest.json"
        )

    with TemporaryDirectory(prefix=".switch-", dir=data) as switch:
        link = Path(switch) / "current"
        link.symlink_to(release.relative_to(data), target_is_directory=True)
        os.replace(link, data / "current")
    subprocess.run(["systemctl", "--user", "restart", "qtaim-protocols.service"], check=True)
    print(f"Published {len(pages)} reviewed QTAIM articles from {release.name}.")


if __name__ == "__main__":
    main()
