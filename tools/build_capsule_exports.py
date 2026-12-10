#!/usr/bin/env python3
"""Build static Gemini and Gopher text editions from reviewed text-site HTML.

The input is the normalized ``text/`` directory emitted by
``tools/build_text_site.py`` plus the corresponding ``site.json``. This tool
does not build pages, fetch assets, or publish/configure a server.

Example:
    python3 tools/build_capsule_exports.py \
        --text-root docs/text --site-manifest site.json \
        --destination-parent ~/.local/share/qtaim-protocols/current \
        --mount-prefix /qtaim

The command writes ``gemini/`` and ``gopher/`` below the destination parent.
Existing exporter-owned files are reconciled using a hidden ownership
manifest. It refuses to overwrite an unowned file at a generated path.
"""

from __future__ import annotations

import argparse
from html import unescape
from html.parser import HTMLParser
import json
import os
from pathlib import Path, PurePosixPath
import posixpath
import re
import sys
import textwrap
from urllib.parse import quote, urlsplit, urlunsplit


TOOL_ID = "qtaim-capsule-exports"
MANIFEST_NAME = ".qtaim-capsule-manifest.json"
SLUG_RE = re.compile(r"^[a-z0-9][a-z0-9-]*$")
VOID_TAGS = {"area", "base", "br", "col", "embed", "hr", "img", "input", "link", "meta", "param", "source", "track", "wbr"}
DROP_TAGS = {"script", "style", "noscript", "template", "iframe", "object", "video", "audio"}
BLOCK_TAGS = {"address", "article", "blockquote", "dd", "div", "dl", "dt", "fieldset", "figcaption", "figure", "footer", "form", "h1", "h2", "h3", "h4", "h5", "h6", "header", "li", "main", "nav", "ol", "p", "pre", "section", "summary", "table", "tbody", "td", "tfoot", "th", "thead", "tr", "ul"}


# Explicit route order provides a short, human-curated path through the site.
# Prefixes add related pages as the reviewed collection grows. Remaining pages
# are placed under their manifest section so no reviewed text page is hidden.
TOPIC_SPECS = [
    {
        "id": "foundations",
        "title": "Foundations: density, basins, and atoms",
        "intro": "Start with the density and zero-flux surfaces, then follow the regional properties into the chemical Lagrangian.",
        "slugs": ["bo-spine", "bg-critical-points", "qa-zero-flux", "lchem", "iqa-model", "qa-virial", "qa-where-is-potential", "qa-coverage-lchem"],
    },
    {
        "id": "molecules",
        "title": "Molecules and finite-mass examples",
        "intro": "A path from clamped-nucleus molecular examples to field response, dissociation, and finite-mass calculations.",
        "slugs": ["h2p-bo", "hehp-bo", "h2-bo", "h3p-bo", "h2p-vibration", "h2p-nonbo", "hdp-mass-ramp"],
        "prefixes": ["h2p-", "hehp-", "h2-", "h3p-", "hdp-", "h4-"],
    },
    {
        "id": "fields-time",
        "title": "Fields, motion, and time dependence",
        "intro": "Static and driven fields, response observables, and questions about how atomic surfaces move.",
        "slugs": ["h2p-field", "h2p-driven", "h2p-laser", "h2p-sta", "essay-qtaim-in-time", "research-dirac-transport"],
    },
    {
        "id": "relativistic",
        "title": "Relativistic and spacetime AIM",
        "intro": "Reviewed studies of relativistic densities, moving surfaces, and spacetime basin observables.",
        "slugs": ["research-oneelec-surfaces", "research-ga-multivector-stress", "research-dirac-transport", "research-heavy-hydride-surfaces", "research-dirac-surfaces", "research-spacetime-cp-tests", "research-spacetime-basin-balances"],
        "prefixes": ["research-dirac-", "research-ga-", "research-heavy-", "research-oneelec-", "research-spacetime-"],
    },
    {
        "id": "zoo",
        "title": "DIRAC Zoo",
        "intro": "Browse the reviewed DIRAC examples, their molecular graphs, and the recorded basin analysis.",
        "slugs": ["zoo/dirac"],
    },
    {
        "id": "questions",
        "title": "Questions and answers",
        "intro": "Short, focused answers about AIM definitions, boundary laws, molecular examples, and scope.",
        "prefixes": ["qa-"],
    },
    {
        "id": "mathematics",
        "title": "Mathematics and methods",
        "intro": "Background on derivatives, Green functions, density matrices, variational methods, and the library interface.",
        "slugs": ["atlas-tetrahedrane", "conventions", "wfx-standard"],
        "prefixes": ["bg-"],
    },
    {
        "id": "essays",
        "title": "Essays and commentary",
        "intro": "Longer perspectives on how AIM ideas connect to chemistry and neighboring approaches.",
        "prefixes": ["essay-", "commentary-"],
    },
    {
        "id": "models",
        "title": "Worked models and controls",
        "intro": "Small exactly specified models, numerical controls, and selected research examples.",
        "slugs": ["research-duffy-toroidal", "research-ga-graphics-reconstruction", "research-second-variation", "research-lih-rocksalt", "research-toy-spacetime", "research-toy-lchem"],
        "prefixes": ["toy-"],
    },
]

# These reviewed static text inventories are published beside the Zoo article
# and useful from clients that cannot render the interactive catalogue.
TEXT_DOWNLOAD_SPECS = {
    "zoo/dirac": (
        ("cases.txt", "Plain-text case index"),
        ("scenes.txt", "Plain-text scene availability"),
    ),
}


