#!/usr/bin/env python3
"""Package a reviewed, public RFwB page snapshot from an existing QTAIM site build.

This importer consumes only the rendered ``docs`` tree, its build manifest, the QTAIM
site manifest, and local review records. It never reads the RFwB checkout or its raw
research tree. The resulting ZIP uses stable member ordering and fixed timestamps.
"""

from __future__ import annotations

import argparse
import copy
import hashlib
import json
import os
import re
import stat
import sys
import tempfile
import zipfile
from pathlib import Path
from typing import Any


ROOT = Path(__file__).resolve().parent.parent
DEFAULT_DOCS = ROOT / "build" / "site-redesign-bppatfmu" / "docs"
DEFAULT_OUTPUT = ROOT / "site" / "reviewed-web.zip"
ZIP_EPOCH = (1980, 1, 1, 0, 0, 0)
MAX_ARCHIVE_BYTES = 100_000_000
SLUG_RE = re.compile(r"^[a-z0-9-]+$")


def read_json(path: Path) -> dict[str, Any]:
    try:
        value = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        fail(f"cannot read JSON {path}: {exc}")
    if not isinstance(value, dict):
        fail(f"expected a JSON object in {path}")
    return value


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def file_sha256(path: Path) -> str:
    digest = hashlib.sha256()
    try:
        with path.open("rb") as source:
            for chunk in iter(lambda: source.read(1024 * 1024), b""):
                digest.update(chunk)
    except OSError as exc:
        fail(f"cannot hash {path}: {exc}")
    return digest.hexdigest()


def fail(message: str) -> None:
    raise SystemExit(message)


def add_member(member_data: dict[str, bytes], name: str, data: bytes) -> None:
    if name.startswith("/") or ".." in Path(name).parts or "\\" in name:
        fail(f"unsafe archive path: {name}")
    if name in member_data:
        fail(f"duplicate archive path: {name}")
    member_data[name] = data


def archive_info(name: str) -> zipfile.ZipInfo:
    info = zipfile.ZipInfo(name, date_time=ZIP_EPOCH)
    info.compress_type = zipfile.ZIP_DEFLATED
    info.create_system = 3
    info.external_attr = (stat.S_IFREG | 0o644) << 16
    info.extra = b""
    info.comment = b""
    info._compresslevel = 9
    return info


