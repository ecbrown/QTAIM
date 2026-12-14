"""Build a dependency-free, text-first mirror from already-rendered site articles.

Call ``build_text_site(out_dir, site, live, preview)`` after ``build_page`` has
written its article directories. The mirror is written below ``out_dir/text``.
All links are relative so the site can be mounted at any URL prefix.
"""

from html import escape
from html.parser import HTMLParser
from pathlib import Path
import posixpath
import re
import shutil
import textwrap
from urllib.parse import unquote, urlsplit


_VOID = {"area", "base", "br", "col", "embed", "hr", "img", "input", "link", "meta", "param", "source", "track", "wbr"}
_DROP = {"script", "style", "noscript", "template", "button", "input", "select", "textarea", "iframe", "object", "embed", "video", "audio"}
_BLOCK = {"address", "article", "blockquote", "caption", "dd", "details", "div", "dl", "dt", "fieldset", "figcaption", "figure", "footer", "form", "h1", "h2", "h3", "h4", "h5", "h6", "header", "li", "main", "nav", "ol", "p", "pre", "section", "summary", "table", "tbody", "td", "tfoot", "th", "thead", "tr", "ul"}
_ALLOWED = _BLOCK | {"a", "abbr", "b", "br", "cite", "code", "del", "em", "i", "ins", "mark", "q", "s", "small", "span", "strong", "sub", "sup", "time", "u"}


class _Node:
    __slots__ = ("tag", "attrs", "children")

    def __init__(self, tag="", attrs=None):
        self.tag = tag.lower()
        self.attrs = dict(attrs or ())
        self.children = []


class _Tree(HTMLParser):
    def __init__(self):
        super().__init__(convert_charrefs=True)
        self.root = _Node("root")
        self.stack = [self.root]
        self.drop_depth = 0
        self.drop_tag = None

    def handle_starttag(self, tag, attrs):
        tag = tag.lower()
        if self.drop_depth:
            if tag == self.drop_tag:
                self.drop_depth += 1
            return
        if tag in _DROP:
            if tag not in _VOID:
                self.drop_depth, self.drop_tag = 1, tag
            return
        node = _Node(tag, attrs)
        self.stack[-1].children.append(node)
        if tag not in _VOID:
            self.stack.append(node)

    def handle_startendtag(self, tag, attrs):
        if self.drop_depth:
            return
        tag = tag.lower()
        if tag in _DROP:
            return
        self.stack[-1].children.append(_Node(tag, attrs))

    def handle_endtag(self, tag):
        tag = tag.lower()
        if self.drop_depth:
            if tag == self.drop_tag:
                self.drop_depth -= 1
                if not self.drop_depth:
                    self.drop_tag = None
            return
        for i in range(len(self.stack) - 1, 0, -1):
            if self.stack[i].tag == tag:
                del self.stack[i:]
                return

    def handle_data(self, data):
        if not self.drop_depth and data:
            self.stack[-1].children.append(data)


def _plain(node):
    if isinstance(node, str):
        return node
    return "".join(_plain(child) for child in node.children)