class Node:
    __slots__ = ("tag", "attrs", "children")

    def __init__(self, tag: str = "", attrs=None):
        self.tag = tag.lower()
        self.attrs = dict(attrs or ())
        self.children: list[Node | str] = []


class ArticleParser(HTMLParser):
    """Small tolerant tree builder for the normalized HTML text mirror."""

    def __init__(self):
        super().__init__(convert_charrefs=True)
        self.root = Node("root")
        self.stack = [self.root]
        self.drop_stack: list[str] = []

    def handle_starttag(self, tag, attrs):
        tag = tag.lower()
        if self.drop_stack:
            if tag == self.drop_stack[-1] and tag not in VOID_TAGS:
                self.drop_stack.append(tag)
            return
        if tag in DROP_TAGS:
            if tag not in VOID_TAGS:
                self.drop_stack.append(tag)
            return
        node = Node(tag, attrs)
        self.stack[-1].children.append(node)
        if tag not in VOID_TAGS:
            self.stack.append(node)

    def handle_startendtag(self, tag, attrs):
        tag = tag.lower()
        if self.drop_stack or tag in DROP_TAGS:
            return
        self.stack[-1].children.append(Node(tag, attrs))

    def handle_endtag(self, tag):
        tag = tag.lower()
        if self.drop_stack:
            if tag == self.drop_stack[-1]:
                self.drop_stack.pop()
            return
        for index in range(len(self.stack) - 1, 0, -1):
            if self.stack[index].tag == tag:
                del self.stack[index:]
                return

    def handle_data(self, data):
        if data and not self.drop_stack:
            self.stack[-1].children.append(data)


def parse_html(source: str) -> Node:
    parser = ArticleParser()
    parser.feed(source)
    parser.close()
    return parser.root


def descendants(node: Node, tag: str):
    for child in node.children:
        if isinstance(child, Node):
            if child.tag == tag:
                yield child
            yield from descendants(child, tag)


def plain_text(node: Node | str) -> str:
    if isinstance(node, str):
        return node
    return "".join(plain_text(child) for child in node.children)


def clean_text(value: str) -> str:
    value = unescape(value).replace("\x00", " ").replace("\r", " ")
    return re.sub(r"[\t\f\v ]+", " ", value).strip()


def select_article_content(root: Node) -> Node:
    mains = list(descendants(root, "main"))
    if not mains:
        return root
    # build_text_site wraps its generated navigation header and article body in
    # <main>. Remove only that generated header; keep article headers intact.
    selected = mains[-1]
    filtered = Node("main")
    for child in selected.children:
        if isinstance(child, Node) and child.tag == "p" and clean_text(plain_text(child)).casefold() == "question: none":
            continue
        if isinstance(child, Node) and child.tag == "header":
            header_text = plain_text(child).casefold()
            if "visual original" in header_text and "text directory" in header_text:
                continue
        filtered.children.append(child)
    return filtered


def page_canonical(base: str, slug: str) -> str:
    return base.rstrip("/") + "/" + quote(slug, safe="/-") + "/"


def mounted_path(mount_prefix: str, local_path: str) -> str:
    if not local_path.startswith("/"):
        raise ValueError(f"local route must start with '/': {local_path!r}")
    return mount_prefix.rstrip("/") + local_path


def resolve_href(href: str, current: str, included: set[str], base: str, protocol: str,
                 mount_prefix: str = "", local_downloads: dict[str, str] | None = None) -> str | None:
    href = (href or "").strip()
    if not href or href.lower().startswith("javascript:"):
        return None
    parsed = urlsplit(href)
    if parsed.scheme in {"http", "https", "mailto", "tel", "ftp"}:
        return href
    if parsed.netloc:
        return href
    if href.startswith("#"):
        if protocol == "gemini":
            return mounted_path(mount_prefix, f"/articles/{quote(current, safe='/-')}.gmi") + href
        return page_canonical(base, current) + href

    normalized = posixpath.normpath(posixpath.join("text", current, parsed.path)).lstrip("./")
    if protocol == "gemini" and local_downloads and normalized in local_downloads:
        target = mounted_path(mount_prefix, local_downloads[normalized])
        suffix = (("?" + parsed.query) if parsed.query else "") + (("#" + parsed.fragment) if parsed.fragment else "")
        return target + suffix
    suffix = ("?" + parsed.query if parsed.query else "") + ("#" + parsed.fragment if parsed.fragment else "")
    all_parts = PurePosixPath(normalized).parts
    if not all_parts or normalized in {"text", "text/index.html"}:
        return mounted_path(mount_prefix, "/") + suffix if protocol == "gemini" else base + suffix
    parts = all_parts[1:] if all_parts[0] == "text" else all_parts
    route_matches = sorted(
        ((slug, PurePosixPath(slug).parts) for slug in included),
        key=lambda item: len(item[1]),
        reverse=True,
    )
    route = next(((slug, route_parts) for slug, route_parts in route_matches
                  if tuple(parts[:len(route_parts)]) == route_parts), None)
    if all_parts[0] == "text" and route is None:
        return mounted_path(mount_prefix, "/") + suffix if protocol == "gemini" else base + suffix
    if route is not None:
        first, route_parts = route
        tail = parts[len(route_parts):]
        if protocol == "gemini" and not tail:
            return mounted_path(mount_prefix, f"/articles/{quote(first, safe='/-')}.gmi") + suffix
        if protocol == "gemini" and tail == ("index.html",):
            return mounted_path(mount_prefix, f"/articles/{quote(first, safe='/-')}.gmi") + suffix
        target = page_canonical(base, first)
        if tail:
            target += "/".join(quote(part, safe="-._~") for part in tail)
        if protocol == "gemini" and not tail:
            return mounted_path(mount_prefix, f"/articles/{quote(first, safe='/-')}.gmi") + suffix
        return target + suffix
    if all_parts[0] == "assets":
        return base.rstrip("/") + "/" + "/".join(quote(part, safe="-._~") for part in all_parts) + suffix
    if all_parts[0] in {"", "."}:
        return None
    # A local page/data path that is not a mirrored article remains available
    # from the canonical HTTPS site. This also covers page-specific downloads.
    return base.rstrip("/") + "/" + "/".join(quote(part, safe="-._~") for part in all_parts) + suffix