def collect_bundle(docs: Path) -> tuple[dict[str, Any], dict[str, bytes]]:
    docs = docs.resolve()
    if not docs.is_dir():
        fail(f"rendered docs directory does not exist: {docs}")

    site_path = ROOT / "site.json"
    site = read_json(site_path)
    build_manifest_path = docs / "manifest.json"
    build_manifest = read_json(build_manifest_path)
    if build_manifest.get("preview") is not False:
        fail("source docs manifest is not a public build (preview must be false)")

    source_pages = site.get("pages")
    built_pages = build_manifest.get("pages")
    if not isinstance(source_pages, list) or not isinstance(built_pages, list):
        fail("site.json and docs/manifest.json must both contain page arrays")

    selected = [
        page for page in source_pages
        if page.get("origin", "rfwb") == "rfwb"
        and page.get("review", {}).get("status") == "passed"
    ]
    if not selected:
        fail("site.json has no passed RFwB pages")
    selected_slugs = [page.get("slug") for page in selected]
    if any(not isinstance(slug, str) or not SLUG_RE.fullmatch(slug) for slug in selected_slugs):
        fail("a passed RFwB page has an unsafe or invalid slug")
    if len(set(selected_slugs)) != len(selected_slugs):
        fail("site.json has duplicate passed RFwB slugs")

    built_by_slug: dict[str, dict[str, Any]] = {}
    for page in built_pages:
        slug = page.get("slug")
        if not isinstance(slug, str) or slug in built_by_slug:
            fail("docs manifest has a missing or duplicate page slug")
        built_by_slug[slug] = page
        if page.get("problems"):
            fail(f"source build has unresolved problems for {slug}: {page['problems']}")
        if page.get("review", {}).get("status") != "passed":
            fail(f"source public build contains a page not marked passed: {slug}")

    manifest_rfwb = {
        page["slug"] for page in built_pages if page.get("origin") == "rfwb"
    }
    if manifest_rfwb != set(selected_slugs):
        missing = sorted(set(selected_slugs) - manifest_rfwb)
        extra = sorted(manifest_rfwb - set(selected_slugs))
        fail(f"passed RFwB page set differs from source docs manifest; missing={missing}, extra={extra}")

    member_data: dict[str, bytes] = {}
    root_index = docs / "index.html"
    if not root_index.is_file():
        fail(f"public root index is missing: {root_index}")
    add_member(member_data, "index.html", root_index.read_bytes())

    page_records = []
    review_hashes: dict[str, str] = {}
    for source_page in selected:
        slug = source_page["slug"]
        built_page = built_by_slug.get(slug)
        if built_page is None:
            fail(f"passed RFwB page is absent from source docs manifest: {slug}")
        if built_page.get("origin") != "rfwb":
            fail(f"source docs page has unexpected origin for {slug}")
        if built_page.get("source") != source_page.get("source"):
            fail(f"source path differs between site and docs manifests for {slug}")
        if built_page.get("title") != source_page.get("title"):
            fail(f"title differs between site and docs manifests for {slug}")
        if built_page.get("review") != source_page.get("review"):
            fail(f"review record differs between site and docs manifests for {slug}")

        review_record = source_page.get("review", {}).get("record")
        if not isinstance(review_record, str) or ".." in Path(review_record).parts:
            fail(f"invalid review record path for {slug}")
        review_path = ROOT / review_record
        if not review_path.is_file():
            fail(f"passed page review record is missing for {slug}: {review_record}")
        review_hashes[slug] = file_sha256(review_path)

        source_files = source_page.get("files") or {}
        built_files = built_page.get("files") or {}
        if not isinstance(source_files, dict) or not isinstance(built_files, dict):
            fail(f"invalid file manifest for {slug}")
        if set(source_files) != set(built_files):
            fail(f"published file names differ between manifests for {slug}")
        if not source_files:
            fail(f"passed RFwB page has no declared scene/data files: {slug}")

        page_dir = docs / slug
        if not page_dir.is_dir():
            fail(f"rendered page directory is missing: {slug}")
        expected_names = {"index.html", *source_files.keys()}
        for published, relative_source in source_files.items():
            if not isinstance(published, str) or Path(published).name != published:
                fail(f"unsafe published file name for {slug}: {published!r}")
            built_file = built_files[published]
            if not isinstance(built_file, dict):
                fail(f"invalid built file record for {slug}/{published}")
            if built_file.get("from") != relative_source:
                fail(f"source data path differs between manifests for {slug}/{published}")
            if not isinstance(built_file.get("sha256"), str) or not re.fullmatch(r"[0-9a-f]{64}", built_file["sha256"]):
                fail(f"missing or invalid source hash for {slug}/{published}")
            if not isinstance(built_file.get("bytes"), int):
                fail(f"missing source byte count for {slug}/{published}")
            if not str(built_file.get("agreement", "")).startswith("passed"):
                fail(f"source agreement was not passed for {slug}/{published}")

            data_path = page_dir / published
            if not data_path.is_file():
                fail(f"published scene/data file is missing: {slug}/{published}")
            data = data_path.read_bytes()
            if len(data) != built_file["bytes"]:
                fail(f"byte count differs from source manifest for {slug}/{published}")
            if sha256(data) != built_file["sha256"]:
                fail(f"SHA-256 differs from source manifest for {slug}/{published}")
            add_member(member_data, f"{slug}/{published}", data)

            # Small scenes may have a generated JavaScript cache beside the JSON.
            if published.endswith(".json"):
                sidecar = published[:-5] + ".js"
                if (page_dir / sidecar).is_file():
                    expected_names.add(sidecar)

        page_index = page_dir / "index.html"
        if not page_index.is_file():
            fail(f"rendered page index is missing: {slug}/index.html")
        add_member(member_data, f"{slug}/index.html", page_index.read_bytes())

        direct_files = set()
        for entry in page_dir.iterdir():
            if entry.is_symlink() or not entry.is_file():
                fail(f"unexpected non-file or symlink in public page directory: {slug}/{entry.name}")
            direct_files.add(entry.name)
        unexpected = direct_files - expected_names
        missing = expected_names - direct_files
        if unexpected or missing:
            fail(f"unexpected or missing direct files in {slug}; unexpected={sorted(unexpected)}, missing={sorted(missing)}")

        for name in sorted(expected_names - {"index.html", *source_files.keys()}):
            sidecar_data = (page_dir / name).read_bytes()
            add_member(member_data, f"{slug}/{name}", sidecar_data)

        record = copy.deepcopy(built_page)
        record["review_record_sha256"] = review_hashes[slug]
        record["archive_files"] = {
            name: sha256(member_data[f"{slug}/{name}"])
            for name in sorted(expected_names)
        }
        page_records.append(record)

    # Keep the build manifest's original provenance fields and page records, but
    # narrow its pages to the passed RFwB subset represented by the archive.
    output_manifest = copy.deepcopy(build_manifest)
    output_manifest["pages"] = page_records
    output_manifest["preview"] = False
    output_manifest["bundle"] = {
        "format": "qtaim-reviewed-web-bundle-v1",
        "source_docs": os.path.relpath(docs, ROOT),
        "source_manifest_sha256": file_sha256(build_manifest_path),
        "site_manifest_sha256": file_sha256(site_path),
        "rfwb_revision": build_manifest.get("rfwb"),
        "included_page_count": len(page_records),
        "review_record_sha256": dict(sorted(review_hashes.items())),
        "archive_file_sha256": {
            name: sha256(data) for name, data in sorted(member_data.items())
        },
    }
    manifest_data = (json.dumps(output_manifest, ensure_ascii=False, indent=1) + "\n").encode("utf-8")
    add_member(member_data, "manifest.json", manifest_data)
    return output_manifest, member_data