def _math(node):
    """Linearize common MathML Core nodes without a browser math renderer."""
    if isinstance(node, str):
        return node.strip()
    if not isinstance(node, _Node):
        return ""
    tag = node.tag
    kids = []
    for child in node.children:
        if isinstance(child, str):
            if child.strip():
                kids.append(child.strip())
        elif child.tag not in {"annotation", "annotation-xml", "mprescripts", "none"}:
            kids.append(child)
    if tag in {"mi", "mn", "mo", "mtext", "ms"}:
        value = _plain(node).strip()
        if tag == "ms":
            return '"' + value + '"'
        if tag == "mo":
            return {"⁢": " ", "⁣": " ", "⁡": "", " ": " "}.get(value, value)
        return value
    if tag in {"math", "mrow", "mstyle", "merror", "mpadded", "mphantom", "menclose"}:
        parts = [_math(child) if isinstance(child, _Node) else child for child in kids]
        text = " ".join(part for part in parts if part)
        text = re.sub(r"\s+([,.;:!?%)\]])", r"\1", text)
        text = re.sub(r"([([])\s+", r"\1", text)
        return text.strip()
    if tag == "msub" and len(kids) >= 2:
        return f"{_math(kids[0])}_({_math(kids[1])})"
    if tag == "msup" and len(kids) >= 2:
        return f"{_math(kids[0])}^({_math(kids[1])})"
    if tag == "msubsup" and len(kids) >= 3:
        return f"{_math(kids[0])}_({_math(kids[1])})^({_math(kids[2])})"
    if tag == "mfrac" and len(kids) >= 2:
        return f"({_math(kids[0])})/({_math(kids[1])})"
    if tag == "msqrt":
        return f"sqrt({_math(kids[0])})" if kids else "sqrt()"
    if tag == "mroot" and len(kids) >= 2:
        return f"root({_math(kids[1])}, {_math(kids[0])})"
    if tag == "mfenced":
        opening = node.attrs.get("open", "(")
        closing = node.attrs.get("close", ")")
        sep = node.attrs.get("separators", ",")[:1] or ","
        parts = [_math(child) if isinstance(child, _Node) else child for child in kids]
        return opening + sep.join(part for part in parts if part) + closing
    if tag in {"munder", "mover", "munderover"} and kids:
        base = _math(kids[0])
        under = _math(kids[1]) if len(kids) > 1 and tag != "mover" else ""
        over_index = 1 if tag == "mover" else 2
        over = _math(kids[over_index]) if len(kids) > over_index and tag != "munder" else ""
        if tag == "mover" and over in {"¯", "‾", "ˉ"}:
            return f"overline({base})"
        if tag == "mover" and over in {"→", "⟶", "⟹"}:
            return f"vec({base})"
        if tag == "mover" and over in {"^", "ˆ", "̂"}:
            return f"hat({base})"
        if tag == "mover" and over in {"~", "˜", "̃"}:
            return f"tilde({base})"
        if tag == "mover" and over in {"˙", "̇"}:
            return f"dot({base})"
        if tag == "mover" and over in {"¨", "̈"}:
            return f"ddot({base})"
        if tag == "mover":
            return f"overset({over}, {base})" if over else base
        return base + (f"_({under})" if under else "") + (f"^({over})" if over else "")
    if tag in {"mtable", "mtr", "mlabeledtr", "mtd"}:
        if tag == "mtd":
            return _math_children(kids)
        rows = []
        for row in kids:
            if isinstance(row, _Node) and row.tag in {"mtr", "mlabeledtr"}:
                rows.append(" | ".join(_math(cell) for cell in row.children if isinstance(cell, _Node)))
            else:
                rows.append(_math(row) if isinstance(row, _Node) else row)
        return "\n".join(row for row in rows if row)
    if tag == "mspace":
        return " "
    return _math_children(kids)


def _math_children(kids):
    parts = [_math(child) if isinstance(child, _Node) else child for child in kids]
    return " ".join(part for part in parts if part).strip()


def _wrap_display_math(text, width=72):
    """Wrap equation lines at existing token boundaries for narrow text clients."""
    wrapped = []
    for line in text.splitlines() or [text]:
        parts = textwrap.wrap(line, width=width, break_long_words=False,
                              break_on_hyphens=False, replace_whitespace=True)
        wrapped.extend(parts or [""])
    return "\n".join(wrapped)


def _attrs(node, names):
    return "".join(f' {name}="{escape(str(node.attrs[name]), quote=True)}"'
                   for name in names if node.attrs.get(name) is not None)