class ArticleRenderer:
    def __init__(self, protocol: str, current: str, included: set[str], base: str,
                 mount_prefix: str = "", local_downloads: dict[str, str] | None = None):
        self.protocol = protocol
        self.current = current
        self.included = included
        self.base = base
        self.mount_prefix = mount_prefix
        self.local_downloads = local_downloads or {}
        self.links: list[tuple[str, str]] = []
        self.link_ids: dict[tuple[str, str], int] = {}
        self.pre_blocks: dict[str, str] = {}

    def register_link(self, node: Node) -> str:
        label = clean_text("".join(self.inline(child) for child in node.children))
        href = resolve_href(node.attrs.get("href", ""), self.current, self.included, self.base,
                            self.protocol, self.mount_prefix, self.local_downloads)
        if not href:
            return label
        if not label:
            label = href
        key = (href, label)
        number = self.link_ids.get(key)
        if number is None:
            number = len(self.links) + 1
            self.link_ids[key] = number
            self.links.append(key)
        return f"{label} [{number}]"

    def inline(self, node: Node | str) -> str:
        if isinstance(node, str):
            return node
        tag = node.tag
        if tag == "a":
            return self.register_link(node)
        if tag == "img":
            alt = clean_text(node.attrs.get("alt", "") or node.attrs.get("title", ""))
            return f"[Image: {alt}]" if alt else "[Image omitted]"
        if tag == "svg":
            label = clean_text(node.attrs.get("aria-label", "") or node.attrs.get("title", ""))
            return f"[Diagram: {label}]" if label else "[Diagram omitted]"
        if tag == "canvas":
            label = clean_text(node.attrs.get("aria-label", "") or node.attrs.get("title", ""))
            return f"[Interactive graphic omitted: {label}]" if label else "[Interactive graphic omitted]"
        if tag == "br":
            return "\n"
        value = "".join(self.inline(child) for child in node.children)
        value = re.sub(r"\s+", " ", value)
        if tag == "sup" and value:
            return f"^({value.strip()})"
        if tag == "sub" and value:
            return f"_({value.strip()})"
        if tag == "abbr" and node.attrs.get("title"):
            return f"{value} ({clean_text(node.attrs['title'])})"
        return value

    def _children(self, node: Node, depth: int = 0) -> list[str]:
        lines: list[str] = []
        for child in node.children:
            if isinstance(child, str):
                text = clean_text(child)
                if text:
                    lines.extend(wrap_text(text, 88 if self.protocol == "gemini" else 76))
                continue
            lines.extend(self.block(child, depth))
        return collapse_blank_lines(lines)

    def block(self, node: Node, depth: int = 0) -> list[str]:
        tag = node.tag
        if tag == "nav":
            return []
        if tag == "footer":
            footer_text = clean_text(plain_text(node)).casefold()
            nav_footer = footer_text.startswith(("aim ·", "qtaim ·", "visual original · text directory", "visual original"))
            provenance = any(marker in footer_text for marker in ("scene:", "basis:", "independently reviewed", "text and figures", "doi:", "source:"))
            if nav_footer and not provenance:
                return []
            return self._children(node, depth)
        if tag == "header":
            header_text = plain_text(node).casefold()
            if "visual original" in header_text and "text directory" in header_text:
                return []
        if tag in {"html", "head", "body", "title", "meta", "link", "header", "summary"}:
            return self._children(node, depth)
        if tag in {"script", "style", "noscript", "template"}:
            return []
        if tag in {"h1", "h2", "h3", "h4", "h5", "h6"}:
            text = clean_text(self.inline(node))
            level = min(int(tag[1]), 3)
            return ["#" * level + " " + text] if text else []
        if tag == "p":
            text = clean_text(self.inline(node))
            return wrap_text(text, 88 if self.protocol == "gemini" else 76) if text else []
        if tag == "pre":
            raw = "".join(plain_text(child) for child in node.children)
            token = f"@@QTAIM_PRE_{len(self.pre_blocks)}@@"
            self.pre_blocks[token] = raw
            return [token]
        if tag in {"ul", "ol"}:
            result: list[str] = []
            number = 1
            for child in node.children:
                if not isinstance(child, Node) or child.tag != "li":
                    continue
                marker = "* " if tag == "ul" else f"{number}. "
                item_lines = self.list_item(child, depth + 1)
                if item_lines:
                    if item_lines[0] in self.pre_blocks:
                        result.append("  " * depth + marker.rstrip())
                        result.extend(line if line in self.pre_blocks else "  " * (depth + 1) + line
                                      for line in item_lines)
                    else:
                        result.append("  " * depth + marker + item_lines[0])
                        result.extend(line if line in self.pre_blocks else "  " * (depth + 1) + line
                                      for line in item_lines[1:])
                number += 1
            return result
        if tag == "li":
            return self.list_item(node, depth)
        if tag in {"table", "thead", "tbody", "tfoot"}:
            result: list[str] = []
            for row in descendants(node, "tr") if tag == "table" else [c for c in node.children if isinstance(c, Node) and c.tag == "tr"]:
                cells = [clean_text(self.inline(cell)) for cell in row.children if isinstance(cell, Node) and cell.tag in {"td", "th"}]
                if cells:
                    result.extend(wrap_text(" | ".join(cells), 88 if self.protocol == "gemini" else 76))
            return result
        if tag == "tr":
            cells = [clean_text(self.inline(cell)) for cell in node.children if isinstance(cell, Node) and cell.tag in {"td", "th"}]
            return wrap_text(" | ".join(cells), 88 if self.protocol == "gemini" else 76) if cells else []
        if tag == "blockquote":
            content = self._children(node, depth)
            return ["> " + line if line else "" for line in content]
        if tag == "hr":
            return ["────────────────────"]
        if tag in {"img", "svg", "canvas"}:
            text = clean_text(self.inline(node))
            return wrap_text(text, 88 if self.protocol == "gemini" else 76) if text else []
        if tag in {"dt", "dd"}:
            text = clean_text(self.inline(node))
            prefix = "" if tag == "dt" else "  "
            return wrap_text(prefix + text, 88 if self.protocol == "gemini" else 76) if text else []
        if tag == "figure":
            return self._children(node, depth)
        if tag in BLOCK_TAGS or tag in {"main", "section", "div", "article", "figure", "details", "form"}:
            return self._children(node, depth)
        text = clean_text(self.inline(node))
        return wrap_text(text, 88 if self.protocol == "gemini" else 76) if text else []

    def list_item(self, node: Node, depth: int) -> list[str]:
        result: list[str] = []
        inline_nodes: list[Node | str] = []

        def flush_inline():
            text = clean_text("".join(self.inline(child) for child in inline_nodes))
            if text:
                result.extend(wrap_text(text, 86 if self.protocol == "gemini" else 74))
            inline_nodes.clear()

        for child in node.children:
            if isinstance(child, Node) and child.tag in {"pre", "ul", "ol", "p", "table", "blockquote", "figure", "div", "section"}:
                flush_inline()
                result.extend(self.block(child, depth))
            else:
                inline_nodes.append(child)
        flush_inline()
        return result

    def expand_pre_blocks(self, text: str) -> str:
        for token, raw in self.pre_blocks.items():
            if self.protocol == "gemini":
                if "```" in raw:
                    raise ValueError("Gemtext cannot safely fence a preformatted block that contains triple backticks")
                fenced = "```\n" + raw
                if not raw.endswith("\n"):
                    fenced += "\n"
                fenced += "```"
            else:
                fenced = raw
            text = text.replace(token, fenced)
        return text


