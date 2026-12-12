#!/usr/bin/env python3
"""build_first_principles.py: build site/articles/first-principles.html from site/first-principles/source.txt.

The page is written in a small markup (below) with TeX math, so that the source stays readable and reviewable. This
script turns it into the article form of the site (Presentation MathML, inline SVG figures, plain tables) and
checks every Lean name and every figure it cites. It also writes site/first-principles/claims.json, the machine
readable ledger of the page.

Markup (one block per paragraph; blocks are separated by blank lines):
  # Title / eyebrow: ... / lede: ...      header
  ## N. Heading {#id}   ### N.M Heading {#id}
  text with $inline tex$, **bold**, *italic*, `code`, [text](url), and the marks {ok} {no} {pt} {na} {rec}
  $$ tex $$  or  $$[Label] tex $$           display equation
  - item / 1. item                          lists (continuation lines are indented by two spaces)
  | a | b |  (first row is the header)      table; a line "Table: caption" before it sets the caption
  !fig name | caption                       inline figure from site/figures/first-principles/<name>.svg
  !lean path::name                          the Lean statement, quoted from the repository file
  !callout [warm|bridge] ... !end           a callout box
  !thm Title {#id} ... !end                 a theorem box;  !proof ... !end  a proof box
  !claim FP-01 | status | Title ... !end    a registered claim; its body ends with a line  evidence: ...
  !dual left label | right label            two columns follow:  "L:" and "R:" lines (dyadic against GA)
  !toc                                      the table of contents
Status of a claim: leancheck, exact, arg, open, rec.   Evidence: Lean:Name@path, WL:path, Num:text, Ref:text (separated by ;).
"""
import html
import json
import os
import re
import sys
import xml.etree.ElementTree as ET

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "site", "first-principles", "source.txt")
OUT = os.path.join(ROOT, "site", "articles", "first-principles.html")
CLAIMS = os.path.join(ROOT, "site", "first-principles", "claims.json")
FIGS = os.path.join(ROOT, "site", "figures", "first-principles")

# ------------------------------------------------------------------ TeX to Presentation MathML

GREEK = {"alpha": "α", "beta": "β", "gamma": "γ", "delta": "δ", "epsilon": "ε", "varepsilon": "ε", "zeta": "ζ", "eta": "η",
         "theta": "θ", "vartheta": "ϑ", "iota": "ι", "kappa": "κ", "lambda": "λ", "mu": "μ", "nu": "ν", "xi": "ξ", "pi": "π",
         "rho": "ρ", "varrho": "ϱ", "sigma": "σ", "tau": "τ", "upsilon": "υ", "phi": "φ", "varphi": "φ", "chi": "χ",
         "psi": "ψ", "omega": "ω", "Gamma": "Γ", "Delta": "Δ", "Theta": "Θ", "Lambda": "Λ", "Xi": "Ξ", "Pi": "Π",
         "Sigma": "Σ", "Phi": "Φ", "Psi": "Ψ", "Omega": "Ω"}
SYMS = {"nabla": "∇", "partial": "∂", "cdot": "·", "times": "×", "ge": "≥", "geq": "≥", "le": "≤", "leq": "≤", "ne": "≠",
        "neq": "≠", "to": "→", "rightarrow": "→", "Rightarrow": "⇒", "iff": "⇔", "Leftrightarrow": "⇔", "in": "∈",
        "infty": "∞", "pm": "±", "mp": "∓", "dagger": "†", "sim": "∼", "approx": "≈", "equiv": "≡", "cdots": "⋯",
        "ldots": "…", "forall": "∀", "exists": "∃", "wedge": "∧", "vee": "∨", "langle": "⟨", "rangle": "⟩", "ell": "ℓ",
        "hbar": "ħ", "star": "⋆", "circ": "∘", "perp": "⊥", "parallel": "∥", "subset": "⊂", "subseteq": "⊆", "cup": "∪",
        "cap": "∩", "emptyset": "∅", "propto": "∝", "mapsto": "↦", "prime": "′", "ast": "*", "bullet": "•", "oplus": "⊕",
        "otimes": "⊗", "neg": "¬", "land": "∧", "lor": "∨", "setminus": "∖", "dots": "…", "colon": ":", "lvert": "|", "rvert": "|", "Box": "□", "square": "□"}
BIGOPS = {"int": "∫", "oint": "∮", "sum": "∑", "prod": "∏", "iint": "∬", "iiint": "∭"}
FUNCS = {"sin", "cos", "tan", "exp", "log", "ln", "det", "tr", "sgn", "max", "min", "lim", "arg", "deg", "dim", "ker",
         "sup", "inf", "Re", "Im", "Tr"}
