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

**Rounds: 2. Final verdict: PASS.** Round 2 reported no blocking finding. The page changed after this round, by the edits that followed the Codex review below; the final page has sha256 `b900a25499af88e38aa22b3b8ff533656c748aaab20e6b6f8654d299ff286a64`. The status is left for the coordinator to set at merge.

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

## Full review (2026-12-11): Codex gpt-6-astra ultra

**Rounds: 3. Final verdict: CHANGES REQUIRED.** The page changed after the last round, by the edits made in response to its findings; the final page has sha256 `b900a25499af88e38aa22b3b8ff533656c748aaab20e6b6f8654d299ff286a64`. Of the three blocking findings of round 3, one was applied to the page; the other two concern the pinned scripts of the page and the registered figure (the label of the moving-surface statistic of page-sections.js, and the spelling and terminology of the accessible text and of the strings of page-core.js, page-sections.js and page-explorer.js). They are reported to the coordinator for the owner of the toy. The page was not read again after the edits. The status is left for the coordinator to set at merge.

The maintainer decided on 2026-12-11 that every page whose mathematics changed gets a Codex review. Codex (model gpt-6-astra, reasoning effort ultra, read-only sandbox) read a snapshot of the full package of the page (the page and the page before the realignment, the word diff, the glossary, the register, the determination theorem, the standards, the linked pages and the assets, if any), with the original full-review prompt of the realignment (the prompt of the Gemini review) and a block that asks for an independent re-derivation of the mathematics, of the numbers against the data and of the citations. The outputs, the prompts and the snapshots are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/codex-out/`.

- Round 1 read the page with sha256 `4fa2ff20877ac8c6c1cdecb27e3b12409f5656b89f5d54063ede8eddd6d12757` (finished 2026-12-11 22:32; prompt sha256 `2d3e6857d37850eda7809f9b3c33c60acb3d0592478d59f8c84aff8f3cbc49ab`).
- Round 2 read the page with sha256 `39b711c0720fe2bd0b32757b159875e2f1341c53420d7234a9031bef024fe6e0` (finished 2026-12-11 22:51; prompt sha256 `c6f1e355e9996fac82d0abf6b9c802e44f772479d7efd39285f9c7dd06ec5f7b`).
- Round 3 read the page with sha256 `0d1b4475507dea173106bbfffb0c1ce8734bdb5ddb440feec124bd73f7fef9f9` (finished 2026-12-11 23:02; prompt sha256 `ddeaef241eefad54479f31850abae4b5b296a2521abac79d0ba2bc0af761b246`).

Findings and dispositions:

- **Round 1: CHANGES REQUIRED.**
  1. BLOCKING. An atom is not restricted to a nucleus: it is an attractor with its basin, at a nucleus or elsewhere. *Disposition:* Applied.
  2. BLOCKING. The Hessian classification of critical points needs an existing, nondegenerate Hessian. *Disposition:* Applied.
  3. BLOCKING. Decay alone does not give the Poincare-Hopf relation; it needs a smooth density with finitely many nondegenerate critical points inside an enclosing sphere with inward gradient. *Disposition:* Applied.
  4. BLOCKING. The quantum-nuclei description confuses an input Gaussian weight with the resulting nuclear distribution; the joint density is the product of the weight and the unnormalized clamped electronic density, normalized once (the reviewer reproduced the module's joint normalization 3.0046616493887868 against the clamped norm 2.997258055528148 at the mean separation). *Disposition:* Applied, in the words of the reviewer (two sentences).
  5. BLOCKING. The spin convention of the contact energy is inconsistent: the displayed epsilon is the negative of the contact-energy expectation with the electron spin parallel to the proton moment. *Disposition:* Applied, in the words of the reviewer. The page's own interactive table labels the second quantity "aligned spins (moments opposed)", which agrees.
  6. BLOCKING. The swept-region contribution is signed (volume added minus volume removed). *Disposition:* Applied.
  7. ADVISORY. The multicomponent field is preserved by averaging the full joint density with its proton-exchanged copy, not by symmetrizing only the nuclear weight. *Disposition:* Applied, keeping the page's statement that the distribution of R is not symmetrized.
  8. ADVISORY. The Gaussian basin integrals contain exponential boundary terms as well as error functions. *Disposition:* Applied.
  9. ADVISORY. British spellings in the strings of the page scripts (normalisation, coloured, centre). *Disposition:* Not applied. The scripts are pinned by hash in PROVENANCE.txt; this is the list the realignment record already gives.
  10. ADVISORY. Some labels remain outside the prescribed terminology ("dividing surface"). *Disposition:* Applied to the one sentence in the HTML. The strings of the scripts and the accessibility text of the registered figure are left.
  11. ADVISORY. The accessible description of the registered figure claims a coordinate that is not drawn. *Disposition:* Not applied: the figure is registered by hash.
- **Round 2: CHANGES REQUIRED.**
  1. BLOCKING. Both current plots of the page script draw no streamlines at zero magnetic field although the spin part of the current is nonzero there (a defect of assets/page-sections.js). *Disposition:* Not applied. The script is pinned by hash in PROVENANCE.txt and is not part of this realignment; the defect is reported to the coordinator for the owner of the toy.
  2. BLOCKING. The explorer labels two nuclear points of the finite-c Slater pair "maximum (cusp)" with J0 = NaN and counts them (a defect of assets/page-explorer.js). *Disposition:* Not applied, for the same reason; reported.
  3. ADVISORY. The moving-surface diagnostic of the script is a sampled estimate with normals from the drawn curve (0.17578 against 0.17654). *Disposition:* Not applied: generated text of a pinned script; reported.
  4. ADVISORY. American spelling in the accessibility text and the generated content (centre, normalisation, coloured, Polarisation). *Disposition:* Not applied: the occurrences are in the pinned scripts and in the registered figure; the HTML text has none.
  5. ADVISORY. A comma joins two sentences in the revised paragraph on the exchange of the protons. *Disposition:* Applied (an error of the author's replacement of round 1).
- **Round 3: CHANGES REQUIRED.**
  1. BLOCKING. The counting statement of the density floor lacks the hypotheses of compactness of the region above the floor and of a regular value (a smooth positive integrable density without critical points and with contractible superlevel sets gives an alternating count of zero, not one). *Disposition:* Applied, in the words of the reviewer.
  2. BLOCKING. The moving-surface statistic of the script is labeled as the largest normal-gradient residual of the carried surface, but its normals are estimated from the drawn curve (0.17578 at t = 0.4 against 0.17654 from the analytic normal). *Disposition:* Not applied: the text is generated by a script that is pinned by hash in PROVENANCE.txt. Reported; the reviewer's replacement of the label is "largest sampled |n.grad J0| / |grad J0|, with n estimated from the drawn curve".
  3. BLOCKING. American spelling and terminology remain inconsistent in the accessible description of the registered figure ("two-centre", "dividing surface") and in rendered strings of page-core.js, page-sections.js and page-explorer.js ("centre x", "Polarisation coefficient", "normalisation", "centre of mass", "coloured by basin", "dividing surface"). *Disposition:* Not applied: the registered figure and the pinned scripts are not changed by this realignment. Reported with the reviewer's list of replacements.
  4. ADVISORY. The statement that for the two test states the arguments above show there are no other critical points exceeds the argument printed above it (the Gaussian argument excludes off-axis points only). *Disposition:* Applied, in the words of the reviewer. The banner of the section now says that two of its sentences were corrected afterwards.
  5. ADVISORY. The finite-speed Slater statement should name the two-center state: an isolated Slater function has a direction-independent limit at its nucleus. *Disposition:* Applied, in the words of the reviewer.

What the reviewer could not check in the last round (its own list, shortened):
- Numbers whose primary supporting material is absent: CODATA constants against their publications; historical review dates and results; private commit identities; compiler/build-history claims; the claimed identity of the density floor with the library default.
- Remaining generated numbers: every explorer configuration, derivative-error table, basin-map count, isosurface, timing result and slider position was not independently recomputed. Native/WebAssembly agreement establishes implementation parity, not independent numerical correctness.
- Citations: the primary Bader and Goli–Shahbazian texts are absent. Their substantive support could not be verified from full texts; the existing provenance tags appropriately limit their status.
- Links and interface: the research and ladder indexes are absent from this package. Browser rendering, interactive controls and cross-browser behavior were not exercised.

What the reviewer reports as checked in the last round (reported as given; the author did not verify it):
- Mathematics: independently re-derived the density/current formulas, Gaussian and Slater surfaces, moment integrals, contact-energy sign and prefactor, signed swept-region identity, electric-field shift, transport identity, harmonic widths and proton-exchange statement; qualifications are identified above.
- Numbers: all 471 digit-containing tokens match the old page; independent calculations agree with both states’ populations, moments and tiny changes, the electric-field result, moving crossings, magnetic-current samples and selected quantum densities; all 11,365 native/WebAssembly comparisons pass.
- Citations: all sixteen local anchors resolve; supplied asset targets exist; the linked spacetime page supports its description as an earlier moving-density test bed.
- Writing rules: XML-fragment parsing passes; no prohibited exclamation marks, backticks, bold MathML variants or AI names were found; remaining spelling and terminology defects are listed above.
- Message fit: the nuclear-rest-frame selector and non-nuclear attractors agree with the glossary and register; no action-based atom-selection claim appears; the toy’s physical limitations remain explicit.