def wrap_text(value: str, width: int) -> list[str]:
    value = re.sub(r"\s+", " ", value).strip()
    if not value:
        return []
    return textwrap.wrap(value, width=width, break_long_words=False, break_on_hyphens=False) or [value]


def collapse_blank_lines(lines: list[str]) -> list[str]:
    result: list[str] = []
    for line in lines:
        if line == "" and (not result or result[-1] == ""):
            continue
        result.append(line.rstrip())
    while result and result[-1] == "":
        result.pop()
    return result


def add_block(lines: list[str], block: list[str]) -> None:
    block = collapse_blank_lines(block)
    if not block:
        return
    if lines and lines[-1] != "":
        lines.append("")
    lines.extend(block)


def article_source(text_root: Path, slug: str) -> Path:
    return text_root / slug / "index.html"


def title_sort(page: dict) -> tuple[str, str]:
    return (str(page.get("title", page["slug"])).casefold(), page["slug"])


def safe_slug(slug: str) -> bool:
    return bool(SLUG_RE.fullmatch(slug))


def safe_article_slug(slug: str) -> bool:
    """Accept slash-separated site routes whose individual segments are safe slugs."""
    return isinstance(slug, str) and bool(slug) and all(safe_slug(part) for part in slug.split("/"))


def make_topics(pages: list[dict], sections: list[dict]) -> tuple[list[dict], dict[str, str]]:
    by_slug = {page["slug"]: page for page in pages}
    topics: list[dict] = []
    membership: dict[str, str] = {}
    assigned: set[str] = set()
    for spec in TOPIC_SPECS:
        explicit = [slug for slug in spec.get("slugs", []) if slug in by_slug]
        dynamic = [page["slug"] for page in pages
                   if page["slug"] not in explicit
                   and any(page["slug"].startswith(prefix) for prefix in spec.get("prefixes", []))]
        slugs = list(dict.fromkeys(explicit + [p["slug"] for p in sorted((by_slug[s] for s in dynamic), key=title_sort)]))
        if not slugs:
            continue
        topics.append({**spec, "slugs": slugs})
        for slug in slugs:
            membership.setdefault(slug, spec["id"])
            assigned.add(slug)

    section_titles = {section.get("id"): section.get("title", section.get("slug", "More reading")) for section in sections}
    remaining = [page for page in pages if page["slug"] not in assigned]
    groups: dict[str, list[dict]] = {}
    for page in remaining:
        section = str(page.get("section") or "other")
        groups.setdefault(section, []).append(page)
    for section, entries in groups.items():
        topic_id = "more-" + (section if safe_slug(section) else "other")
        title = "Additional reading: " + str(section_titles.get(section, "Other articles"))
        entries.sort(key=title_sort)
        topics.append({
            "id": topic_id,
            "title": title,
            "intro": "Reviewed articles in this site section that are not in the shorter curated pathways.",
            "slugs": [page["slug"] for page in entries],
        })
        for page in entries:
            membership.setdefault(page["slug"], topic_id)

    news = next((section for section in sections if section.get("id") == "new"), None)
    if news:
        reading = []
        for group in news.get("reading", []):
            slugs = [slug for slug in group["pages"] if slug in by_slug]
            if slugs:
                reading.append({"title": group["title"], "intro": group.get("text", ""), "slugs": slugs})
        if reading:
            topics.insert(0, {"id": "whats-new", "title": news["title"], "intro": news["lede"], "reading": reading})
    return topics, membership