CAL = dict(zip("ABCDEFGHIJKLMNOPQRSTUVWXYZ", "𝒜ℬ𝒞𝒟ℰℱ𝒢ℋℐ𝒥𝒦ℒℳ𝒩𝒪𝒫𝒬ℛ𝒮𝒯𝒰𝒱𝒲𝒳𝒴𝒵"))
BB = {"R": "ℝ", "C": "ℂ", "Z": "ℤ", "N": "ℕ", "Q": "ℚ", "T": "𝕋"}


def bold_italic(ch):
    if "a" <= ch <= "z":
        return chr(0x1D482 + ord(ch) - ord("a"))
    if "A" <= ch <= "Z":
        return chr(0x1D468 + ord(ch) - ord("A"))
    return ch


GREEK_BOLD = {"α": "𝜶", "β": "𝜷", "ρ": "𝝆", "σ": "𝝈", "∇": "∇", "ψ": "𝝍", "φ": "𝝋", "ε": "𝜺", "ω": "𝝎", "μ": "𝝁"}


class TeX:
    def __init__(self, s):
        self.t = re.findall(r"\\[A-Za-z]+|\\.|[0-9]+(?:\.[0-9]+)?|[A-Za-z]|\s+|.", s, flags=re.S)
        self.i = 0

    def peek(self):
        while self.i < len(self.t) and self.t[self.i].isspace():
            self.i += 1
        return self.t[self.i] if self.i < len(self.t) else None

    def next(self):
        p = self.peek()
        if p is not None:
            self.i += 1
        return p

    def group(self):
        """Parse a braced group or one token; return an mrow string."""
        p = self.peek()
        if p == "{":
            self.next()
            out = self.seq("}")
            self.next()
            return f"<mrow>{out}</mrow>"
        if p is not None and re.fullmatch(r"[0-9]{2,}", p):
            self.t[self.i:self.i + 1] = [p[0], p[1:]]   # a bare argument is one digit: \frac12 is 1 over 2
        return self.atom()

    def seq(self, stop):
        out = []
        while True:
            p = self.peek()
            if p is None or p == stop or (stop == "\\right" and p == "\\right"):
                break
            out.append(self.script(self.atom()))
        return "".join(out)

    def raw_group_text(self):
        """Text of a braced group (for \\text and \\operatorname)."""
        p = self.next()
        if p != "{":
            return p or ""
        depth, parts = 1, []
        while self.i < len(self.t):
            tok = self.t[self.i]
            self.i += 1
            if tok == "{":
                depth += 1
            elif tok == "}":
                depth -= 1
                if depth == 0:
                    break
            parts.append(tok)
        return "".join(parts)

    def script(self, base):
        sub = sup = None
        while self.peek() in ("_", "^"):
            op = self.next()
            arg = self.group()
            if op == "_":
                sub = arg
            else:
                sup = arg
        if sub is not None and sup is not None:
            return f"<msubsup>{base}{sub}{sup}</msubsup>"
        if sub is not None:
            return f"<msub>{base}{sub}</msub>"
        if sup is not None:
            return f"<msup>{base}{sup}</msup>"
        return base

    @staticmethod
    def esc(s):
        return html.escape(s, quote=False)

    def atom(self):
        p = self.next()
        if p is None:
            return ""
        if p == "{":
            out = self.seq("}")
            self.next()
            return f"<mrow>{out}</mrow>"
        if p[0] == "\\":
            return self.command(p[1:])
        if re.fullmatch(r"[0-9]+(?:\.[0-9]+)?", p):
            return f"<mn>{p}</mn>"
        if re.fullmatch(r"[A-Za-z]", p):
            return f"<mi>{p}</mi>"
        if p in "([":
            return f'<mo stretchy="false" form="prefix">{p}</mo>'
        if p in ")]":
            return f'<mo stretchy="false" form="postfix">{p}</mo>'
        if p == "-":
            return "<mo>−</mo>"
        if p == "|":
            return '<mo stretchy="false">|</mo>'
        if p == "'":
            return "<mo>′</mo>"
        if p in "&":
            return "<mo>&amp;</mo>"
        return f"<mo>{self.esc(p)}</mo>"

    def command(self, c):
        if c in GREEK:
            return f"<mi>{GREEK[c]}</mi>"
        if c in SYMS:
            ch = SYMS[c]
            if c in ("ell", "hbar"):
                return f"<mi>{ch}</mi>"
            return f"<mo>{ch}</mo>"
        if c in BIGOPS:
            return f"<mo>{BIGOPS[c]}</mo>"
        if c in FUNCS:
            return f'<mi mathvariant="normal">{c}</mi>'
        if c in ("frac", "tfrac", "dfrac"):
            a, b = self.group(), self.group()
            return f"<mfrac>{a}{b}</mfrac>"
        if c == "sqrt":
            return f"<msqrt>{self.group()}</msqrt>"
        if c in ("mathbf", "boldsymbol", "bm"):
            g = self.raw_group_text() if self.peek() == "{" else self.next()
            out = "".join(GREEK_BOLD.get(ch, bold_italic(ch)) if ch.isalpha() or ch in GREEK_BOLD else ch for ch in
                          (GREEK[g[1:]] if g.startswith("\\") and g[1:] in GREEK else ("∇" if g == "\\nabla" else g)))
            return f"<mi>{out}</mi>"
        if c == "mathcal":
            g = self.raw_group_text()
            return f"<mi>{''.join(CAL.get(ch, ch) for ch in g)}</mi>"
        if c == "mathbb":
            g = self.raw_group_text()
            return f"<mi>{''.join(BB.get(ch, ch) for ch in g)}</mi>"
        if c in ("mathrm", "operatorname", "rm", "mathsf", "mathit"):
            g = self.raw_group_text() if self.peek() == "{" else self.next()
            return f'<mi mathvariant="normal">{self.esc(g)}</mi>'
        if c == "text":
            return f"<mtext>{self.esc(self.raw_group_text())}</mtext>"
        if c in ("bar", "overline"):
            return f"<mover>{self.group()}<mo>¯</mo></mover>"
        if c in ("tilde", "widetilde"):
            return f"<mover>{self.group()}<mo>~</mo></mover>"
        if c in ("hat", "widehat"):
            return f"<mover>{self.group()}<mo>^</mo></mover>"
        if c == "dot":
            return f"<mover>{self.group()}<mo>˙</mo></mover>"
        if c == "vec":
            return f"<mover>{self.group()}<mo>→</mo></mover>"
        if c in ("quad", "qquad"):
            return f'<mspace width="{1.0 if c == "quad" else 2.0}em"></mspace>'
        if c in (",", ";", ":", ">"):
            return '<mspace width="0.167em"></mspace>'
        if c == " ":
            return '<mspace width="0.25em"></mspace>'
        if c == "!":
            return ""
        if c in ("left", "right"):
            d = self.next()
            if d == ".":
                return ""
            d = {"\\{": "{", "\\}": "}", "\\|": "‖", "\\langle": "⟨", "\\rangle": "⟩"}.get(d, d)
            form = "prefix" if c == "left" else "postfix"
            return f'<mo stretchy="false" form="{form}">{self.esc(d)}</mo>'
        if c in ("{", "}"):
            return f'<mo stretchy="false">{c}</mo>'
        if c == "|":
            return "<mo>‖</mo>"
        if c in ("lVert", "rVert"):
            return "<mo>‖</mo>"
        if c in ("big", "Big", "bigl", "bigr", "Bigl", "Bigr", "biggl", "biggr", "displaystyle", "limits"):
            return ""
        if c == "underbrace":
            a = self.group()
            return a
        return f"<mi>{self.esc(c)}</mi>"


