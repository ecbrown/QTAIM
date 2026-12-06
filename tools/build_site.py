"""build_site.py: assemble the public site, served by GitHub Pages from master/docs at https://ecbrown.github.io/QTAIM/.

The site is organized as a multi-section landing portal (/) linking to dedicated section pages (/introduction/, /iqa/,
/ladder/, /research/, /commentary/, /essays/, /questions/, /background/, /library/) while preserving flat /<slug>/ URLs for every
article and interactive study.

Two page origins are supported:
- "rfwb" (default): interactive studies built in rfwb, carrying neutral scene JSON files verified by scene.py agree();
- "qtaim": foundational math/prose articles authored in site/articles/<slug>.html using native MathML.

Static diagrams redrawn with TikZ live in site/figures/ (see tools/build_figures.py). The build only copies their
committed SVGs into the pages, so it needs no TeX.

Static article assets under site/assets/ are copied into docs/assets/ and preview/assets/. Fonts and third-party
scripts are served from there (see the PROVENANCE.txt files); the build fails if a page loads anything from another
host. The one exception is data fetched from data_host.base; hyperlinks are not loads.

Every page (both "rfwb" and "qtaim") goes live in docs/ only after an independent review has passed ("review.status" ==
"passed" with a corresponding record in reviews/<slug>.md). --preview builds every available page into preview/ for
local inspection without touching docs/.

Usage: tools/build_site.py [--rfwb ~/src/rfwb] [--preview]
"""
import argparse
import hashlib
import html
import html.parser
import json
import os
import re
import shutil
import subprocess
import sys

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

