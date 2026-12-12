# Review: research-toy-lchem (a toy electron density with exact atomic surfaces)

**Public edition status, 2026-12-08.** The page is withheld pending independent checks of the
published maps and numerical outputs, or a revision limited to individually checked results.
The review below remains the record for the claims and tested quantities within its scope.

**Verdict: passed** (2026-12-05), by an independent AI reviewer agent, for `dev-site-toy-page` `cff1f07` with the
changes of that review applied (reviews/site-toy-2026-12-05.md).

## Checked

- Mathematics re-derived: the model's J0 and current; the Gaussian pair's J0, its derivatives and the argument that
  every critical point lies on the axis; the Slater pair's zero-flux sheet and its critical points; the population
  integrals; the Slater J0 next to a point nucleus at finite c; the Gaussian pair in a field; the current of a common
  spinor in a magnetic field and the statements about the two magnetic settings; the transport formulas, continuity and
  the carried surface of the moving density; the quantum-nuclei widths and the mass-weighted field; what the sum over
  critical points above the floor means; the contact energy (epsilon is the 1s contact energy with moments aligned,
  minus that with spins aligned).
- Text computed by the page, read in a headless Chrome dump of the whole page against its prose.
- Numbers recomputed independently: the exact population and bond point at field 0.03; the carried surface's crossing,
  the nearest bond point and the largest relative normal gradient at t = 0.4; the contact energy against the hydrogen
  hyperfine splitting; the toy's magnetic current against the derived formula.
- Numbers reproduced from the toy's source (commit `5004a72`, not yet public; checksums as in PROVENANCE.txt): the
  page's module byte for byte and the native values. Against the page's earlier build from toy `b30cb62`, no recorded
  native value moved outside the six critical-point cases (the toy's later changes were not reviewed here).
- An automated run in headless Chrome moves every control, and the agreement check passes (11365 values in 46 cases).
- Statements about earlier reviews against their records. That those reviews were by AI reviewer agents, as the
  opening box now says, was stated to the reviewer by the coordinating session; the records do not say.
- Licences: the wasi-libc and compiler-rt licence files equal the installed packages byte for byte; musl's
  COPYRIGHT has the checksum NOTICE.txt states.
- Citations: both are tagged [record] or [secondhand]; the multicomponent reference agrees with the research code's
  source list. No full text was read.
- Mechanics: the page parses; no exclamation mark, bold variant or stray backtick; the figure recompiles from its
  `.tex` byte for byte.

## Not checked

The interface code line by line; the critical-point search as an algorithm; the basin maps and isosurfaces, and the
page's other computed figures, by an independent method; the CODATA constants against their publication (compared
from memory only); the timing tables; the toy's changes after `b30cb62` as code;
whether musl's COPYRIGHT is the copy carried by the linked wasi-libc (not verifiable without a download; the version
number the notice gave has been removed); Firefox, Safari, macOS, Windows, touch.

## Realignment (2026-12-11)

**Quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.** The realignment of this page is mechanical (names, terms and spellings only; no claim, number, equation, opening or framing changed), so it gets a quick check and not a full review. The agent was given only the old page, the new page, the word diff, the Writing and The site sections of AGENTS.md, the glossary and the standards table, and it confirmed four things: the diff changes no claim, number, equation, opening or framing; names follow the standard; spelling is American; the build log ends with 0 problems and the page parses as XML. The status is left for the coordinator to set at merge.

Changes: "QTAIM" became "AIM" in the title, the eyebrow, the h1, the heading "AIM in a few lines", one sentence, the reference line and the footer ("libqtaim" stays; the anchor id s-qtaim is unchanged); British spellings became American (center, centers, colored, licenses, localized, localization, modeled, modeling, normalized, normalization, polarizes, polarizabilities, symmetrized, Neighboring). Thirty hunks in all. The sections marked "Reviewed" contain only spelling and name changes since the review of 2026-12-05; the opening, every number, equation and citation are unchanged.

- **Author's self-checks:** the page parses as XML; the preview build reports 0 problems; comparison with the page at 56981f8: numeric tokens removed: none; numeric tokens added:   none; <svg> spans: identical (1); <script> spans: identical (6); <style> spans: identical (1); <code> spans: identical (0); <math> spans: identical (46); XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page (the copy the agent checked):** `55e21b729071e6c046e1aa2a0c12fadb11a2091274d264f35634456b136ebb0d`.
- **Not changed:** the registered figure research-toy-lchem-0 (aria-label and description still say "two-centre"); the page scripts under site/assets/research-toy-lchem still contain British spellings in interface strings: page-sections.js (6 lines: "centre", "normalisation", "coloured"), page-explorer.js (5 lines: "centre", "normalisation", "Polarisation") and page-core.js (1 line: "colours"); the scripts and the module are pinned by hash in PROVENANCE.txt, so they were reported and left.
- **For site.json:** none; the title and the card agree with the page.