def tex_to_mathml(tex, display=False):
    p = TeX(tex)
    body = p.seq("\0")
    tag = 'display="block"' if display else 'display="inline"'
    return f"<math {tag}><mrow>{body}</mrow></math>"


# ------------------------------------------------------------------ inline markup

MARKS = {"{green}": '<span class="tier green">● Green</span>', "{yellow}": '<span class="tier yellow">● Yellow</span>',
         "{red}": '<span class="tier red">● Red</span>',
         "{ok}": '<span class="mk ok" title="proved or checked">✓</span>',
         "{no}": '<span class="mk no" title="fails or not established">✗</span>',
         "{pt}": '<span class="mk pt" title="argued or partly checked">◐</span>',
         "{na}": '<span class="mk na" title="not applicable">–</span>',
         "{rec}": '<span class="mk rec" title="recalled from the literature, not checked here">◇</span>'}


def inline(s):
    """Convert inline markup of one text span to HTML."""
    out, i = [], 0
    pat = re.compile(r"\$([^$]+)\$|`([^`]+)`|\*\*(.+?)\*\*|(?<![\w*])\*([^*\s][^*]*?)\*(?![\w*])|\[([^\]]+)\]\(([^)]+)\)|(\{ok\}|\{no\}|\{pt\}|\{na\}|\{rec\}|\{green\}|\{yellow\}|\{red\})")
    for m in pat.finditer(s):
        out.append(html.escape(s[i:m.start()], quote=False))
        if m.group(1) is not None:
            out.append(tex_to_mathml(m.group(1)))
        elif m.group(2) is not None:
            out.append(f"<code>{html.escape(m.group(2), quote=False)}</code>")
        elif m.group(3) is not None:
            out.append(f"<b>{inline(m.group(3))}</b>")
        elif m.group(4) is not None:
            out.append(f"<em>{inline(m.group(4))}</em>")
        elif m.group(5) is not None:
            out.append(f'<a href="{html.escape(m.group(6), quote=True)}">{inline(m.group(5))}</a>')
        else:
            out.append(MARKS[m.group(7)])
        i = m.end()
    out.append(html.escape(s[i:], quote=False))
    return "".join(out)