def gemtext_link(url: str, label: str) -> str:
    label = clean_text(label).replace("\t", " ") or url
    return f"=> {url} {label}"


def gopher_info(label: str) -> str:
    rows = wrap_text(clean_text(label).replace("\t", " "), 65) or [""]
    return "\n".join(f"i{row}\t" for row in rows)


def gopher_item(kind: str, label: str, selector: str) -> str:
    if kind not in {"0", "1"}:
        raise ValueError(f"unsupported Gopher menu item type: {kind}")
    if not selector.startswith("/") or "\t" in selector or "\r" in selector or "\n" in selector:
        raise ValueError(f"invalid local Gopher selector: {selector!r}")
    label = textwrap.shorten(clean_text(label).replace("\t", " "), width=62, placeholder="…")
    return f"{kind}{label}\t{selector}"


def gemini_topic(topic: dict, pages: dict[str, dict], mount_prefix: str) -> str:
    home = mounted_path(mount_prefix, "/")
    lines = ["# " + topic["title"], "", topic["intro"], "", gemtext_link(home, "AIM text edition")]
    for group in topic.get("reading") or [{"title": "Articles", "slugs": topic["slugs"]}]:
        lines.extend(["", "## " + group["title"]])
        if group.get("intro"):
            lines.append(group["intro"])
        for slug in group["slugs"]:
            page = pages[slug]
            lines.append(gemtext_link(mounted_path(mount_prefix, f"/articles/{quote(slug, safe='/-')}.gmi"), page.get("title", slug)))
            for download in page.get("text_downloads", []):
                lines.append(gemtext_link(mounted_path(mount_prefix, download["route"]), download["label"]))
    return "\n".join(lines) + "\n"


def gopher_topic(topic: dict, pages: dict[str, dict], mount_prefix: str) -> str:
    lines = [gopher_info(topic["title"]), gopher_info(topic["intro"]), gopher_info(""),
             gopher_item("1", "Main menu", mounted_path(mount_prefix, "/"))]
    for group in topic.get("reading") or [{"slugs": topic["slugs"]}]:
        if group.get("title"):
            lines.extend([gopher_info(""), gopher_info(group["title"])])
        if group.get("intro"):
            lines.append(gopher_info(group["intro"]))
        for slug in group["slugs"]:
            page = pages[slug]
            lines.append(gopher_item("0", page.get("label") or page.get("title", slug),
                                     mounted_path(mount_prefix, f"/articles/{quote(slug, safe='/-')}.txt")))
            for download in page.get("text_downloads", []):
                lines.append(gopher_item("0", download["label"],
                                         mounted_path(mount_prefix, download["route"])))
    return "\n".join(lines) + "\n"


def alphabetical_topic(pages: list[dict]) -> dict:
    return {
        "id": "a-z",
        "title": "All articles A–Z",
        "intro": "Every available article in the reviewed text edition, ordered by title.",
        "slugs": [page["slug"] for page in sorted(pages, key=title_sort)],
    }


def article_text(page: dict, source: Path, base: str, topic_id: str, included: set[str], protocol: str,
                 mount_prefix: str, local_downloads: dict[str, str] | None = None) -> tuple[str, bool]:
    tree = parse_html(source.read_text(encoding="utf-8"))
    content = select_article_content(tree)
    renderer = ArticleRenderer(protocol, page["slug"], included, base, mount_prefix, local_downloads)
    body = renderer._children(content)
    title = clean_text(page.get("title", page["slug"]))
    canonical = page_canonical(base, page["slug"])
    has_figure_fallback = bool(re.search(r"\[(?:Image|Diagram|Interactive graphic)", plain_text(content), flags=re.I))
    if protocol == "gemini":
        lines = ["# " + title,
                 gemtext_link(mounted_path(mount_prefix, "/"), "AIM reading room"),
                 gemtext_link(mounted_path(mount_prefix, f"/topics/{quote(topic_id, safe='-')}.gmi"), "Browse this topic"),
                 gemtext_link(canonical, "Read the illustrated web version")]
        if has_figure_fallback:
            lines.append(gemtext_link(canonical, "View figures and interactive graphics"))
        add_block(lines, body)
        if renderer.links:
            add_block(lines, ["## Links"] + [gemtext_link(url, f"[{i}] {label}") for i, (url, label) in enumerate(renderer.links, 1)])
        text = renderer.expand_pre_blocks("\n".join(lines))
        if not text.endswith("\n"):
            text += "\n"
        return text, has_figure_fallback

    lines = [title, "=" * min(len(title), 76),
             "AIM plain-text reading copy",
             "Illustrated web version: " + canonical,
             "Use your client's Back command to return to the topic menu."]
    if has_figure_fallback:
        lines.append("View figures and interactive graphics in the web version above.")
    lines.append("")
    lines.extend(body)
    if renderer.links:
        add_block(lines, ["Links"] + [f"[{i}] {label}: {url}" for i, (url, label) in enumerate(renderer.links, 1)])
    text = renderer.expand_pre_blocks("\n".join(lines))
    if not text.endswith("\n"):
        text += "\n"
    return text, has_figure_fallback