def _href_for_text(href, current, pages, section_ids, site_url):
    href = (href or "").strip()
    if href.startswith("javascript:"):
        return None
    if not href or href.startswith(("#", "mailto:", "tel:", "data:")):
        return href or None
    parsed = urlsplit(href)
    path = unquote(parsed.path)
    suffix = ("?" + parsed.query if parsed.query else "") + ("#" + parsed.fragment if parsed.fragment else "")
    if parsed.scheme or parsed.netloc:
        base_host = site_url.netloc.lower()
        same_host = bool(base_host and parsed.netloc.lower() == base_host)
        mount = site_url.path.rstrip("/")
        if not same_host or not (path == mount or path.startswith(mount + "/")):
            return href
        path = path[len(mount):] or "/"
    mount = site_url.path.strip("/")
    rooted = path.startswith("/")
    if rooted:
        clean = path.lstrip("/")
        if mount and (clean == mount or clean.startswith(mount + "/")):
            clean = clean[len(mount):].lstrip("/")
    else:
        clean = posixpath.normpath(posixpath.join(current, path))
        clean = "" if clean == "." else clean.lstrip("/")

    def route_match(value, routes):
        value = value.strip("/")
        for route in sorted(routes, key=len, reverse=True):
            route = route.strip("/")
            if value == route:
                return route, ""
            if value.startswith(route + "/"):
                return route, value[len(route) + 1:]
        return None, None

    def relative(target, directory=False):
        start = posixpath.join("text", current.strip("/"))
        result = posixpath.relpath(target, start=start)
        if directory and not result.endswith("/"):
            result += "/"
        return result + suffix

    target, tail = route_match(clean, pages)
    if target is not None:
        if not tail:
            return relative("text/" + target, directory=True)
        return relative(clean, directory=path.endswith("/"))

    target, tail = route_match(clean, section_ids)
    if target is not None and not tail:
        return relative("text", directory=True) + f"#{section_ids[target]}" + suffix

    if clean.startswith("text/"):
        return relative(clean, directory=path.endswith("/"))
    if clean.startswith("assets/"):
        return relative(clean, directory=path.endswith("/"))
    if not rooted and path.startswith("../") and re.fullmatch(r"\.\./[^/]+/?", path):
        return None
    if clean and clean != ".." and not clean.startswith("../"):
        # Relative files such as a text fallback index remain beside their visual page.
        return relative(clean, directory=path.endswith("/"))
    return href


def _diagram_label(node):
    label = node.attrs.get("aria-label") or node.attrs.get("alt") or node.attrs.get("title")
    if not label:
        for child in node.children:
            if isinstance(child, _Node) and child.tag == "title":
                label = _plain(child).strip()
                if label:
                    break
    return f"[Diagram: {label}]" if label else "[Diagram omitted]"


def _table_rows(node):
    rows = []
    for child in node.children:
        if isinstance(child, _Node) and child.tag == "tr":
            rows.append(("tbody", child))
        elif isinstance(child, _Node) and child.tag in {"thead", "tbody", "tfoot"}:
            rows.extend((child.tag, row) for row in child.children
                        if isinstance(row, _Node) and row.tag in {"tr", "mlabeledtr"})
    return rows


def _render_table(node, current, pages, section_ids, site_url):
    rows = _table_rows(node)
    caption = next((child for child in node.children if isinstance(child, _Node) and child.tag == "caption"), None)
    cells_by_row = [[cell for cell in row.children if isinstance(cell, _Node) and cell.tag in {"th", "td"}]
                    for _, row in rows]
    header_index = next((i for i, (section, row) in enumerate(rows) if section == "thead"), None)
    if header_index is None and cells_by_row and cells_by_row[0] and all(cell.tag == "th" for cell in cells_by_row[0]):
        header_index = 0
    headers = [_plain(cell).strip() for cell in cells_by_row[header_index]] if header_index is not None else []
    n_columns = max((len(cells) for cells in cells_by_row), default=0)
    estimated_width = max((sum(min(len(_plain(cell).strip()), 32) for cell in cells) for cells in cells_by_row), default=0)
    if n_columns <= 4 and estimated_width <= 60:
        return "<table>" + "".join(_render(child, current, pages, section_ids, site_url)
                                    for child in node.children) + "</table>"

    # A one-column record table keeps wide scientific matrices readable in
    # text browsers while retaining the caption and labeling every value.
    parts = ["<table>"]
    if caption is not None:
        parts.append("<caption>" + "".join(_render(c, current, pages, section_ids, site_url)
                                           for c in caption.children) + "</caption>")
    parts.append("<thead><tr><th scope=\"col\">Records</th></tr></thead><tbody>")
    for i, cells in enumerate(cells_by_row):
        section, _ = rows[i]
        if i == header_index or section == "thead" or not cells:
            continue
        first_value = "".join(_render(c, current, pages, section_ids, site_url) for c in cells[0].children)
        first_name = headers[0] if headers else "Row"
        label = f"{escape(first_name)}: {first_value}" if first_value else f"Row {i + 1}"
        values = [f"<p><strong>{label}</strong></p>"]
        for j, cell in enumerate(cells[1:], start=1):
            name = headers[j] if j < len(headers) and headers[j] else f"Column {j + 1}"
            value = "".join(_render(c, current, pages, section_ids, site_url) for c in cell.children)
            values.append(f"<p><strong>{escape(name)}:</strong> {value}</p>")
        parts.append(f"<tr><td>{''.join(values)}</td></tr>")
    parts.append("</tbody></table>")
    return "".join(parts)