# ------------------------------------------------------------------ Lean lookup

_lean_cache = {}


def approved_suffixes():
    """Lean statements the maintainer approved (lean/approvals.json): only these may be called proved in Lean."""
    d = json.load(open(os.path.join(ROOT, "lean", "approvals.json"), encoding="utf-8"))["approvals"]
    return {v["theorem"] for v in d.values() if v["state"] == "approved"}


def is_approved(name):
    short = name.split(".")[-1]
    return any(a.split(".")[-1] == short and a.endswith(name) for a in approved_suffixes())


def lean_source(path, name):
    full = os.path.join(ROOT, path)
    if full not in _lean_cache:
        _lean_cache[full] = open(full, encoding="utf-8").read()
    text = _lean_cache[full]
    short = name.split(".")[-1]
    m = re.search(rf"^(?:@\[[^\]]*\]\s*)?(?:noncomputable\s+)?(?:theorem|lemma|def)\s+(?:[\w']+\.)*{re.escape(short)}\b", text, flags=re.M)
    if not m:
        return None
    start = m.start()
    # include the doc comment right above
    before = text[:start].rstrip("\n")
    if before.endswith("-/"):
        k = before.rfind("/--")
        if k != -1 and "\n\n" not in before[k:]:
            start = k
    end = text.find(":=", m.end())
    nxt = text.find("\n", end)
    stmt = text[start:nxt if nxt != -1 else end + 2]
    return stmt.rstrip()


# ------------------------------------------------------------------ blocks

STATUS = {"leancheck": ("ok", "Lean checks the proof"), "exact": ("ok", "checked exactly"), "arg": ("pt", "argued"),
          "open": ("no", "not established"), "rec": ("rec", "recalled from the literature")}