def write_archive(output: Path, members: dict[str, bytes]) -> tuple[int, str]:
    output.parent.mkdir(parents=True, exist_ok=True)
    output = output.resolve()
    fd, temporary_name = tempfile.mkstemp(prefix=f".{output.name}.", suffix=".tmp", dir=output.parent)
    os.close(fd)
    temporary = Path(temporary_name)
    try:
        with zipfile.ZipFile(temporary, mode="w", allowZip64=False, compresslevel=9) as archive:
            for name in sorted(members):
                archive.writestr(archive_info(name), members[name], compress_type=zipfile.ZIP_DEFLATED, compresslevel=9)
        size = temporary.stat().st_size
        if size > MAX_ARCHIVE_BYTES:
            fail(f"compressed archive exceeds 100,000,000 bytes: {size}")
        digest = file_sha256(temporary)
        # Read every member back and check normalized metadata and its content hash.
        with zipfile.ZipFile(temporary, "r") as archive:
            if archive.namelist() != sorted(members):
                fail("archive member ordering is not deterministic")
            for info in archive.infolist():
                if info.date_time != ZIP_EPOCH or info.extra or info.comment:
                    fail(f"archive member has non-normalized metadata: {info.filename}")
                data = archive.read(info.filename)
                if data != members[info.filename]:
                    fail(f"archive member failed its round-trip check: {info.filename}")
        os.chmod(temporary, 0o644)
        os.replace(temporary, output)
        return size, digest
    finally:
        if temporary.exists():
            temporary.unlink()


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--docs", type=Path, default=DEFAULT_DOCS,
                        help=f"already-built public docs tree (default: {DEFAULT_DOCS})")
    parser.add_argument("--output", type=Path, default=DEFAULT_OUTPUT,
                        help=f"output ZIP path (default: {DEFAULT_OUTPUT})")
    args = parser.parse_args()

    _, members = collect_bundle(args.docs)
    size, digest = write_archive(args.output, members)
    print(f"wrote {args.output}: {len(members) - 1} content members, {size} compressed bytes, sha256 {digest}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