NAV_CSS = """
.site-nav { max-width: 1120px; margin: 0 auto 22px auto; padding: 10px 14px; background: var(--surface);
  border: 1px solid var(--rule); border-radius: 10px; display: flex; flex-wrap: wrap; align-items: center;
  justify-content: space-between; gap: 8px 16px; font-family: var(--display); font-size: 13.5px; }
.site-nav .nav-brand { font-weight: 600; color: var(--fg); text-decoration: none; letter-spacing: -0.01em; }
.site-nav .nav-brand:hover { text-decoration: underline; }
.site-nav .nav-links { display: flex; flex-wrap: wrap; gap: 4px 6px; align-items: center; }
.site-nav .nav-links a { color: var(--muted); text-decoration: none; padding: 4px 9px; border-radius: 999px; font-weight: 500; }
.site-nav .nav-links a:hover { color: var(--fg); background: var(--inset); }
.site-nav .nav-links a[aria-current="page"] { color: var(--fg); background: var(--chip); font-weight: 600; }
.site-crumb { max-width: 1120px; margin: -12px auto 18px auto; padding: 0 4px; font: 500 12.5px var(--mono); color: var(--muted); }
.site-crumb a { color: var(--cm); text-decoration: none; }
.site-crumb a:hover { text-decoration: underline; }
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
<style>{nav_css}</style>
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


def render_nav(site, active_section=None, prefix="", crumb=None):
    links = []
    for sec in site["sections"]:
        cur = ' aria-current="page"' if sec["id"] == active_section else ""
        links.append(f'<a href="{prefix}{sec["slug"]}/"{cur}>{html.escape(sec["nav"])}</a>')
    home_cur = ' aria-current="page"' if active_section == "home" else ""
    nav = (f'<nav class="site-nav" aria-label="Site sections">'
           f'<a class="nav-brand" href="{prefix or "./"}"{home_cur}>QTAIM · ℒ<sub>chem</sub></a>'
           f'<div class="nav-links">{"".join(links)}</div></nav>')
    if crumb:
        sec_slug, sec_title = crumb
        nav += f'\n<div class="site-crumb"><a href="{prefix}{sec_slug}/">← {html.escape(sec_title)}</a></div>'
    return nav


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
    src_path = os.path.join(ROOT if origin == "qtaim" else rfwb, p["source"])
    if not os.path.exists(src_path):
        if preview and p["review"]["status"] != "passed":
            return None
        return {"slug": p["slug"], "title": p["title"], "source": p["source"], "files": {},
                "review": p["review"], "problems": [f"missing source {p['source']}"]}

    src = open(src_path, encoding="utf-8").read()
    problems = []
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
    src = re.sub(r'<a href="\.\./([a-z0-9-]+)/"[^>]*>(.*?)</a>', check_rel_page, src, flags=re.S)

    for js in site["shared_js"]:
        js_path = os.path.join(out_dir, "assets", js)
        js_ver = f"?v={sha(js_path)[:8]}" if os.path.exists(js_path) else ""
        src = src.replace(f'src="{js}"', f'src="../assets/{js}{js_ver}"')

    host = site.get("data_host") or {}
    p_files = p.get("files") or {}
    sizes = {k: os.path.getsize(os.path.join(rfwb, v))
             for k, v in p_files.items() if os.path.exists(os.path.join(rfwb, v))}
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
        scene_src_path = os.path.join(rfwb, rel_name)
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
        head = FONT_LINK + head + f"\n<style>{article_css}</style>"
    elif n_font_links:
        head = FONT_LINK + head

    sec_by_id = {s["id"]: s for s in site["sections"]}
    sec = sec_by_id.get(p.get("section", "climb"))
    crumb = (sec["slug"], sec["title"]) if sec else None
    site_nav = render_nav(site, active_section=p.get("section"), prefix="../", crumb=crumb)
    doc = SKELETON.format(head=head, nav_css=NAV_CSS, site_nav=site_nav, body=body)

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
            path = os.path.join(rfwb, rel)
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
    for m in re.finditer(r'src="\.\./assets/([^"?]+)', doc):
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
        tokens = re.split(r"([\s\-\u2013\u2014/()]+)", parts[i])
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


def render_card_li(p, live, preview, prefix="../"):
    is_live = p["slug"] in live
    badge = "preview" if (preview and is_live and p["review"]["status"] != "passed") else ("live" if is_live else "in review")
    title = f'<a href="{prefix}{p["slug"]}/">{html.escape(p["title"])}</a>' if is_live else html.escape(p["title"])
    cls = "live" if is_live else "pending"
    return (f'<li class="card {cls}"><div class="card-top"><h3>{title}</h3>'
            f'<span class="badge">{badge}</span></div><p>{html.escape(p["card"])}</p></li>')


def build_sections(site, out_dir, live, preview):
    tpl = open(os.path.join(ROOT, "site", "section.template.html"), encoding="utf-8").read()
    lib_frag = open(os.path.join(ROOT, "site", "library.fragment.html"), encoding="utf-8").read()

    for sec in site["sections"]:
        sid = sec["id"]
        sec_pages = [p for p in site["pages"] if p.get("section") == sid]
        sec_coming = [c for c in site.get("coming", []) if c.get("section") == sid]
        parts = []

        if sid == "new":
            parts.append(
                '<div class="callout"><b>Straight from Bader (1990) to Surface A (∇J<sup>0</sup> · n = 0).</b>'
                '<span>In non-relativistic quantum mechanics, Bader defined an atom Ω inside a molecule by zero flux of the gradient of the '
                'electron probability density, ∇ρ(<b>r</b>) · <b>n</b>(<b>r</b>) = 0 on ∂Ω. In four-component relativistic Dirac–Maxwell theory, '
                'the conserved four-current J<sup>μ</sup> = (c J<sup>0</sup>, <b>J</b>) projected onto the molecular rest-frame four-velocity '
                'u<sub>mol</sub><sup>μ</sup> = (c, <b>0</b>) gives the positive-definite probability density J<sup>0</sup>(<b>r</b>) = ψ<sup>†</sup>(<b>r</b>)ψ(<b>r</b>) ≥ 0, '
                'carrying Bader\'s surface condition directly to <b>Surface A</b>: ∇J<sup>0</sup>(<b>r</b>) · <b>n</b>(<b>r</b>) = 0.</span></div>'
            )
            parts.append(
                '<section class="group"><h2>Three direct bridges from Bader\'s atom to Surface A</h2>'
                '<ol class="ladder">'
                '<li><b>Same conserved field draws ∂Ω and counts N(Ω)</b><span>Noether charge conservation ∂<sub>μ</sub>J<sup>μ</sup> = 0 makes '
                'J<sup>0</sup> = ψ<sup>†</sup>ψ ≥ 0 the conserved probability density at every nuclear charge Z ≤ 137: the very field whose gradient '
                'defines ∂Ω also integrates over Ω to give the strictly non-negative electron population N(Ω) = ∫<sub>Ω</sub> J<sup>0</sup> dτ with ∑<sub>Ω</sub> N(Ω) = N.</span></li>'
                '<li><b>Maxwell\'s Gauss law closes atomic potential energy across ∂Ω</b><span>Because Maxwell\'s electric field satisfies '
                '∇ · <b>E</b> = 4π(ρ<sub>nuc</sub> − J<sup>0</sup>) in atomic units (coupling to J<sup>0</sup> rather than to ψ̄ψ or ρ<sub>L</sub>), '
                'punctured-basin Green\'s theorem joins the 3D electrostatic and cumulant fields cleanly across Surface A to yield exact atomic energies '
                'E(Ω) = G(Ω) + V(Ω) at every geometry.</span></li>'
                '<li><b>Zero diffusive flux while magnetic currents circulate</b><span>Under the Hestenes–Gordon decomposition of J<sup>μ</sup>, '
                '∇J<sup>0</sup> · <b>n</b> = 0 sets the normal osmotic density-gradient flux across ∂Ω to zero while allowing divergence-free '
                'relativistic magnetization currents ∇ × <b>M</b> to circulate unimpeded across the interatomic surface in an external magnetic field <b>B</b>.</span></li>'
                '</ol></section>'
            )
            items = "".join(render_card_li(p, live, preview, prefix="../") for p in sec_pages)
            parts.append(f'<section class="group"><h2>Featured relativistic Dirac–Maxwell studies</h2><ul class="cards">{items}</ul></section>')
            parts.append(
                '<section class="group"><h2>Why action variations leave a selector choice — and how C1–C7 settle it</h2>'
                '<ol class="ladder">'
                '<li><b><a href="../research-second-variation/">Moving-surface second variations are indefinite</a></b><span>Even in non-relativistic '
                'ℒ<sub>BO</sub>, varying the regional action simultaneously with respect to both Ψ and a moving surface ∂Ω leaves δ<sup>2</sup>S indefinite '
                'under localized boundary ripples, establishing that zero flux is an open-system boundary selector rather than an unconstrained action minimum.</span></li>'
                '<li><b><a href="../research-ga-multivector-stress/">Full multivector 𝒢<sub>chem</sub> resolves traction and spin–orbit torque</a></b><span>Working '
                'in 𝒢<sub>chem</sub> = 𝒢<sub>0</sub> ⊞ 𝒢<sub>AIM</sub> preserves asymmetric canonical traction T<sub>HDL</sub>(n) and spin bivector flux S<sub>HDL</sub>(n) '
                'that symmetrized 3×3 dyadics erase on curved patches, while scalar-part isomorphism ⟨ℒ<sub>HDL</sub>⟩<sub>0</sub> = Re ℒ<sub>D</sub> and spacelike normal '
                'invertibility n<sup>2</sup> = −1 show why multivector grading alone cannot force ∂Ω without a physical selector.</span></li>'
                '<li><b><a href="../research-oneelec-surfaces/">Sixteen Dirac bilinears and heavy-core sign reversals</a></b><span>Adding exact total divergences '
                'shifts boundary terms by Stokes cohomology while leaving bulk Dirac equations unchanged, and testing six candidate surfaces across 27 four-component '
                'heavy diatomics up to Z = 92 eliminates the Lorentz scalar ψ̄ψ (Surface S) when relativistic 2p<sub>1/2</sub> lower-spinor contraction flips '
                'ψ̄ψ &lt; 0 inside heavy cores.</span></li>'
                '<li><b><a href="../research-dirac-transport/">Curved magnetic surface transport and Frobenius twist</a></b><span>Under a tilted 3D magnetic field, '
                'convective Gordon flow P develops nonzero helicity P · (∇ × P) ≠ 0 (violating Frobenius integrability for global orthogonal surfaces and turning '
                'axial bond critical points into spiral saddle-foci), whereas Surface A remains an exact, smooth, integrable scalar level-set gradient flow '
                'whose O(B<sup>2</sup>) curved-surface response matches direct B-spline susceptibilities across every regime.</span></li>'
                '</ol></section>'
            )

        elif sid == "introduction":
            parts.append(
                '<div class="callout"><b>Bader\'s atoms as quantum open systems.</b>'
                '<span>Bader saw real, transferable atoms inside molecules in the observable electron density ρ(<b>r</b>). Zero flux of its gradient '
                'is the condition that defines such an atom, and Schwinger\'s action principle for quantum open systems then holds for atoms so defined. '
                'From there, we organize every electromagnetic, nuclear, and relativistic addition step by step to build Dirac–Maxwell QTAIM in ℒ<sub>chem</sub>.</span></div>'
            )
            items = "".join(render_card_li(p, live, preview, prefix="../") for p in sec_pages)
            parts.append(f'<section class="group"><h2>Foundational chapters</h2><ul class="cards">{items}</ul></section>')
            parts.append(
                '<section class="group"><h2>Reading order across the spine</h2>'
                '<ol class="ladder">'
                '<li><b><a href="../bg-rdm-cumulant/">Before you start: densities and units</a></b><span>Atomic units, the electron density, the reduced density matrices ρ and ρ<sub>2</sub>, and the exchange-correlation cumulant used on every later page.</span></li>'
                '<li><b><a href="../bg-critical-points/">Critical points and the molecular graph</a></b><span>Where ∇ρ vanishes, how the (3, σ) points are classified, the Poincaré–Hopf sum, and Bader\'s molecular graph.</span></li>'
                '<li><b><a href="../bo-spine/">Bader\'s atoms and Schwinger\'s action principle</a></b><span>Quantum open systems in real space, integration by parts step by step while varying Ψ and Ψ*, zero-flux surfaces ∇ρ · n<sub>A</sub> = 0, G = K and the equilibrium virial.</span></li>'
                '<li><b><a href="../qa-zero-flux/">Why zero flux defines an atom</a></b><span>The boundary condition seen on its own: what it removes from the variation of a subsystem, and why other surfaces keep it.</span></li>'
                '<li><b><a href="../qa-virial/">Energies of atoms: the virial theorem</a></b><span>When E(Ω<sub>A</sub>) = −T(Ω<sub>A</sub>) holds, and what replaces it away from equilibrium.</span></li>'
                '<li><b><a href="../iqa-model/">Interacting Quantum Atoms (IQA)</a></b><span>Potential energy located inside each zero-flux atom at any geometry, joined across the surfaces by Green\'s theorem on a punctured basin.</span></li>'
                '<li><b><a href="../lchem/">From ℒ<sub>BO</sub> to ℒ<sub>chem</sub>, term by term</a></b><span>Densities ℒ and volume integrals L = ∫ ℒ dV kept in order as fields, quantum nuclei and Dirac–Maxwell terms are added.</span></li>'
                '<li><b><a href="../ladder/">The Ladder</a></b><span>H<sub>2</sub><sup>+</sup> and HeH<sup>+</sup> in variational Exponential-Type Orbitals first, then the model terms of ℒ<sub>chem</sub> one rung at a time.</span></li>'
                '<li><b><a href="../conventions/">The contract the code follows</a></b><span>The conventions, the principles and the C17 and Wolfram Language definitions that every page is meant to agree with.</span></li>'
                '</ol></section>'
            )
            companion = [q for q in site["pages"] if q["slug"] in (
                "qa-zero-flux", "bg-critical-points", "qa-virial"
            )]
            if companion:
                c_items = "".join(render_card_li(q, live, preview, prefix="../") for q in companion)
                parts.append(f'<section class="group"><h2>Companion derivations</h2><ul class="cards">{c_items}</ul></section>')

        elif sid == "iqa":
            parts.append(
                '<div class="callout"><b>Interacting Quantum Atoms (IQA) — local 3D field energy away from equilibrium and across ℒ<sub>chem</sub>.</b>'
                '<span>Away from dE/dR = 0, partitioning the punctured 3D Maxwell and cumulant electric fields locally inside each '
                'zero-flux basin Ω<sub>A</sub> before integrating across ∂Ω<sub>A</sub> assigns exact atomic potential and total energies '
                'at every geometry without an arbitrary pairwise 1/2 split, carrying forward unchanged through every term of ℒ<sub>chem</sub>.</span></div>'
            )
            items = "".join(render_card_li(p, live, preview, prefix="../") for p in sec_pages)
            parts.append(f'<section class="group"><h2>Flagship IQA derivation</h2><ul class="cards">{items}</ul></section>')
            companion = [q for q in site["pages"] if q["slug"] in (
                "qa-where-is-potential", "bg-punctured-greens", "bg-rdm-cumulant", "qa-rhf-dissociation"
            )]
            if companion:
                c_items = "".join(render_card_li(q, live, preview, prefix="../") for q in companion)
                parts.append(f'<section class="group"><h2>Companion derivations</h2><ul class="cards">{c_items}</ul></section>')

        elif sid == "climb":
            def rung_link(slug, label):
                if slug in live:
                    return f'<a href="../{slug}/">{html.escape(label)}</a>'
                return html.escape(label)

            rungs = [
                ("QED", "Fixed-nucleus electronic α³ Bethe-log radiative contact term", "R ≤ 7 bohr", "h2p-lchem-max", "Summit model"),
                ("15", "Quantized electromagnetic cavity (Pauli–Fierz)", "g_c, ω_c", "h2p-cavity", "Cavity QED polaritons"),
                ("14", "Resonant damped E(ω + iΓ_d), SHG β_zzz & Faraday/Verdet", "F(ω), B", "h2p-mixed-opt", "Nonlinear & magneto-optics"),
                ("13", "Dirac electron with quantum nuclei & recoil", "c, M_a", "h2p-dirac-nuclei", "Breit–Pauli + recoil + QED"),
                ("12", "Rotational magnetic g_rot & spin–rotation M_K", "J, B, μ_K", "h2p-rot-mag", "Rotational magnetism"),
                ("11", "Nuclear hyperfine A-tensor & deuteron quadrupole NQCC(D)", "μ_p, μ_d, Q_d", "h2p-moments", "Hyperfine & NQCC"),
                ("10", "Dirac + magnetic field B (RMB vs RKB & ESR Δg)", "B, c", "h2p-dirac-b", "Dirac + B & 2c PCT"),
                ("9", "Four-component Dirac electron (+ 2c picture-change)", "c, Z", "h2p-sta", "Dirac in spacetime algebra"),
                ("8", "Finite nuclear charge distribution (¹H vs ²D)", "r_p, r_d", "h2p-dirac-nuclei", "Finite nuclear size"),
                ("7", "Quantum nuclei without Born–Oppenheimer (3-body & Γ)", "M_p, M_d", "h2p-nonbo", "Three-body non-BO"),
                ("6", "Clamped finite nuclear masses & adiabatic DBOC", "μ_12", "h2p-nonbo", "Reduced mass & DBOC"),
                ("5", "Dynamic electric field E(ω) & laser control", "ω, E(t)", "h2p-omega", "Frequency ω & π-pulse"),
                ("4", "Static magnetic field B & Aharonov–Bohm flux", "B, Φ_AB", "h2p-ab", "Magnetic B & AB flux"),
                ("3", "Static transverse electric field across the bond", "F_x", "h2p-e-perp", "Transverse E⊥ & π shells"),
                ("2", "Static axial electric field along the bond", "F_z", "h2p-field", "Axial Stark field"),
                ("1", "Clamped-nucleus Born–Oppenheimer reference (ℒ_BO)", "R", "h2p-bo", "BO ETO foundation"),
            ]
            lamp = '<span class="lamp-on"><span class="siren-dot"></span>ACTIVE</span>'
            rows_html = "".join(
                f'<tr><td class="rung-num">{r[0]}</td><td>{html.escape(r[1])}</td>'
                f'<td class="rung-dial">{html.escape(r[2])}</td><td>{lamp}</td><td>{lamp}</td>'
                f'<td>{rung_link(r[3], r[4])}</td></tr>'
                for r in rungs
            )
            summit_title = rung_link("h2p-lchem-max", "H₂⁺ and HD⁺: ℒ_chem models and the fixed-nucleus α³ radiative contact term →")
            parts.append(
                f'<section class="summit-hero" aria-labelledby="summit-h">'
                f'<div class="summit-top">'
                f'<span class="eyebrow">Summit model · fixed-nucleus electronic α³ Bethe-log contact term</span>'
                f'<span class="siren-pill"><span class="siren-dot"></span>15 model flags · recoil and higher radiative orders omitted</span>'
                f'</div>'
                f'<h2 id="summit-h">{summit_title}</h2>'
                f'<div class="callout" style="border-left-color:#b8342a"><b>Under correction (4 December 2026).</b>'
                f'<span>An audit found that the atomic quantities returned by the summit routine <code>qtaim_h2p_lchem_max</code> are not reliable: '
                f'its moving interatomic surface is not the zero-flux surface away from the bond critical point, the two atomic sums are imposed to close, '
                f'and some mass terms use empirical coefficients. Treat the lamps below as a list of model flags, not as validated results. A repair is in progress.</span></div>'
                f'<p>The code exposes electromagnetic, finite-mass, three-body, nuclear-moment, relativistic, magneto-optical, and cavity model terms for '
                f'homonuclear H₂⁺ and heteronuclear HD⁺. Its QED output currently includes only the fixed-nucleus electronic leading α³ Bethe-log radiative contact term, '
                f'using a published Bethe-log table interpolated over 0–7 bohr. Finite-mass α³ recoil terms and higher radiative orders are omitted; '
                f'the model flags do not imply independent validation of every term.</p>'
                f'<div class="rung-wrap"><table class="rung-board">'
                f'<thead><tr><th>Rung</th><th>ℒ<sub>chem</sub> / QED regime</th><th>Dial</th><th>H₂⁺</th><th>HD⁺</th><th>Study</th></tr></thead>'
                f'<tbody>{rows_html}</tbody></table></div>'
                f'</section>'
            )
            parts.append(
                '<section class="group" aria-labelledby="ladder-h">'
                '<h2 id="ladder-h">Four benchmark tiers</h2>'
                '<ol class="ladder">'
                '<li><b>H₂⁺ and HD⁺ summit models</b><span>Fifteen model flags, with the current radiative output limited to the fixed-nucleus electronic leading α³ Bethe-log contact term.</span></li>'
                '<li><b>A tetrahedron exploding</b><span>Real H₄³⁺: every kind of critical point in three dimensions, plus spacetime saddles.</span></li>'
                '<li><b>Two electrons, then H₃⁺</b><span>Full-CI ETO correlation and exchange in H₂, HD, and HeH⁺, then polyatomic H₃⁺ in Explicitly Correlated Gaussians.</span></li>'
                '<li><b>Heavy &amp; open-shell atoms</b><span>4c Dirac dimers up to Z = 92, chiral (P)/(M)-H₂O₂•+, open-shell B₂⁻, and periodic crystals.</span></li>'
                '</ol></section><div id="in-review"></div>'
            )
            for g in (grp for grp in site["groups"] if grp.get("section", "climb") == "climb"):
                g_items = "".join(render_card_li(p, live, preview, prefix="../")
                                  for p in sec_pages if p.get("group") == g["id"])
                if g_items:
                    parts.append(f'<section class="group"><h2>{html.escape(g["title"])}</h2><ul class="cards">{g_items}</ul></section>')

        elif sid == "research":
            parts.append(
                '<div class="callout"><b>Original theorems, cusp-exact methods, and foundational literature dialogues.</b>'
                '<span>Moving beyond Born–Oppenheimer and Gaussian basis approximations requires rigorous critical-point '
                'theorems, analytical zero-flux surface transport, cusp-resolving field solvers, and open-minded examination '
                'of foundational questions in quantum chemical topology. Each paper below derives its identities step by step '
                'and reports verified numerical benchmarks across ℒ<sub>BO</sub> and ℒ<sub>chem</sub>.</span></div>'
            )
            new_studies = [q for q in site["pages"] if q.get("section") == "new"]
            if new_studies:
                n_items = "".join(render_card_li(q, live, preview, prefix="../") for q in new_studies)
                parts.append(f'<section class="group"><h2>New: Relativistic Dirac–Maxwell surfaces, multivector stress &amp; magnetic transport</h2><ul class="cards">{n_items}</ul></section>')
            r_groups = [grp for grp in site.get("groups", []) if grp.get("section") == "research"]
            if r_groups:
                for g in r_groups:
                    g_items = "".join(render_card_li(p, live, preview, prefix="../")
                                      for p in sec_pages if p.get("group") == g["id"])
                    if g_items:
                        parts.append(f'<section class="group"><h2>{html.escape(g["title"])}</h2><ul class="cards">{g_items}</ul></section>')
            else:
                items = "".join(render_card_li(p, live, preview, prefix="../") for p in sec_pages)
                parts.append(f'<section class="group"><h2>Research papers &amp; methods</h2><ul class="cards">{items}</ul></section>')

        elif sid == "library":
            parts.append(lib_frag)
            if sec_pages:
                items = "".join(render_card_li(p, live, preview, prefix="../") for p in sec_pages)
                parts.append(f'<section class="group"><h2>Authoritative standards &amp; guides</h2><ul class="cards">{items}</ul></section>')

        else:
            if sec_pages:
                items = "".join(render_card_li(p, live, preview, prefix="../") for p in sec_pages)
                parts.append(f'<section class="group"><h2>Articles</h2><ul class="cards">{items}</ul></section>')

        if sec_coming:
            c_html = "".join(
                f'<li class="card pending"><div class="card-top"><h3>{html.escape(c["title"])}</h3>'
                f'<span class="badge">coming</span></div><p>{html.escape(c["card"])}</p></li>'
                for c in sec_coming
            )
            parts.append(f'<section class="group"><h2>Coming next</h2><ul class="cards">{c_html}</ul></section>')

        doc = (tpl.replace("{{NAV_CSS}}", NAV_CSS)
                  .replace("{{SITE_NAV}}", render_nav(site, active_section=sid, prefix="../"))
                  .replace("{{SECTION_EYEBROW}}", html.escape(sec["eyebrow"]))
                  .replace("{{SECTION_TITLE}}", html.escape(sec["title"]))
                  .replace("{{SECTION_DESC}}", html.escape(sec["card"]))
                  .replace("{{SECTION_LEDE}}", html.escape(sec["lede"]))
                  .replace("{{SECTION_BODY}}", "\n\n".join(parts)))
        sec_dir = os.path.join(out_dir, sec["slug"])
        os.makedirs(sec_dir, exist_ok=True)
        open(os.path.join(sec_dir, "index.html"), "w", encoding="utf-8").write(typeset(doc))


def landing(site, live, preview):
    tpl = open(os.path.join(ROOT, "site", "index.template.html"), encoding="utf-8").read()
    bo_spine = next((p for p in site["pages"] if p["slug"] == "bo-spine"), None)
    bo_live = bool(bo_spine and bo_spine["slug"] in live)
    bo_href = "bo-spine/" if bo_live else "introduction/"
    bo_badge = ('<span class="badge live">live</span>' if bo_live
                else '<span class="badge">introduction</span>')
    lchem_live = any(p["slug"] == "lchem" and p["slug"] in live for p in site["pages"])
    iqa_live = any(p["slug"] == "iqa-model" and p["slug"] in live for p in site["pages"])
    lchem_href = "lchem/" if lchem_live else "introduction/"
    iqa_href = "iqa-model/" if iqa_live else "iqa/"
    start_here = (
        f'<section class="start-card" aria-labelledby="start-h">'
        f'<div class="start-top"><span class="eyebrow">Start here · Quantum open systems &amp; Schwinger\'s action principle</span>{bo_badge}</div>'
        f'<h2 id="start-h"><a href="{bo_href}">Bader\'s Atoms and Schwinger\'s Action Principle</a></h2>'
        f'<p>Bader recognized real, transferable atoms inside molecules as quantum open systems. Zero flux of the density gradient is the '
        f'condition that defines such an atom, and Schwinger\'s principle of stationary action then holds for atoms so defined. Their properties '
        f'are derived step by step with calculus and diagrams, carried across every bond length via local 3D IQA, and extended term by term toward Dirac–Maxwell QTAIM in ℒ<sub>chem</sub>.</p>'
        f'<ol class="start-steps">'
        f'<li><a href="{bo_href}"><b>Bader\'s atoms and Schwinger\'s action principle</b></a>: quantum open systems, step-by-step integration by parts, ∇ρ · n<sub>A</sub> = 0, G = K, and equilibrium virial</li>'
        f'<li><a href="{lchem_href}"><b>From ℒ<sub>BO</sub> to ℒ<sub>chem</sub> (Dirac–Maxwell QTAIM)</b></a>: organizing every relativistic quantum-mechanical, nuclear, and electromagnetic term added step by step</li>'
        f'<li><a href="{iqa_href}"><b>Interacting Quantum Atoms (IQA)</b></a>: local 3D punctured-Maxwell potential energy inside Ω<sub>A</sub> across every geometry, joined across ∂Ω<sub>A</sub> by Green\'s theorem</li>'
        f'<li><a href="ladder/"><b>The Ladder</b></a>: H₂⁺, HeH⁺, H₂/HD, and H₃⁺ on the Born–Oppenheimer spine, exploring the model terms in ℒ<sub>chem</sub> and the fixed-nucleus electronic leading α³ Bethe-log contact term</li>'
        f'</ol>'
        f'<div class="cta-row">'
        f'<a class="btn-primary" href="{bo_href}">1. Bader\'s Atoms →</a>'
        f'<a class="btn-secondary" href="{lchem_href}">2. ℒ<sub>BO</sub> → ℒ<sub>chem</sub> →</a>'
        f'<a class="btn-secondary" href="{iqa_href}">3. IQA Model →</a>'
        f'<a class="btn-secondary" href="ladder/">4. The Ladder →</a>'
        f'</div></section>'
    )

    sec_cards = []
    for sec in site["sections"]:
        sid = sec["id"]
        spages = [p for p in site["pages"] if p.get("section") == sid]
        n_live = sum(1 for p in spages if p["slug"] in live)
        n_rev = len(spages) - n_live
        if sid == "library":
            badge_txt = "C17 + WL15 · MIT"
            badge_cls = "badge live" if n_live else "badge"
        elif n_live and n_rev:
            badge_txt = f"{n_live} live · {n_rev} in review"
            badge_cls = "badge live"
        elif n_live:
            badge_txt = f"{n_live} live"
            badge_cls = "badge live"
        else:
            badge_txt = f"{n_rev} in review" if n_rev else "section"
            badge_cls = "badge"

        featured = [p for p in spages if p["slug"] in live][:3]
        if not featured:
            featured = spages[:2]
        links_html = ""
        if featured:
            li = []
            for fp in featured:
                if fp["slug"] in live:
                    li.append(f'<li>→ <a href="{fp["slug"]}/">{title_case(html.escape(fp["title"], quote=False))}</a></li>')
                else:
                    li.append(f'<li class="pending-item">· {title_case(html.escape(fp["title"], quote=False))} (in review)</li>')
            links_html = f'<ul class="sec-links">{"".join(li)}</ul>'
        elif sid == "library":
            links_html = ('<ul class="sec-links">'
                          '<li>→ <a href="library/">ISO C17 + Wolfram Language 15 Triple Stack &amp; WFX-3.0</a></li>'
                          '</ul>')

        sec_cards.append(
            f'<li class="sec-card"><div class="sec-top"><h3><a href="{sec["slug"]}/">{html.escape(sec["title"])}</a></h3>'
            f'<span class="{badge_cls}">{badge_txt}</span></div>'
            f'<p>{html.escape(sec["card"])}</p>{links_html}</li>'
        )

    return (tpl.replace("{{NAV_CSS}}", NAV_CSS)
               .replace("{{SITE_NAV}}", render_nav(site, active_section="home", prefix=""))
               .replace("{{START_HERE}}", start_here)
               .replace("{{SECTIONS_GRID}}", "".join(sec_cards)))


def load_local():
    path = os.path.join(ROOT, "site.local.json")
    if not os.path.exists(path):
        sys.exit("site.local.json is missing: it holds this machine's link ids and data folder (copy site.local.example.json)")
    return json.load(open(path, encoding="utf-8"))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--rfwb", default=os.path.expanduser("~/src/rfwb"))
    ap.add_argument("--preview", action="store_true", help="build every available page into preview/ (local viewing only)")
    args = ap.parse_args()

    conventions, conv_sha = load_conventions()
    site = json.load(open(os.path.join(ROOT, "site.json"), encoding="utf-8"))
    article_css = open(os.path.join(ROOT, "site", "article.css"), encoding="utf-8").read()
    ids = load_local().get("artifacts", {})
    for p in site["pages"]:
        p["artifact"] = ids.get(p["slug"])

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
            if os.path.exists(os.path.join(ROOT if p.get("origin") == "qtaim" else args.rfwb, p["source"]))
        ]
    else:
        chosen = passed

    live = {p["slug"] for p in chosen}
    # read the versions before anything is written: the build deletes and rewrites the tracked docs/ folder, so a
    # description taken afterwards marks a clean tree "-dirty"
    versions = {"rfwb": git_describe(args.rfwb), "qtaim": git_describe(ROOT)}
    out_dir = os.path.join(ROOT, "preview" if args.preview else "docs")
    if os.path.isdir(out_dir):
        shutil.rmtree(out_dir)
    os.makedirs(os.path.join(out_dir, "assets"))
    open(os.path.join(out_dir, ".nojekyll"), "w").close()
    static_assets = os.path.join(ROOT, "site", "assets")
    if os.path.isdir(static_assets):
        shutil.copytree(static_assets, os.path.join(out_dir, "assets"), dirs_exist_ok=True)
    for js in site["shared_js"]:
        shutil.copy2(os.path.join(args.rfwb, "tools", "research", "web", js), os.path.join(out_dir, "assets", js))
    if not args.preview and os.path.isdir(os.path.join(ROOT, "upload")):
        shutil.rmtree(os.path.join(ROOT, "upload"))

    built = []
    for p in chosen:
        res = build_page(p, site, args.rfwb, out_dir, live, args.preview, article_css, conventions)
        if res is not None:
            built.append(res)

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
            '<link rel="canonical" href="../research/"><title>Moved to Research · QTAIM</title></head>'
            '<body><p>Commentary has moved to <a href="../research/">Research</a>.</p></body></html>\n'
        )
    if not any(s["slug"] == "climb" for s in site["sections"]):
        os.makedirs(os.path.join(out_dir, "climb"), exist_ok=True)
        open(os.path.join(out_dir, "climb", "index.html"), "w", encoding="utf-8").write(
            '<!doctype html><html lang="en"><head><meta charset="utf-8">'
            '<meta http-equiv="refresh" content="0; url=../ladder/">'
            '<link rel="canonical" href="../ladder/"><title>Moved to The Ladder · QTAIM</title></head>'
            '<body><p>The Climb is now <a href="../ladder/">The Ladder</a>.</p></body></html>\n'
        )
    if "research-dirac-walls" not in live:
        os.makedirs(os.path.join(out_dir, "research-dirac-walls"), exist_ok=True)
        open(os.path.join(out_dir, "research-dirac-walls", "index.html"), "w", encoding="utf-8").write(
            '<!doctype html><html lang="en"><head><meta charset="utf-8">'
            '<meta http-equiv="refresh" content="0; url=../research-dirac-surfaces/">'
            '<link rel="canonical" href="../research-dirac-surfaces/"><title>Moved · QTAIM</title></head>'
            '<body><p>This page has moved to <a href="../research-dirac-surfaces/">research-dirac-surfaces</a>.</p></body></html>\n'
        )
    open(os.path.join(out_dir, "index.html"), "w", encoding="utf-8").write(typeset(landing(site, live, args.preview)))

    notice_path = os.path.join(ROOT, "site", "audit-notices.json")
    if os.path.exists(notice_path):
        notices = json.load(open(notice_path, encoding="utf-8"))
        for slug, items in notices["pages"].items():
            page = os.path.join(out_dir, slug, "index.html")
            if not os.path.exists(page):
                continue
            text = open(page, encoding="utf-8").read()
            box = ('<div class="callout" style="border-left-color:#b8342a"><b>Under audit (' + html.escape(notices["date"]) + ').</b>'
                   '<span>An internal audit reports the problems below on this page. They are not yet corrected or '
                   'independently confirmed. Please do not rely on these statements meanwhile.</span><ul>'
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

    for folder, _, names in os.walk(out_dir):
        for name in names:
            if name.endswith(".html"):
                path = os.path.join(folder, name)
                text = open(path, encoding="utf-8").read()
                fixed = mtext_scripts(lagrangian_names(title_case_page(text)))
                if fixed != text:
                    open(path, "w", encoding="utf-8").write(fixed)

    manifest = {
        "site": site["url"],
        "rfwb": versions["rfwb"],
        "qtaim": versions["qtaim"],
        "conventions_sha256": conv_sha,
        "preview": args.preview,
        "sections": [s["slug"] for s in site["sections"]],
        "assets": {js: sha(os.path.join(out_dir, "assets", js)) for js in site["shared_js"]},
        "pages": built,
    }
    json.dump(manifest, open(os.path.join(out_dir, "manifest.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    bad = [(b["slug"], pr) for b in built for pr in b["problems"]]
    bad_wall_re = re.compile(
        r"(?i:\b(?:zero-flux wall|interatomic wall|held wall|moving[- ]wall|tied wall|wall-tied|displaced wall|wall term|wall integral)s?\b)"
        r"|\bWall [ABSMC]\b"
    )
    for folder, _, names in sorted(os.walk(out_dir)):
        for name in sorted(names):
            if name.endswith(".html"):
                path = os.path.join(folder, name)
                text = open(path, encoding="utf-8").read()
                m_wall = bad_wall_re.search(text)
                if m_wall:
                    ctx = text[max(0, m_wall.start() - 50): m_wall.end() + 50].replace("\n", " ")
                    bad.append((os.path.relpath(path, out_dir), f"forbidden atomic-wall phrase {m_wall.group(0)!r}: …{ctx}…"))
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