class Builder:
    def __init__(self):
        self.h = []          # html chunks
        self.toc = []        # (level, id, text)
        self.claims = []
        self.problems = []
        self.title = ""
        self.eyebrow = ""
        self.lede = ""
        self.slug_count = {}

    def slug(self, text):
        s = re.sub(r"[^a-z0-9]+", "-", re.sub(r"<[^>]+>", "", text).lower()).strip("-")[:48] or "s"
        n = self.slug_count.get(s, 0)
        self.slug_count[s] = n + 1
        return s if n == 0 else f"{s}-{n}"

    def para(self, text):
        return f"<p>{inline(text)}</p>"

    def display(self, text):
        m = re.fullmatch(r"\$\$(?:\[([^\]]*)\])?\s*(.+?)\s*\$\$", text, flags=re.S)
        label, tex = m.group(1), m.group(2)
        lab = f'<span class="eq-label">{html.escape(label)}</span>' if label else ""
        return f'<div class="eq-box">{lab}{tex_to_mathml(tex, True)}</div>'

    def table(self, rows, caption):
        cells = [[c.strip() for c in r.strip().strip("|").split("|")] for r in rows]
        head, body = cells[0], [r for r in cells[1:] if not all(re.fullmatch(r":?-+:?", c) for c in r)]
        t = ['<div class="tablewrap"><table>']
        if caption:
            t.append(f"<caption>{inline(caption)}</caption>")
        t.append("<thead><tr>" + "".join(f'<th scope="col">{inline(c)}</th>' for c in head) + "</tr></thead><tbody>")
        for r in body:
            t.append("<tr>" + "".join(f"<td>{inline(c)}</td>" for c in r) + "</tr>")
        t.append("</tbody></table></div>")
        return "".join(t)

    def lst(self, lines):
        ordered = bool(re.match(r"\d+\.\s", lines[0]))
        items, cur = [], None
        for ln in lines:
            m = re.match(r"(?:- |\d+\.\s)(.*)", ln)
            if m:
                cur = [m.group(1)]
                items.append(cur)
            else:
                cur.append(ln.strip())
        tag = "ol" if ordered else "ul"
        return f"<{tag}>" + "".join(f"<li>{inline(' '.join(i))}</li>" for i in items) + f"</{tag}>"

    def figure(self, name, caption):
        p = os.path.join(FIGS, name + ".svg")
        if not os.path.exists(p):
            self.problems.append(f"figure {name} not built")
            return ""
        svg = open(p, encoding="utf-8").read().strip()
        return f'<figure class="diagram-box" id="fig-{name}">{svg}<figcaption>{inline(caption)}</figcaption></figure>'

    def lean_block(self, spec):
        path, name = [x.strip() for x in spec.split("::")]
        src = lean_source(path, name)
        if src is None:
            self.problems.append(f"Lean name {name} not found in {path}")
            return ""
        return (f'<div class="leanbox"><div class="lean-cap">Lean · <code>{html.escape(name)}</code> · '
                f'<code>{html.escape(path)}</code></div><pre class="lean"><code>{html.escape(src, quote=False)}</code></pre></div>')

    def claim(self, head, body_lines):
        m = re.match(r"(FP-\d+)\s*\|\s*(\w+)\s*\|\s*(.+)", head)
        cid, status, title = m.group(1), m.group(2), m.group(3)
        if status not in STATUS:
            self.problems.append(f"{cid}: status {status}")
        ev_line = [l for l in body_lines if l.startswith("evidence:")]
        text = [l for l in body_lines if not l.startswith("evidence:")]
        evidence = [e.strip() for e in (ev_line[0][len("evidence:"):].split(";") if ev_line else []) if e.strip()]
        leans = []
        ev_html = []
        for e in evidence:
            k, _, v = e.partition(":")
            if k == "Lean":
                name, _, path = v.partition("@")
                if lean_source(path.strip(), name.strip()) is None:
                    self.problems.append(f"{cid}: Lean name {name} not in {path}")
                leans.append({"name": name.strip(), "file": path.strip()})
                ev_html.append(f'<span class="ev">Lean <code>{html.escape(name.strip())}</code></span>')
            elif k == "WL":
                if not os.path.exists(os.path.join(ROOT, v.strip().split("#")[0])):
                    self.problems.append(f"{cid}: file {v} missing")
                ev_html.append(f'<span class="ev">Wolfram <code>{html.escape(v.strip())}</code></span>')
            else:
                ev_html.append(f'<span class="ev">{html.escape(k)} {inline(v.strip())}</span>')
        cls, label = STATUS[status]
        approved = status == "leancheck" and bool(leans) and all(is_approved(l["name"]) for l in leans)
        if approved:
            label = "proved in Lean (approved statements)"
        self.claims.append({"id": cid, "status": status, "title": re.sub(r"\$[^$]*\$", "", title), "lean": leans,
                            "evidence": evidence, "statement": " ".join(text), "proved_in_lean_approved": approved})
        return (f'<div class="claim" id="{cid}"><div class="claim-head"><span class="mk {cls}">{MARKS_CHAR[cls]}</span> '
                f'<b>{cid}</b> · {inline(title)} <span class="claim-status">{label}</span></div>'
                f'<div class="claim-body">{"".join(self.para(t) for t in self.split_paras(text))}</div>'
                f'<div class="claim-ev">{" ".join(ev_html)}</div></div>')

    @staticmethod
    def split_paras(lines):
        paras, cur = [], []
        for l in lines:
            if not l.strip():
                if cur:
                    paras.append(" ".join(cur))
                    cur = []
            else:
                cur.append(l.strip())
        if cur:
            paras.append(" ".join(cur))
        return paras

    def render_blocks(self, lines):
        """Render a list of source lines to html (recursive for boxes)."""
        out = []
        i = 0
        while i < len(lines):
            ln = lines[i]
            if not ln.strip():
                i += 1
                continue
            if ln.startswith("!callout"):
                kind = ln.split()[1] if len(ln.split()) > 1 else ""
                j = self.find_end(lines, i)
                out.append(f'<div class="callout {kind}">{self.render_blocks(lines[i + 1:j])}</div>')
                i = j + 1
            elif ln.startswith("!thm"):
                m = re.match(r"!thm\s+(.*?)(?:\s*\{#([\w-]+)\})?\s*$", ln)
                j = self.find_end(lines, i)
                tid = m.group(2) or self.slug(m.group(1))
                out.append(f'<div class="thm" id="{tid}"><div class="thm-head">{inline(m.group(1))}</div>{self.render_blocks(lines[i + 1:j])}</div>')
                i = j + 1
            elif ln.startswith("!proof"):
                j = self.find_end(lines, i)
                out.append(f'<div class="proof"><div class="proof-head">Proof</div>{self.render_blocks(lines[i + 1:j])}</div>')
                i = j + 1
            elif ln.startswith("!claim"):
                j = self.find_end(lines, i)
                out.append(self.claim(ln[len("!claim"):].strip(), lines[i + 1:j]))
                i = j + 1
            elif ln.startswith("!dual"):
                lab = [x.strip() for x in ln[len("!dual"):].split("|")]
                j = i + 1
                left, right = [], []
                while j < len(lines) and re.match(r"[LR]:", lines[j]):
                    (left if lines[j][0] == "L" else right).append(lines[j][2:].strip())
                    j += 1
                col = lambda cls, label, eqs: (f'<div class="dual-col {cls}"><span class="eq-label">{inline(label)}</span>'
                                               + "".join(tex_to_mathml(e, True) for e in eqs) + "</div>")
                out.append('<div class="dual-eq">' + col("dyad", lab[0], left) + col("ga", lab[1], right) + "</div>")
                i = j
            elif ln.startswith("!fig"):
                name, _, cap = ln[len("!fig"):].partition("|")
                out.append(self.figure(name.strip(), cap.strip()))
                i += 1
            elif ln.startswith("!lean"):
                out.append(self.lean_block(ln[len("!lean"):].strip()))
                i += 1
            elif ln.startswith("!toc"):
                out.append("@@TOC@@")
                i += 1
            elif ln.startswith("!see"):
                items = [x.strip() for x in ln[len("!see"):].split(";") if x.strip()]
                links = []
                for it in items:
                    slug, _, label = it.partition("|")
                    links.append(f'<a href="../{slug.strip()}/">{inline(label.strip())}</a>')
                out.append('<p class="see"><b>Related pages.</b> ' + " · ".join(links) + "</p>")
                i += 1
            elif ln.startswith("!ledger"):
                out.append("@@LEDGER@@")
                i += 1
            elif ln.startswith("!json"):
                out.append("@@JSON@@")
                i += 1
            elif ln.startswith("$$"):
                j = i
                buf = [ln]
                while not re.search(r"\$\$\s*$", buf[-1]) or (len(buf) == 1 and buf[0].count("$$") < 2):
                    j += 1
                    buf.append(lines[j])
                out.append(self.display(" ".join(b.strip() for b in buf)))
                i = j + 1
            elif ln.startswith("## ") or ln.startswith("### "):
                lvl = 2 if ln.startswith("## ") else 3
                text = ln[lvl + 1:].strip()
                m = re.match(r"(.*?)\s*\{#([\w-]+)\}\s*$", text)
                hid = m.group(2) if m else self.slug(text)
                text = m.group(1) if m else text
                self.toc.append((lvl, hid, text))
                if lvl == 2:
                    out.append(f'</section>\n<section class="prose-sec" id="{hid}"><h2>{inline(text)}</h2>')
                else:
                    out.append(f'<h3 id="{hid}">{inline(text)}</h3>')
                i += 1
            elif ln.startswith("|"):
                cap = ""
                if out and out[-1].startswith("@@CAP@@"):
                    cap = out.pop()[len("@@CAP@@"):]
                j = i
                while j < len(lines) and lines[j].startswith("|"):
                    j += 1
                out.append(self.table(lines[i:j], cap))
                i = j
            elif ln.startswith("Table:"):
                out.append("@@CAP@@" + ln[len("Table:"):].strip())
                i += 1
            elif re.match(r"(- |\d+\.\s)", ln):
                j = i + 1
                while j < len(lines) and lines[j].strip() and (lines[j].startswith("  ") or re.match(r"(- |\d+\.\s)", lines[j])):
                    j += 1
                out.append(self.lst(lines[i:j]))
                i = j
            else:
                j = i
                buf = []
                while j < len(lines) and lines[j].strip() and not re.match(r"(!|\$\$|## |### |\||- |\d+\.\s|Table:)", lines[j]):
                    buf.append(lines[j].strip())
                    j += 1
                if not buf:
                    buf = [ln.strip()]
                    j = i + 1
                out.append(self.para(" ".join(buf)))
                i = j
        return "\n".join(out)

    @staticmethod
    def find_end(lines, i):
        depth = 0
        for j in range(i, len(lines)):
            if re.match(r"!(callout|thm|proof|claim)\b", lines[j]):
                depth += 1
            elif lines[j].strip() == "!end":
                depth -= 1
                if depth == 0:
                    return j
        raise SystemExit(f"unterminated block starting at line {i + 1}: {lines[i][:60]}")