def _render(node, current, pages, section_ids, site_url):
    if isinstance(node, str):
        return escape(node)
    tag = node.tag
    if "hidden" in node.attrs or node.attrs.get("aria-hidden", "").lower() == "true":
        return ""
    if tag == "title":
        return ""
    if tag in {"html", "head", "body", "meta", "link"}:
        return "".join(_render(c, current, pages, section_ids, site_url) for c in node.children)
    if tag == "svg":
        return escape(_diagram_label(node))
    if tag == "canvas":
        label = node.attrs.get("aria-label") or node.attrs.get("title")
        return escape(f"[Interactive graphic omitted: {label}]" if label else "[Interactive graphic omitted]")
    if tag == "img":
        label = node.attrs.get("alt") or node.attrs.get("title")
        return escape(f"[Image: {label}]" if label else "[Image omitted]")
    if tag in {"input", "button", "select", "textarea"}:
        return ""
    if tag == "math":
        linear = _math(node).strip()
        if not linear:
            return ""
        if node.attrs.get("display", "").lower() == "block":
            return "<pre>" + escape(_wrap_display_math(linear)) + "</pre>"
        return "<code>" + escape(linear) + "</code>"
    if tag == "table":
        return _render_table(node, current, pages, section_ids, site_url)
    children = "".join(_render(c, current, pages, section_ids, site_url) for c in node.children)
    if tag in {"annotation", "annotation-xml", "defs", "title"}:
        return ""
    if tag not in _ALLOWED:
        return children
    if tag == "a":
        raw_href = (node.attrs.get("href") or "").strip()
        hosted = urlsplit(raw_href)
        if (node.attrs.get("id") == "download-data"
                and hosted.scheme.lower() in {"http", "https"} and hosted.netloc):
            # The large DIRAC bundle is hosted outside the page tree; retain its static URL.
            href = raw_href
        else:
            href = _href_for_text(raw_href, current, pages, section_ids, site_url)
        href_attr = f' href="{escape(href, quote=True)}"' if href else ""
        return f"<a{href_attr}>{children}</a>"
    if tag == "img":
        return ""
    attrs = ""
    if tag in {"h1", "h2", "h3", "h4", "h5", "h6", "section", "div", "article", "nav", "figure", "details", "summary"}:
        attrs = _attrs(node, ("id",))
    elif tag in {"td", "th"}:
        attrs = _attrs(node, ("colspan", "rowspan", "scope"))
    elif tag == "abbr":
        attrs = _attrs(node, ("title",))
    elif tag == "time":
        attrs = _attrs(node, ("datetime",))
    if tag in {"br", "hr"}:
        return f"<{tag}{attrs}>"
    if tag == "form":
        tag = "div"
    return f"<{tag}{attrs}>{children}</{tag}>"


def _main_node(root):
    todo = [root]
    while todo:
        node = todo.pop(0)
        if isinstance(node, _Node) and node.tag == "main":
            return node
        if isinstance(node, _Node):
            todo[0:0] = [c for c in node.children if isinstance(c, _Node)]
    return root


def _has_tag(node, tag):
    if isinstance(node, _Node):
        if node.tag == tag:
            return True
        return any(_has_tag(child, tag) for child in node.children)
    return False


def _nodes(node):
    if not isinstance(node, _Node):
        return
    yield node
    for child in node.children:
        yield from _nodes(child)


def _has_contents_nav(node):
    for candidate in _nodes(node):
        if candidate.tag != "nav":
            continue
        if any(n.tag == "a" and str(n.attrs.get("href", "")).startswith("#") for n in _nodes(candidate)):
            return True
    return False


def _toc(node):
    rows = []
    for heading in _nodes(node):
        if heading.tag not in {"h2", "h3"} or not heading.attrs.get("id"):
            continue
        label = " ".join(_plain(heading).split())
        if not label:
            continue
        prefix = "↳ " if heading.tag == "h3" else ""
        rows.append(f'<li>{prefix}<a href="#{escape(heading.attrs["id"], quote=True)}">{escape(label)}</a></li>')
    if len(rows) < 2:
        return ""
    return '<nav aria-label="Table of contents"><h2>On this page</h2><ol>' + "".join(rows) + "</ol></nav>"