FIRST_READ_SLUGS = ["bo-spine", "tutorial-punctured-basin", "research-dirac-surfaces",
                    "research-spacetime-cp-tests", "lchem", "guide-glossary"]


def landing_gemini(site: dict, topics: list[dict], pages: list[dict], missing: list[str], base: str,
                   mount_prefix: str) -> str:
    by_slug = {page["slug"]: page for page in pages}
    lines = [
        "# AIM Reading Room",
        "",
        "AIM follows Bader’s atomic basins into relativistic spacetime. His Quantum Theory of Atoms in Molecules is widely known as QTAIM.",
        "",
        "Read how electron density defines a basin, how to integrate over it, and what changes when it moves. Articles include equations, figure captions, and fixed-width diagrams.",
        "",
        gemtext_link(base, "Illustrated web edition"),
    ]
    if mount_prefix:
        lines.append(gemtext_link("/", "Eric C. Brown"))
    lines.extend(["", "## A few first reads"])
    for slug in FIRST_READ_SLUGS:
        page = by_slug.get(slug)
        if page:
            lines.append(gemtext_link(mounted_path(mount_prefix, f"/articles/{quote(slug, safe='-')}.gmi"), page.get("title", slug)))
    lines.extend([
        "",
        "## Browse by topic",
    ])
    for topic in topics:
        lines.append(gemtext_link(mounted_path(mount_prefix, f"/topics/{quote(topic['id'], safe='-')}.gmi"), topic["title"]))
    lines.extend(["", gemtext_link(mounted_path(mount_prefix, "/topics/a-z.gmi"), "All articles A–Z"), "", "## About this copy",
                  f"The collection contains {len(pages)} independently reviewed articles.",
                  "Use the A–Z index or a topic menu to find an article."])
    if missing:
        lines.append(f"{len(missing)} reviewed manifest entries had no normalized text page and were not exported.")
    return "\n".join(lines) + "\n"


def landing_gopher(site: dict, topics: list[dict], pages: list[dict], missing: list[str], base: str,
                   mount_prefix: str) -> str:
    by_slug = {page["slug"]: page for page in pages}
    lines = [
        gopher_info("Welcome to the AIM reading room"),
        gopher_info("AIM follows Bader's QTAIM basins into relativistic spacetime."),
        gopher_info("Follow the electron density from static basins to moving atoms."),
        gopher_info("Read the equations, captions, and fixed-width diagrams."),
        gopher_info(f"The collection contains {len(pages)} independently reviewed articles."),
        gopher_info("Illustrated web edition: " + base),
        gopher_info(""),
    ]
    if mount_prefix:
        lines.append(gopher_item("1", "Eric C. Brown", "/"))
    lines.append(gopher_info("A few first reads"))
    for slug in FIRST_READ_SLUGS:
        page = by_slug.get(slug)
        if page:
            lines.append(gopher_item("0", page.get("label") or page.get("title", slug),
                                     mounted_path(mount_prefix, f"/articles/{quote(slug, safe='-')}.txt")))
    lines.extend([
        gopher_info(""),
        gopher_info("Browse curated topics"),
    ])
    for topic in topics:
        lines.append(gopher_item("1", topic["title"], mounted_path(mount_prefix, f"/topics/{quote(topic['id'], safe='-')}")))
    lines.append(gopher_item("1", "All articles A–Z", mounted_path(mount_prefix, "/topics/a-z")))
    if missing:
        lines.append(gopher_info(f"Note: {len(missing)} reviewed manifest entries had no normalized text page."))
    return "\n".join(lines) + "\n"


def _safe_relative(name: str) -> Path:
    path = PurePosixPath(name)
    if path.is_absolute() or not path.parts or any(part in {"", ".", ".."} for part in path.parts):
        raise ValueError(f"unsafe exporter manifest path: {name!r}")
    return Path(*path.parts)


def _read_previous_manifest(root: Path) -> set[str]:
    manifest_path = root / MANIFEST_NAME
    if not manifest_path.exists():
        return set()
    data = json.loads(manifest_path.read_text(encoding="utf-8"))
    if data.get("tool") != TOOL_ID or data.get("schema_version") != 1:
        raise ValueError(f"refusing to use unrecognized export manifest: {manifest_path}")
    files = data.get("files")
    if not isinstance(files, list) or any(not isinstance(name, str) for name in files):
        raise ValueError(f"invalid files list in export manifest: {manifest_path}")
    for name in files:
        _safe_relative(name)
    return set(files)