MARKS_CHAR = {"ok": "✓", "no": "✗", "pt": "◐", "rec": "◇", "na": "–"}

STYLE = """<style>
.article .math-steps { grid-template-columns: minmax(0, 1fr); } .article .math-steps li { min-width: 0; }
.mk { font-weight: 800; font-size: 1.18em; line-height: 1; display: inline-block; min-width: 1.1em; text-align: center; }
.mk.ok { color: #1f7a3a; } .mk.no { color: #b8342a; } .mk.pt { color: #b3680d; } .mk.rec { color: #56626e; } .mk.na { color: #56626e; }
@media (prefers-color-scheme: dark) { .mk.ok { color: #6fd08c; } .mk.no { color: #ef7a6e; } .mk.pt { color: #e9a24a; } }
nav.toc { background: var(--surface); border: 1px solid var(--rule); border-radius: 10px; padding: 12px 18px; display: grid; gap: 6px; }
nav.toc ol { list-style: none; padding-left: 0; gap: 2px; max-width: none; columns: 2 320px; }
nav.toc ol ol { columns: 1; padding-left: 18px; font-size: 14px; }
nav.toc li { line-height: 1.5; break-inside: avoid; }
.thm, .proof, .claim { background: var(--surface); border: 1px solid var(--rule); border-radius: 10px; padding: 12px 16px; display: grid; gap: 8px; }
.thm { border-left: 4px solid var(--cm); } .proof { border-left: 4px solid var(--rule); background: var(--inset); } .claim { border-left: 4px solid var(--atom); }
.thm-head, .proof-head, .claim-head { font: 600 14px var(--display); }
.proof-head { color: var(--muted); }
.claim-status { font: 500 11.5px var(--mono); color: var(--muted); text-transform: uppercase; letter-spacing: 0.05em; margin-left: 6px; }
.claim-ev { display: flex; flex-wrap: wrap; gap: 6px 10px; font-size: 13px; color: var(--muted); }
.claim-ev .ev { background: var(--chip); border-radius: 6px; padding: 1px 8px; }
.leanbox { background: var(--inset); border: 1px solid var(--rule); border-radius: 10px; overflow-x: auto; }
.lean-cap { font: 500 11.5px var(--mono); color: var(--muted); padding: 6px 12px; border-bottom: 1px solid var(--rule); }
pre.lean { margin: 0; padding: 10px 14px; font: 0.84rem/1.55 var(--mono); white-space: pre; }
pre.lean code { background: none; padding: 0; }
.tablewrap table td, .tablewrap table th { vertical-align: top; }
.tablewrap table td:first-child { white-space: nowrap; }
.tier { font-weight: 700; white-space: nowrap; } .tier.green { color: #1f7a3a; } .tier.yellow { color: #b3680d; } .tier.red { color: #b8342a; }
.see { font-size: 14.5px; color: var(--muted); border-top: 1px solid var(--rule); padding-top: 8px; }
</style>"""