def _reading_paths(site, included_pages):
    sections = site.get("sections", [])
    included_by_slug = {p["slug"]: p for p in included_pages}
    ordered = [s for _, s in sorted(enumerate(sections), key=lambda pair: (pair[1].get("id") != "research", pair[0]))]
    chunks = []
    for section in ordered:
        groups = section.get("reading", [])
        first_group = True
        if section.get("id") == "research":
            priority = {"critical-points": 0, "moving-basins": 1, "dirac-selector": 2, "chemical-lagrangian": 3}
            groups = [g for _, g in sorted(enumerate(groups), key=lambda pair: (priority.get(pair[1].get("id"), 10), pair[0]))]
        for group in groups:
            slugs = [slug for slug in group.get("pages", []) if slug in included_by_slug]
            if not slugs:
                continue
            links = "".join(f'<li><a href="{escape(slug, quote=True)}/">{escape(included_by_slug[slug].get("title", slug))}</a></li>'
                            for slug in slugs)
            summary = f'<p>{escape(group["text"])}</p>' if group.get("text") else ""
            label = escape(section.get("title", ""))
            title = escape(group.get("title", "Reading path"))
            heading = f'{label} · {title}' if label else title
            anchor = ' id="whats-new"' if section.get("id") == "new" and first_group else ""
            chunks.append(f'<section{anchor}><h3>{heading}</h3>{summary}<ul>{links}</ul></section>')
            first_group = False
    return "".join(chunks)


def _parse(path):
    parser = _Tree()
    parser.feed(path.read_text(encoding="utf-8"))
    parser.close()
    return parser.root


def _write(path, content):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content, encoding="utf-8")


def _document(title, body):
    body = re.sub(r"[ \t]+(?=\n)", "", body)
    return ("<!doctype html>\n<html lang=\"en\"><head><meta charset=\"utf-8\">"
            "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
            f"<title>{escape(title)}</title></head><body>{body}</body></html>\n")


def _text_diagram_section(diagrams):
    if not diagrams:
        return ""
    figures = []
    for diagram in diagrams:
        drawing = "\n".join(diagram["lines"])
        figures.append(
            f'<figure><h3>{escape(diagram["title"])}</h3><pre>{escape(drawing)}</pre>'
            f'<figcaption>{escape(diagram["caption"])}</figcaption></figure>'
        )
    return '<section id="text-diagrams"><h2>Text diagrams</h2>' + "".join(figures) + "</section>"


