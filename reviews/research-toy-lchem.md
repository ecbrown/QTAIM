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

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

**Rounds: 2. Final verdict: PASS.** Round 2 reported no blocking finding. The status is left for the coordinator to set at merge.

The final round read the page with sha256 `4fa2ff20877ac8c6c1cdecb27e3b12409f5656b89f5d54063ede8eddd6d12757`: its text with the large SVG blocks replaced by markers (as `new-page.html`, sha256 `8fc3e36af588ba07370902fb47f32540146b56395e267755d1b84919d45e1b58`), the word diff against the page at 56981f8, the site rules, the glossary, the register of postulates, the determination theorem, the standards table, the page's earlier review record and the text of the pages it links to. The review outputs are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`. The final round used prompt version 1 (the first prompt; item 7, that what the package lacks is a limit of the review and not a finding against the page, was added for later runs). Both rounds ran under the first prompt.

Findings and dispositions:

- **Round 1: CHANGES REQUIRED.** The page was a mechanical realignment (names, terms, spelling) checked by a quick diff; this is its first full review.
  1. BLOCKING. The sentence "The density studied is J0, normalized to one; it is also the selector, the field whose gradient flow defines the basins" omits the frame of the selector postulate (the register requires every selector to name its frame). *Disposition:* Applied. The sentence now reads "... it is also the selector, taken in the rest frame of the nuclei, the field whose gradient flow defines the basins". The toy's centers are fixed in its own frame, and the quantum-nuclei section of the page says that its fields are not the selector J0 of a clamped state, which agrees with the added words.
  2. ADVISORY. Spell out "atoms in molecules (AIM)" in the eyebrow "A test density for AIM integration". *Disposition:* Rejected. The eyebrow is a label; the page introduces the method in its section "AIM in a few lines", which the banner of the page records as independently reviewed on 2026-12-05, and the glossary defines the term.
  3. ADVISORY. Say that the speed of light of the toy, the CODATA 2018 inverse fine-structure constant, is in atomic units. *Disposition:* Rejected. The section opens with "Hartree atomic units are used", and the sentence is unchanged by the realignment but for spelling.
  4. ADVISORY. Say that PROVENANCE.txt and NOTICE.txt, which the page links, are not in the review package. *Disposition:* Rejected. A public page does not mention a review package; both files are served with the page.
- **Round 2: PASS.** The page had changed by the one applied finding of round 1.
  1. ADVISORY. Say that PROVENANCE.txt and NOTICE.txt, which the page links, are not included in the review bundle. *Disposition:* Rejected, as in round 1. A public page does not mention a review bundle, and both files are served with the page.
  2. ADVISORY. Say next to the placeholder "Computed in the page." that its values are produced by the WebAssembly module and are not in the review bundle. *Disposition:* Rejected. The note says that the values are computed in the page, which is what a reader needs; what the bundle lacks is a limit of the review, listed below.
  3. ADVISORY. The same for the placeholders "Computed when this section comes into view." *Disposition:* Rejected, for the same reason.
  4. ADVISORY. The same for the placeholder "Ready when the module has loaded." of the agreement check. *Disposition:* Rejected, for the same reason.
  5. ADVISORY. Say that the header of the toy, which records the CODATA values, is external to the review bundle. *Disposition:* Rejected, for the same reason. The sentence says that the values are recorded in the header of the toy.

What the reviewer could not check: it cannot open links or run commands, and it checks numbers only against the data in the package. Its own list for the final round:
- All numeric outputs and figures produced by the in-page WebAssembly module (all contents of the <div class="toy-app"> placeholders, e.g.
- The contents of ../assets/research-toy-lchem/PROVENANCE.txt and ../assets/research-toy-lchem/licenses/NOTICE.txt. Reason: those files are not included in the inlined package; verifying checksums and license notices requires access to the site's assets or the module distribution.
- The native build outputs and the byte-for-byte rebuild verification claimed by the page (the agreement check). Reason: reproducing or validating this requires building the C sources and running the comparison; the reviewed bundle does not supply the native build artifacts or the build environment.
- CODATA numeric values as used in the toy's header (to check the exact numeric constants). Reason: the toy header is not included as a static file in this bundle.
- Running the Lean proofs in SelectorDetermination.lean through the Lean prover. Reason: execution of Lean is not available here; the file was read but not mechanically checked.
- Any external URLs or assets reachable only by HTTP(S) (for example the linked assets and provenance files). Reason: no network access in this review.

The reviewer's own account of what it checked in the final round (reported as given; the author did not verify it):
- Mathematics: The key mathematical statements made on the page are supported by the included Lean file (SelectorDetermination.lean) and by the equations in the page;
- Numbers: Static numeric assertions contained in the page prose were checked for consistency with the package where possible; numeric outputs produced only by the interactive module (toy-app blocks) could not be checked (see Not Checked).
- Citations: Internal links to the glossary anchors used in the text resolve to ids present in glossary-text.html (for example the selector entry id="selector"). The linked page ../research-toy-spacetime/ is present in the package and supports the cited analogy.
- Writing rules: The page follows the site's writing rules in the package: American English spellings, the opening is a neutral question, "atoms in molecules" / "AIM" is used for the method, QTAIM is not used for the method in the page text, no exclamation marks or raw backticks are present in...
- Message fit: The page fits the stated Message: it treats the calculation as supplying fields, it does not claim that an action defines the atoms, it states the selector postulate (J0 in the nuclear rest frame) and cites the determination theorem, and it reports closure and L(Ω) as computed.

Run of the final round: Run 2026-12-11T22:03:05 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 76 s.