def site_slugs():
    return {p["slug"] for p in json.load(open(os.path.join(ROOT, "site.json"), encoding="utf-8"))["pages"]}


def main():
    check = "--check" in sys.argv
    b = Builder()
    lines = open(SRC, encoding="utf-8").read().splitlines()
    head, body = [], []
    for ln in lines:
        if ln.startswith("# "):
            b.title = ln[2:].strip()
        elif ln.startswith("eyebrow:"):
            b.eyebrow = ln[8:].strip()
        elif ln.startswith("lede:"):
            b.lede = ln[5:].strip()
        elif ln.startswith("meta:"):
            head.append(ln[5:].strip())
        else:
            body.append(ln)
    desc = next((h for h in head if h.startswith("description=")), "description=")[len("description="):]
    rendered = b.render_blocks(body)
    # table of contents
    toc, stack = [], 0
    for lvl, hid, text in b.toc:
        if lvl == 2:
            if stack:
                toc.append("</ol></li>" if stack == 2 else "</li>")
            toc.append(f'<li><a href="#{hid}">{inline(text)}</a>')
            stack = 1
        else:
            if stack == 1:
                toc.append("<ol>")
                stack = 2
            toc.append(f'<li><a href="#{hid}">{inline(text)}</a></li>')
    if stack:
        toc.append("</ol></li>" if stack == 2 else "</li>")
    nav = '<nav class="toc" aria-label="Contents"><b>Contents</b><ol>' + "".join(toc) + "</ol></nav>"
    rendered = rendered.replace("@@TOC@@", nav)
    rows = []
    for c in b.claims:
        cls, label = STATUS[c["status"]]
        if c.get("proved_in_lean_approved"):
            label = "proved in Lean (approved statements)"
        ev = "; ".join(f"Lean {html.escape(l['name'])}" for l in c["lean"]) or "; ".join(html.escape(e) for e in c["evidence"])
        rows.append(f'<tr><td><a href="#{c["id"]}">{c["id"]}</a></td><td><span class="mk {cls}">{MARKS_CHAR[cls]}</span> {label}</td>'
                    f'<td>{inline(c["title"])}</td><td>{ev}</td></tr>')
    ledger = ('<div class="tablewrap"><table><caption>Every claim of the page, with its status and evidence.</caption>'
              '<thead><tr><th scope="col">Id</th><th scope="col">Status</th><th scope="col">Claim</th><th scope="col">Evidence</th></tr></thead><tbody>'
              + "".join(rows) + "</tbody></table></div>")
    rendered = rendered.replace("@@LEDGER@@", ledger)
    js = json.dumps({"page": "first-principles", "claims": b.claims}, ensure_ascii=False, indent=1)
    rendered = rendered.replace("@@JSON@@", '<details><summary>The ledger as JSON (the same data as claims.json)</summary><pre><code>'
                                + html.escape(js, quote=False) + "</code></pre></details>")
    if rendered.startswith("</section>"):
        rendered = rendered[len("</section>"):].lstrip()
    else:
        rendered = '<section class="prose-sec">' + rendered
    slugs = site_slugs()
    for m in re.finditer(r'href="\.\./([\w/.-]+?)/?(?:#[\w-]*)?"', page if False else rendered):
        slug = m.group(1).rstrip("/")
        if slug not in slugs and not slug.startswith(("text", "assets")):
            b.problems.append(f"link to a page that is not in site.json: ../{slug}/")
    reg_path = os.path.join(ROOT, "site", "first-principles", "selectors.json")
    reg = json.load(open(reg_path, encoding="utf-8"))
    known = {c["id"] for c in b.claims}
    for sel in reg["selectors"]:
        for cid in sel["claims"]:
            if cid not in known:
                b.problems.append(f"selectors.json: {sel['id']} cites unknown claim {cid}")
        n = sum(sel[m] in ("yes", "na") for m in ("M1", "M2", "M3", "M4", "M5"))
        want = "green" if n == 5 else ("yellow" if n == 4 else "red")
        if sel["tier"] != want or sel["marks_met"] != n:
            b.problems.append(f"selectors.json: {sel['id']} has tier {sel['tier']} but meets {n} marks ({want})")
        if sel["verdict"] == "admissible" and sel["tier"] != "green":
            b.problems.append(f"selectors.json: {sel['id']} is admissible but not green")
    ids = [c["id"] for c in b.claims]
    if len(ids) != len(set(ids)):
        b.problems.append("duplicate claim ids")
    page = (f"<title>{html.escape(b.title)} · AIM</title>\n"
            f'<meta name="description" content="{html.escape(desc, quote=True)}" />\n{STYLE}\n'
            f'<main class="article">\n<header class="art-head">\n  <div class="eyebrow">{html.escape(b.eyebrow)}</div>\n'
            f"  <h1>{inline(b.title)}</h1>\n  <p class=\"lede\">{inline(b.lede)}</p>\n</header>\n\n"
            f"{rendered}\n</section>\n"
            f'<footer class="art-foot"><span>AIM · Reference · First Principles</span></footer>\n</main>\n')
    page = page.replace("<section class=\"prose-sec\"></section>", "")
    try:
        ET.fromstring(f"<article-source>\n{page}\n</article-source>")
    except ET.ParseError as exc:
        b.problems.append(f"not well-formed XML: {exc}")
    if "!" in re.sub(r"<svg.*?</svg>", "", page, flags=re.S).replace("<!--", ""):
        # an exclamation mark is a reviewer guardrail (no factorials, no shouting); report where
        for m in re.finditer(r"!", re.sub(r"<svg.*?</svg>", "", page, flags=re.S)):
            b.problems.append("exclamation mark in page text near: " + re.sub(r"\s+", " ", page[max(0, m.start() - 40):m.start() + 20]))
            break
    if 'mathvariant="bold"' in page or "`" in re.sub(r"<code>.*?</code>", "", page, flags=re.S):
        b.problems.append("bold mathvariant or raw backtick")
    if b.problems:
        print("PROBLEMS:\n  " + "\n  ".join(b.problems))
        sys.exit(1)
    if check:
        same = os.path.exists(OUT) and open(OUT, encoding="utf-8").read() == page
        print("up to date" if same else "OUT OF DATE: run tools/build_first_principles.py")
        sys.exit(0 if same else 1)
    open(OUT, "w", encoding="utf-8").write(page)
    json.dump({"page": "first-principles", "claims": b.claims}, open(CLAIMS, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    print(f"wrote {os.path.relpath(OUT, ROOT)} ({len(page)} bytes), {len(b.claims)} claims, {len(b.toc)} headings")


if __name__ == "__main__":
    main()