def build_text_site(out_dir, site, live, preview, diagrams=None):
    """Write ``text/index.html`` and one stripped article per included built page.

    ``live`` is the selected slug iterable used by the main site build. On a
    public build this is the reviewed page set; the explicit status check below
    is a second guard against accidental exposure. On a local preview, available
    in-review pages may appear in the preview tree only.

    Returns the number of article mirrors written. Does not mutate ``site``.
    """
    out_dir = Path(out_dir)
    live = set(live)
    text_root = out_dir / "text"
    if text_root.exists():
        shutil.rmtree(text_root)
    sections = site.get("sections", [])
    pages = site.get("pages", [])
    site_url = urlsplit(site.get("url", ""))
    included = []
    for page in pages:
        slug = page.get("slug", "")
        if not slug or slug not in live:
            continue
        if not preview and page.get("review", {}).get("status") != "passed":
            continue
        rendered = out_dir / slug / "index.html"
        if rendered.is_file():
            included.append(page)
    included_slugs = {p["slug"] for p in included}
    included_section_ids = {p.get("section") for p in included}
    section_ids = {s.get("slug"): "section-" + str(s.get("slug")) for s in sections
                   if s.get("slug") and s.get("id") in included_section_ids}

    for page in included:
        slug = page["slug"]
        source = _parse(out_dir / slug / "index.html")
        main = _main_node(source)
        content_nodes = main.children if main.tag == "main" else [main]
        has_h1 = any(_has_tag(node, "h1") for node in content_nodes)
        fallback_title = "" if has_h1 else f'<h1>{escape(page.get("title", slug))}</h1>'
        question_value = page.get("question")
        question = " ".join(str(question_value).split()) if question_value else ""
        source_text = " ".join(_plain(main).split()).casefold()
        question_html = (f'<p><strong>Question:</strong> {escape(question)}</p>'
                         if question and question.casefold() not in source_text else "")
        toc_html = "" if _has_contents_nav(main) else _toc(main)
        diagram_section = _text_diagram_section((diagrams or {}).get(slug, []))
        diagram_link = '<p><a href="#text-diagrams">Jump to the text diagrams</a></p>' if diagram_section else ""
        text_location = posixpath.join("text", slug)
        visual_href = posixpath.relpath(slug, start=text_location) + "/"
        text_directory_href = posixpath.relpath("text", start=text_location) + "/"
        footer = (f'<footer><hr><p><a href="{escape(visual_href, quote=True)}">Visual original</a> · '
                  f'<a href="{escape(text_directory_href, quote=True)}">Text directory</a></p></footer>')
        additions = question_html + diagram_link + toc_html
        if has_h1:
            rendered = []
            inserted = False
            for node in content_nodes:
                rendered.append(_render(node, slug, included_slugs, section_ids, site_url))
                if not inserted and _has_tag(node, "h1"):
                    rendered.append(additions)
                    inserted = True
            article_content = "".join(rendered)
            body = f"<main>{article_content}{diagram_section}{footer}</main>"
        else:
            article_content = "".join(_render(node, slug, included_slugs, section_ids, site_url)
                                       for node in content_nodes)
            body = f"<main>{fallback_title}{additions}{article_content}{diagram_section}{footer}</main>"
        _write(out_dir / "text" / slug / "index.html", _document(page.get("title", slug), body))

    grouped = {}
    for page in included:
        grouped.setdefault(page.get("section", "other"), []).append(page)
    directory = ['<main><h1>AIM text edition</h1>',
                 '<p><strong>Atoms in Molecules · ℒ<sub>chem</sub>.</strong> This site and repository are an open research area '
                 'for new ideas, derivations, and exploratory studies in ℒ<sub>chem</sub>. Users who want a polished computing '
                 'platform built on these ideas should see '
                 '<a href="https://github.com/ecbrown/aim">https://github.com/ecbrown/aim</a> '
                 '(<a href="https://ecbrown.github.io/aim/">ecbrown.github.io/aim</a>).</p>',
                 '<p>Plain HTML articles with equations rendered as linear text. '
                 '<a href="../">Visual site</a>.</p>']
    reading = _reading_paths(site, included)
    if 'id="whats-new"' in reading:
        directory.append('<p><a href="#whats-new">What’s New</a></p>')
    glossary = site.get("glossary")
    if glossary in included_slugs:
        directory.append(f'<p><a href="{escape(glossary, quote=True)}/">Glossary</a></p>')
    start_slugs = [slug for slug in site.get("start", []) if slug in included_slugs]
    if start_slugs:
        page_by_slug = {p["slug"]: p for p in included}
        directory.append('<section id="start-here"><h2>Start here</h2><ol>')
        for slug in start_slugs:
            page = page_by_slug[slug]
            directory.append(f'<li><a href="{escape(slug, quote=True)}/">{escape(page.get("title", slug))}</a></li>')
        directory.append("</ol></section>")
    if reading:
        directory.append('<section id="reading-paths"><h2>Suggested reading paths</h2>' + reading + '</section>')
    directory.append('<section id="all-articles"><h2>All articles by section</h2>')
    for section in sections:
        sid, slug = section.get("id"), section.get("slug")
        entries = grouped.pop(sid, [])
        if not entries:
            continue
        anchor = "section-" + str(slug or sid)
        directory.append(f'<section id="{escape(anchor, quote=True)}"><h2>{escape(section.get("title", slug or sid or "Articles"))}</h2><ul>')
        for page in entries:
            title = escape(page.get("title", page["slug"]))
            card = escape(page.get("card", ""))
            detail = f" — {card}" if card else ""
            directory.append(f'<li><a href="{escape(page["slug"], quote=True)}/">{title}</a>{detail}</li>')
        directory.append("</ul></section>")
    for sid, entries in grouped.items():
        anchor = "section-" + str(sid)
        directory.append(f'<section id="{escape(anchor, quote=True)}"><h2>Other articles</h2><ul>')
        for page in entries:
            directory.append(f'<li><a href="{escape(page["slug"], quote=True)}/">{escape(page.get("title", page["slug"]))}</a></li>')
        directory.append("</ul></section>")
    directory.append("</section></main>")
    _write(out_dir / "text" / "index.html", _document("AIM text edition", "".join(directory)))
    return len(included)


__all__ = ["build_text_site"]