def _atomic_write(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_name(path.name + ".tmp")
    temporary.write_text(text, encoding="utf-8", newline="\n")
    os.replace(temporary, path)


def write_export(root: Path, files: dict[str, str], metadata: dict) -> None:
    root = root.expanduser().resolve()
    old_files = _read_previous_manifest(root) if root.exists() else set()
    new_files = set(files)
    if MANIFEST_NAME in new_files:
        raise ValueError(f"generated files may not replace {MANIFEST_NAME}")
    for name in new_files:
        relative = _safe_relative(name)
        target = root / relative
        if target.exists() and name not in old_files:
            raise FileExistsError(f"refusing to overwrite unowned export destination: {target}")
        parent = target.parent
        while parent != root and parent.is_relative_to(root):
            if parent.is_symlink():
                raise ValueError(f"refusing to write through destination symlink: {parent}")
            parent = parent.parent
    root.mkdir(parents=True, exist_ok=True)
    for name, content in files.items():
        _atomic_write(root / _safe_relative(name), content)
    stale = old_files - new_files
    for name in sorted(stale, reverse=True):
        target = root / _safe_relative(name)
        if target.is_symlink():
            raise ValueError(f"refusing to remove exporter-owned symlink: {target}")
        if target.is_file():
            target.unlink()
    for directory in sorted((p for p in root.rglob("*") if p.is_dir()), key=lambda p: len(p.parts), reverse=True):
        try:
            directory.rmdir()
        except OSError:
            pass
    manifest = {**metadata, "tool": TOOL_ID, "schema_version": 1, "files": sorted(new_files)}
    _atomic_write(root / MANIFEST_NAME, json.dumps(manifest, ensure_ascii=False, indent=2) + "\n")


def validate_site(site: dict, manifest_path: Path) -> tuple[list[dict], list[dict]]:
    pages = site.get("pages")
    if not isinstance(pages, list):
        raise ValueError("site manifest must contain a pages list")
    sections = site.get("sections", [])
    seen: set[str] = set()
    reviewed: list[dict] = []
    excluded: list[dict] = []
    for page in pages:
        if not isinstance(page, dict):
            continue
        slug = page.get("slug")
        if not isinstance(slug, str) or not safe_article_slug(slug):
            raise ValueError(f"invalid article slug in site manifest: {slug!r}")
        if slug in seen:
            raise ValueError(f"duplicate article slug in site manifest: {slug}")
        seen.add(slug)
        review = page.get("review")
        if not isinstance(review, dict) or review.get("status") != "passed":
            excluded.append({"slug": slug, "status": review.get("status") if isinstance(review, dict) else None})
            continue
        record = review.get("record")
        if not isinstance(record, str) or not record.strip():
            raise ValueError(f"{slug}: review.status is passed but review.record is missing")
        reviewed.append(page)
    canonical = site.get("url")
    parsed = urlsplit(str(canonical or ""))
    if parsed.scheme != "https" or not parsed.netloc:
        raise ValueError(f"site manifest needs a canonical HTTPS url; got {canonical!r}")
    return reviewed, sections if isinstance(sections, list) else []


def normalize_mount_prefix(value: str) -> str:
    value = (value or "").strip()
    if value in {"", "/"}:
        return ""
    if not value.startswith("/") or "?" in value or "#" in value or "\\" in value:
        raise ValueError("--mount-prefix must be empty or an absolute path such as /qtaim")
    if value.endswith("/"):
        value = value.rstrip("/")
    if "//" in value:
        raise ValueError("--mount-prefix may not contain an empty path component")
    parts = value.split("/")[1:]
    if not parts or any(not part or part in {".", ".."} for part in parts):
        raise ValueError("--mount-prefix may not contain empty, '.' or '..' path components")
    if any(not re.fullmatch(r"[A-Za-z0-9._~-]+", part) for part in parts):
        raise ValueError("--mount-prefix components may use letters, digits, dot, underscore, tilde, and hyphen")
    return "/" + "/".join(parts)


def build_exports(text_root: Path, site_path: Path, gemini_root: Path, gopher_root: Path,
                  mount_prefix: str = "") -> dict:
    text_root = text_root.expanduser().resolve()
    site_path = site_path.expanduser().resolve()
    mount_prefix = normalize_mount_prefix(mount_prefix)
    if not (text_root / "index.html").is_file():
        raise FileNotFoundError(f"normalized text directory is missing its index: {text_root / 'index.html'}")
    site = json.loads(site_path.read_text(encoding="utf-8"))
    reviewed_pages, sections = validate_site(site, site_path)
    canonical_base = str(site["url"]).rstrip("/") + "/"
    pages: list[dict] = []
    missing: list[str] = []
    for page in reviewed_pages:
        source = article_source(text_root, page["slug"])
        if not source.is_file():
            missing.append(page["slug"])
            continue
        pages.append(page)
    if not pages:
        raise ValueError("no reviewed normalized article pages were found under --text-root")

    topics, topic_for_slug = make_topics(pages, sections)
    pages_by_slug: dict[str, dict] = {}
    local_downloads: dict[str, str] = {}
    gemini_files: dict[str, str] = {}
    gopher_files: dict[str, str] = {}
    for page in pages:
        slug = page["slug"]
        page_with_downloads = {**page, "text_downloads": []}
        for filename, label in TEXT_DOWNLOAD_SPECS.get(slug, ()):
            source = article_source(text_root, slug).parent / "data" / filename
            if not source.is_file():
                continue
            route = f"/{slug}/data/{filename}"
            relative_path = f"{slug}/data/{filename}"
            content = source.read_text(encoding="utf-8")
            gemini_files[relative_path] = content
            gopher_files[relative_path] = content
            page_with_downloads["text_downloads"].append({"label": label, "route": route})
            local_downloads[relative_path] = route
        pages_by_slug[slug] = page_with_downloads
    included = set(pages_by_slug)
    az = alphabetical_topic(pages)

    gemini_files["index.gmi"] = landing_gemini(site, topics, pages, missing, canonical_base, mount_prefix)
    gopher_files["gophermap"] = landing_gopher(site, topics, pages, missing, canonical_base, mount_prefix)

    for topic in topics:
        gemini_files[f"topics/{topic['id']}.gmi"] = gemini_topic(topic, pages_by_slug, mount_prefix)
        gopher_files[f"topics/{topic['id']}.gophermap"] = gopher_topic(topic, pages_by_slug, mount_prefix)
    gemini_files["topics/a-z.gmi"] = gemini_topic(az, pages_by_slug, mount_prefix)
    gopher_files["topics/a-z.gophermap"] = gopher_topic(az, pages_by_slug, mount_prefix)

    figure_count = 0
    for page in pages:
        slug = page["slug"]
        topic_id = topic_for_slug[slug]
        source = article_source(text_root, slug)
        export_page = pages_by_slug[slug]
        gemini_article, has_figures = article_text(export_page, source, canonical_base, topic_id,
                                                   included, "gemini", mount_prefix, local_downloads)
        gopher_article, _ = article_text(export_page, source, canonical_base, topic_id,
                                         included, "gopher", mount_prefix, local_downloads)
        gemini_files[f"articles/{slug}.gmi"] = gemini_article
        gopher_files[f"articles/{slug}.txt"] = gopher_article
        figure_count += int(has_figures)

    common_meta = {
        "canonical_site": canonical_base,
        "mount_prefix": mount_prefix,
        "reviewed_article_count": len(pages),
        "missing_reviewed_text_slugs": missing,
        "excluded_unreviewed_count": len(site.get("pages", [])) - len(reviewed_pages),
        "figure_fallback_article_count": figure_count,
        "source_contract": "normalized text-root HTML plus explicit site-manifest review.status=passed and review.record",
        "navigation_topics": [topic["id"] for topic in topics] + ["a-z"],
    }
    write_export(gemini_root, gemini_files, {**common_meta, "protocol": "gemini", "landing_file": "index.gmi"})
    write_export(gopher_root, gopher_files, {**common_meta, "protocol": "gopher", "landing_file": "gophermap", "menu_record_format": "two-field local selector records; server appends host and port"})
    return {
        "gemini_root": str(gemini_root.expanduser().resolve()),
        "gopher_root": str(gopher_root.expanduser().resolve()),
        "mount_prefix": mount_prefix,
        "reviewed_articles_exported": len(pages),
        "reviewed_pages_missing_text": missing,
        "unreviewed_pages_excluded": len(site.get("pages", [])) - len(reviewed_pages),
        "topic_menus": [topic["id"] for topic in topics],
        "figure_fallback_articles": figure_count,
        "gemini_files": len(gemini_files),
        "gopher_files": len(gopher_files),
    }


def parse_args(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--text-root", required=True, type=Path,
                        help="normalized text directory (for example docs/text), not the visual site")
    parser.add_argument("--site-manifest", required=True, type=Path,
                        help="site.json used to gate pages on explicit passed review status")
    parser.add_argument("--mount-prefix", default="",
                        help="absolute protocol path where QTAIM is mounted (for example /qtaim); default: protocol root")
    parser.add_argument("--destination-parent", type=Path,
                        help="write gemini/ and gopher/ beneath this parent")
    parser.add_argument("--gemini-root", type=Path,
                        help="explicit Gemini output root; use with --gopher-root")
    parser.add_argument("--gopher-root", type=Path,
                        help="explicit Gopher output root; use with --gemini-root")
    args = parser.parse_args(argv)
    if args.destination_parent and (args.gemini_root or args.gopher_root):
        parser.error("use --destination-parent or explicit --gemini-root/--gopher-root, not both")
    if args.destination_parent:
        args.gemini_root = args.destination_parent / "gemini"
        args.gopher_root = args.destination_parent / "gopher"
    elif not (args.gemini_root and args.gopher_root):
        parser.error("supply --destination-parent or both --gemini-root and --gopher-root")
    if args.gemini_root.expanduser().resolve() == args.gopher_root.expanduser().resolve():
        parser.error("Gemini and Gopher output roots must be different directories")
    text_root = args.text_root.expanduser().resolve()
    for root in (args.gemini_root.expanduser().resolve(), args.gopher_root.expanduser().resolve()):
        if root == text_root or text_root in root.parents or root in text_root.parents:
            parser.error("output roots must be separate from the normalized text input tree")
    return args


def main(argv=None) -> int:
    args = parse_args(argv)
    try:
        result = build_exports(args.text_root, args.site_manifest, args.gemini_root, args.gopher_root, args.mount_prefix)
    except (FileNotFoundError, FileExistsError, json.JSONDecodeError, ValueError) as exc:
        print(f"build_capsule_exports: {exc}", file=sys.stderr)
        return 2
    print(json.dumps(result, ensure_ascii=False, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
