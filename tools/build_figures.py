#!/usr/bin/env python3
"""build_figures.py: compile site/figures/<slug>/<name>.tex with LuaLaTeX into the committed <name>.svg.

The SVGs are committed, so building the site needs no TeX. Each SVG gets hexadecimal colours, ids prefixed with the
figure name, a responsive viewBox and the aria-label recorded in site/figures/figures.json.

Usage: tools/build_figures.py [name-substring ...]   (needs lualatex and pdftocairo)
"""
import concurrent.futures
import hashlib
import html
import json
import os
import re
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FIGURES = os.path.join(ROOT, "site", "figures")
MANIFEST = os.path.join(FIGURES, "figures.json")


def sha_text(text):
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def hex_colours(svg):
    def repl(m):
        return "#" + "".join(f"{round(float(v) * 255 / 100):02x}" for v in m.groups())
    return re.sub(r"rgb\(([\d.]+)%,\s*([\d.]+)%,\s*([\d.]+)%\)", repl, svg)


def finish(svg, fig):
    prefix = f"fig-{fig['name']}-"
    svg = hex_colours(svg[svg.index("<svg"):].strip())
    svg = re.sub(r'\bid="([^"]+)"', lambda m: f'id="{prefix}{m.group(1)}"', svg)
    svg = re.sub(r'href="#([^"]+)"', lambda m: f'href="#{prefix}{m.group(1)}"', svg)
    svg = re.sub(r"url\(#([^)]+)\)", lambda m: f"url(#{prefix}{m.group(1)})", svg)
    end = svg.index(">")
    root = svg[:end]
    root = re.sub(r'\s(?:width|height)="[^"]*"', "", root)
    style = "width:100%;height:auto;display:block;" + fig.get("style", "")
    root += f' role="img" aria-label="{html.escape(fig["label"])}" style="{html.escape(style)}"'
    svg = root + svg[end:]
    ET.fromstring(svg)
    if "!" in svg or "rgb(" in svg:
        sys.exit(f"{fig['name']}: '!' or rgb() left in the SVG")
    return svg + "\n"


def compile_one(fig):
    tex = os.path.join(ROOT, fig["tex"])
    with tempfile.TemporaryDirectory(prefix="qtaim-fig-") as tmp:
        r = subprocess.run(["lualatex", "-interaction=nonstopmode", "-halt-on-error", "-output-directory", tmp, tex],
                           cwd=FIGURES, capture_output=True, text=True, errors="replace")
        log_path = os.path.join(tmp, fig["name"] + ".log")
        log = open(log_path, encoding="utf-8", errors="replace").read() if os.path.exists(log_path) else r.stdout
        if r.returncode or "Missing character" in log:
            bad = [ln for ln in log.splitlines() if ln.startswith(("!", "l.", "Missing character"))]
            return fig, None, "\n".join(bad[:8]), log
        out = os.path.join(tmp, "out.svg")
        subprocess.run(["pdftocairo", "-svg", os.path.join(tmp, fig["name"] + ".pdf"), out], check=True)
        return fig, finish(open(out, encoding="utf-8").read(), fig), None, log


def main():
    manifest = json.load(open(MANIFEST, encoding="utf-8"))
    chosen = [f for f in manifest["figures"] if not sys.argv[1:] or any(a in f["name"] for a in sys.argv[1:])]
    failed = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
        for fig, svg, error, log in pool.map(compile_one, chosen):
            if os.environ.get("FIGURE_LOGS"):
                open(os.path.join(os.environ["FIGURE_LOGS"], fig["name"] + ".log"), "w", encoding="utf-8").write(log)
            if error:
                failed += 1
                print(f"FAILED {fig['name']}:\n{error}")
                continue
            open(os.path.join(ROOT, fig["svg"]), "w", encoding="utf-8").write(svg)
            fig["tex_sha256"] = sha_text(open(os.path.join(ROOT, fig["tex"]), encoding="utf-8").read())
    json.dump(manifest, open(MANIFEST, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    print(f"{len(chosen) - failed} figure(s) compiled, {failed} failed")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
