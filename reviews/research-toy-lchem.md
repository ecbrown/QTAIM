# Review: research-toy-lchem (a toy electron density with exact atomic surfaces)

**Public edition status, 2026-12-08.** The page is withheld pending independent checks of the
published maps and numerical outputs, or a revision limited to individually checked results.
The review below remains the record for the claims and tested quantities within its scope.

**Realignment (2026-12-11, re-pinned 2026-12-12): the Wolfram AI's reads are done; the review by Codex is to follow, after
2026-12-18 22:23.** Codex (model gpt-6-astra, effort ultra) reviewed the toy's changes from `5004a72` to `ca9a063` and the checking tools
of the page on 2026-12-11 (`reviews/toy-followups-codex-2026-12-11.md`): CHANGES REQUIRED, 14 findings; ten, in the checking tools, were
fixed, one was partly accepted, and three, in the toy's source, are applied in `ceb34c0`. Its quota then ended, and its review of the
re-pinned page and of `ceb34c0` has not been made. The Wolfram AI (model gpt-5.4), which runs nothing, read the fixes and the re-pin
(`reviews/toy-followups-wlai-2026-12-11.md`, `reviews/toy-repin-ceb34c0-2026-12-12.md`) and gave PASS each time. No Gemini review is
recorded here. The page now runs the toy at commit `ceb34c0` of this repository, and no longer commit `5004a72`, which the verdict and
the lists below cover. `ceb34c0` is `ca9a063`, the toy's tip of 2026-12-11 (its development commit `08fe79e`), with three changes that
Codex proposed in its review of 2026-12-11 (`reviews/toy-followups-codex-2026-12-11.md`) and that the maintainer decided on
2026-12-12 to apply: (1) `toylc_eval` and `toylc_eval_jet` return `TOYLC_EINVAL` for a result that is infinite, where they
returned `TOYLC_OK` with it, and only a NaN was an error; (2) `toylc_build` no longer refuses a finite parameter for its size
where the model does not use it (the strain tensor of a rotation, the direction of a strain, the smoothing length of a
Gaussian, `vp_smooth` where no vector potential acts); (3) the note on the stack in `TOY_LC.md`. The module and the native
values were rebuilt with `dev/toyweb/build.sh` (clang 23.1.5; gcc 16.2.1, glibc 2.44), and are now:

- the module: 310958 bytes, sha256 `f6686abe32fb1f83500420b0208693e31f86320ae6b0e265563625642764dd4a`
  (at `ca9a063`: 309684 bytes, sha256 `7417436779307efb7c060ef2b04ce4b5949e94a2af844c9289aa20c55327fd19`; at `5004a72`:
  290487 bytes, sha256 `1dce7df84ada0dc4f4a7ab8a3e3cf96e2715b8ca4618a55450b2506afda04a9e`);
- the native values, `toylc-native.js`: sha256 `279cc1bd8d2ae6d8b23d3db42ac97fe0d8d83a401b3aca8e1333f0c0f79a866d`
  (at `ca9a063`: `8253a66ecd949d55d2e43fd780e8596dd854778d95f7d7cddadc9465be4d907e`; at `5004a72`:
  `30fd900fbb54473cfa1c6cd6118e0b89f7ddd0b3ea98720a8b5c6e1cf5cbed6c`). The values are those of `ca9a063`: the file differs
  from the earlier one in the line that names the commit, and nowhere else.

The toy differs between `5004a72` and `ceb34c0` in the same nine source files as `ca9a063` did (`toylc_build.c`,
`toylc_quadnorm.c`, `toylc_eval.c`, `toylc_drive.c`, `toylc_cps.c`, `toylc_nuclei.c`, `toylc_gsum.c`, `toylc.h`,
`toylc_internal.h`), among them new calls of `malloc`, and nine numbers of one native case differ in their last digits, by at
most 3.65e-15 relative.
`dev/toyweb/check.sh` runs the page and its agreement check in headless Chrome; with
Google Chrome 159.0.8154.58 it gives 11365 values in 46 cases, 0 outside their guard. In `page-check.js`, the page's
own code, which was not reviewed line by line, the agreement check now makes its view of the stack anew in each case
(the toy allocates, so the memory can grow and detach an older view), and the provenance row says that the source was
made public.

The article changed in four places and nowhere else: (1) the note at the top, "A test page", which named the commit the
page runs, now says that the reviews covered the toy up to `5004a72`, that the page runs `ceb34c0`, names the nine
files and the new calls of `malloc`, and says that the difference awaits review; (2) the last sentence of the Partly
reviewed paragraph under "The model" says the same; (3) the last item of the list under "What this toy is, and what it
is not", which said that the source is not yet public, now says that it was made public on 2026-12-11, where it is, and
that the commit numbers other than `ceb34c0` belong to development history that is not yet public (the review line of
that section says that its text was reviewed on 2026-12-05, so that item is text that was not reviewed); (4) under "This browser
against a native build", the sentence on the source of the module says that it was made public and in which folders it
is (the review line there, about the check of 2026-12-05, describes the module of that date and is unchanged). No claim
of a `Reviewed` or `Partly reviewed` line is changed. On 2026-12-12, when the page was re-pinned to `ceb34c0`, the commit
number in (1), (2) and (3) was changed from `ca9a063` to `ceb34c0`, and nothing else in the article. Until the full review,
the verdict and the lists below describe the page as reviewed at `5004a72`.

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

**Quick diff check of the first realignment: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.** When the quick check was made, the realignment of this page was mechanical (names, terms and spellings only; no claim, number, equation, opening or framing changed), so it got a quick check and not a full review. The page was then given a full review by the Wolfram AI and a review by Codex, recorded in the sections below; they led to corrections of claims, so this section describes the page as the quick check saw it. The agent was given only the old page, the new page, the word diff, the Writing and The site sections of AGENTS.md, the glossary and the standards table, and it confirmed four things: the diff changes no claim, number, equation, opening or framing; names follow the standard; spelling is American; the build log ends with 0 problems and the page parses as XML. The status is left for the coordinator to set at merge.

Changes: "QTAIM" became "AIM" in the title, the eyebrow, the h1, the heading "AIM in a few lines", one sentence, the reference line and the footer ("libqtaim" stays; the anchor id s-qtaim is unchanged); British spellings became American (center, centers, colored, licenses, localized, localization, modeled, modeling, normalized, normalization, polarizes, polarizabilities, symmetrized, Neighboring). Thirty hunks in all. When the quick check was made, the sections marked "Reviewed" contained only spelling and name changes since the review of 2026-12-05; the opening, every number, equation and citation were unchanged. The later corrections changed the text of some sections marked "Reviewed" or "Partly reviewed"; their banners now say that the text was corrected afterwards, after a further independent review (no date was added), and the statuses are left for the coordinator.

- **Author's self-checks:** the page parses as XML; the preview build reports 0 problems; comparison with the page at 56981f8: numeric tokens removed: none; numeric tokens added:   none; <svg> spans: identical (1); <script> spans: identical (6); <style> spans: identical (1); <code> spans: identical (0); <math> spans: identical (46); XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page (the copy the agent checked):** `55e21b729071e6c046e1aa2a0c12fadb11a2091274d264f35634456b136ebb0d`.
- **Not changed:** the registered figure research-toy-lchem-0 (aria-label and description still say "two-centre"); the page scripts under site/assets/research-toy-lchem still contain British spellings in interface strings: page-sections.js (6 lines: "centre", "normalisation", "coloured"), page-explorer.js (5 lines: "centre", "normalisation", "Polarisation") and page-core.js (1 line: "colours"); the scripts and the module are pinned by hash in PROVENANCE.txt, so they were reported and left. Codex found defects in the scripts and in the description of the registered figure; they are listed with their dispositions in its section below, for the owner of the toy.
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

**Rounds: 3. Final verdict: CHANGES REQUIRED.** The page changed after the last round, by the edits made in response to its findings; the final page has sha256 `b900a25499af88e38aa22b3b8ff533656c748aaab20e6b6f8654d299ff286a64`. Of the three blocking findings of round 3, one was applied to the page; the other two concern the pinned scripts of the page and the registered figure (the label of the moving-surface statistic of page-sections.js, and the spelling and terminology of the accessible text and of the strings of page-core.js, page-sections.js and page-explorer.js). They are reported to the coordinator for the owner of the toy. Codex did not read the page again after the edits. The status is left for the coordinator to set at merge.

The coordinator reported on 2026-12-11 that the Codex quota was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23), so the round that would have followed the third was not attempted. The edits made after round 3 were read by the Wolfram AI instead (model gpt-5.4); that read is the last section of this record.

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

## Read of the changes since the last Codex round (2026-12-11): Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize)

**Reads: 1. Final verdict: PASS.** The final read had the page with sha256 `b900a25499af88e38aa22b3b8ff533656c748aaab20e6b6f8654d299ff286a64` (the final page). The status is left for the coordinator to set at merge.

This verdict covers the edits made since round 3 and the rest of the page as the reader saw it. The reader was told not to raise again the findings of Codex that were left unapplied, and it did not. Codex's last verdict on this page was CHANGES REQUIRED; two of its three blocking findings (the label of the moving-surface statistic, and the spelling and terminology of the pinned scripts and of the registered figure) were not applied and stand as recorded in the section above.

The Codex round that would have followed round 3 could not run: the coordinator reported on 2026-12-11 that the quota of Codex was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23); the author did not attempt a further Codex round. The maintainer's rule is that no review waits, and the coordinator directed that every Codex review still owed go to the Wolfram AI review server, focused on what changed since the last reader. This is that read. Codex reviews that had finished stand as recorded in the section above.

The package held the page as it was then (large SVG blocks replaced by markers), the word diff of the page as Codex read it in round 3 against that page, the site rules, the glossary, the register of postulates, the determination theorem, the standards table and the text of the pages that this page links to. It held no earlier record, no AGENTS.md, no file that names the maintainer, no e-mail address and no path under a home directory (a scan for the maintainer's name and user name, for e-mail addresses and for home and scratch paths found none; the page and the linked pages name the authors whom they cite, as a scientific text must). The prompt asked for a focused read: the flagged items below (the edits since round 3, each with the finding that led to it) first and in depth, then the rest of the page. The model was gpt-5.4 for every read (the first choice; no fallback was needed). The outputs and the packages are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/` and `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai3/research-toy-lchem/`.

- Read 1 had the page with sha256 `b900a25499af88e38aa22b3b8ff533656c748aaab20e6b6f8654d299ff286a64` (finished 2026-12-11 23:26; model gpt-5.4; prompt sha256 `9f093268e999e0ae5b1a768839dd0f02a76a2dd1f8b5a0f4b53e371015552dde`; the page file of the package, sha256 `648ae489d92072e0235ae16da08540c858c6e2797dc07c23a25c9b582ada225d`).

Flagged items (the edits since round 3), with the reviewer's judgment of each in the final read:

1. The section "Critical points", the last paragraph before the critical-point table. Reason for the edit: The previous reader found that the earlier statement (every critical point of a smooth J0 at or above the floor is listed and none is degenerate) lacks compactness: the normalized density C exp[z - (e^(2z) + e^(-2z))(x^2 + y^2)] is smooth, positive and integrable, has no critical point and has contractible positive superlevel sets, so its alternating count is 0 while the Euler characteristic of its superlevel sets is 1. *Reviewer:* CORRECT. The counterexample works: for \(J_0=C\exp[z-(e^{2z}+e^{-2z})(x^2+y^2)]\), \(\partial_z\log J_0=1-2(e^{2z}-e^{-2z})(x^2+y^2)\) and \(\partial_x\log J_0,\partial_y\log J_0\) vanish only when \(x=y=0\), but then \(\partial_z\log J_0=1\), so there is no critical point; each superlevel set is \(\{z-(e^{2z}+e^{-2z})r^2\ge k\}\), a compact contractible body, so Euler characteristic 1 with alternating count 0.
2. The section "What is exact, what is numerical, and what is missing", the list item "Numerical". Reason for the edit: The previous reader found that the earlier statement (for the two test states the arguments above show there are no others) exceeds the argument printed above it: the Gaussian argument excludes off-axis critical points only. *Reviewer:* CORRECT. In “The interatomic surface is known exactly”, the Gaussian derivation proves all critical points lie on the axis, and the Slater derivation proves that away from the nuclei there is only one differentiable critical point between them, with the two nuclear cusps added separately; the new wording limits the completeness claim to exactly that.
3. The same section, the list item on the finite speed of light. Reason for the edit: The previous reader found that the direction-dependent limit occurs for this pair; an isolated Slater function gives a density proportional to exp(-2 zeta r)(1 + kappa zeta^2), whose limit is direction independent. *Reviewer:* CORRECT. For the two-center Slater pair at finite \(c\), the small component near nucleus A contains a term proportional to \(w_B e^{-\zeta R}\,\sigma\!\cdot\!\hat{\mathbf r}_A/(2c)\), whose squared magnitude tends to a direction-dependent quantity because \(\hat{\mathbf r}_A\) depends on the approach direction, while the large component tends to a constant.
4. The banner of that section. Reason for the edit: The text under the banner changed after the review it reports; the banner now says so (no new date). *Reviewer:* CORRECT. The diff shows exactly two changed sentences in that section after the recorded review: the “Numerical” item and the finite-speed-of-light item. The banner now says “two of its sentences were corrected afterwards,” which matches.

Not changed, listed to the reviewer for information:
- The label of the moving-surface statistic, the spelling and terminology of the accessible description of the registered figure ("two-centre", "dividing surface"), and the strings of the scripts page-core.js, page-sections.js and page-explorer.js ("centre", "Polarisation", "normalisation", "coloured by basin", "dividing surface") are not changed: the registered figure and the scripts are pinned by hash.

Findings and dispositions:

- **Read 1: PASS.**
  1. ADVISORY. The Poincaré–Hopf sentence ("For a smooth density with finitely many nondegenerate critical points, all inside an enclosing sphere on which the gradient points inward, ...") could say "isolated smooth density", to agree with the framing of the glossary; the reviewer raised it as background, not as a defect. *Disposition:* Not applied. The hypotheses of the sentence are those that the first Codex round required (finitely many nondegenerate critical points inside an enclosing sphere with inward gradient), and "isolated" would add nothing to them.

What the reviewer could not check in the final read (its own list, shortened): it cannot open links or run commands, and it checks numbers only against the data in the package.
- The live values, tables, maps, plots, and all numbers computed in browser widgets (for example the floor value read from the module, critical-point lists, agreement-check guards, CODATA constants as actually embedded, and the finite-speed-of-light cusp display) could not be checked because the pa...
- The claims about commit-specific independent reviews and byte-for-byte rebuilds of the WebAssembly module could not be checked because they require source, build artifacts, or command execution not included here.
- The links to `../assets/research-toy-lchem/PROVENANCE.txt` and `../assets/research-toy-lchem/licenses/NOTICE.txt` could not be checked because those files are not in the package.
- The section-index links `../research/` and `../ladder/` could not be checked as pages because `linked/INDEX.txt` says they are generated section indexes and are not part of the package.
- The external source records marked `[record]` or `[secondhand]` could not be opened from the package.

The reviewer's own account of what it checked in the final read (reported as given; the author did not verify it):
- Mathematics: Re-derived the flagged counterexample, the compact-superlevel Euler-characteristic condition, the Gaussian exclusion of off-axis critical points, the Slater completeness claim for differentiable critical points plus cusps, and the direction-dependent finite-\(c\) Slater nuclea...
- Numbers: Confirmed from `diff-since-reader.txt` that these edits added or changed no numerical values.
- Citations: Checked the only linked page touched by the flagged material (`../research-toy-spacetime/`) as far as provided; no anchor issue arises in the changed text, and no changed sentence depends on an unsupported internal citation.
- Writing rules: The changed sentences use plain scientific prose, American English, and the site’s terminology; no markup-rule breach appears in the changed text.
- Message fit: The changed text stays within the stated message and register: it does not claim uncertified critical-point completeness beyond the printed derivations, and it does not overclaim what the selector or action determines.

Run of the final read: Run 2026-12-11T23:26:32 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 21 s.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader:** an AI reviewer (gpt-5.4 through Wolfram AI Access, `LLMSynthesize`, run on the maintainer's review server), a different model family from the author's; not a human. Round 1 is a full read of the page as committed; round 2 is a focused read of the changes made after round 1. In both packages the script letters of the mathematics were shown as plain letters (the normalization 𝒩 as N); no finding and no change depends on them.
- **Package of round 1:** the page as text, the TikZ source of its registered figure, the provenance file of its module, the record of the re-pin of the toy to commit ceb34c0 (2026-12-12), the page script `page-core.js` as text, the rules (writing, site, notation, proof status), the list of the 67 statements that may be called proved in Lean, and the register of postulates. Package of round 2: the page as text, the changes, the notes on round 1, the rules, the constants of the toy with the NIST values and a check of ε, and the places of the commits named on the page in the history of the repository.
- **Round 1** (page sha256 `fafb5a6130597b4c685f8e815e9982a83cdca37157b85e62b4644d149db9f6dd`; verdict CHANGES REQUIRED, 3 blocking and 1 minor finding). Re-derived and correct: the zero-flux condition and the basin populations, the Gaussian-pair formulas and the exact plane, the Slater sheet and its zero flux, the radial Gaussian integrals, the completion of the square for the electric field, the Jacobian transport of the moving density, the multicomponent field. Findings:
  - Finding 1 (blocking): the constants of the toy (speed of light of the library, CODATA 2018; masses, proton moment and g factor, CODATA 2022) have no source in the package. **Disposition:** the sentence stays, because it is true: the header of the toy and `include/QTAIM.h` carry the values, and they equal the NIST values digit for digit. The page now names `QTAIM_C_AU` in `include/QTAIM.h` and the header `dev/toylc/toylc.h`.
  - Finding 2 (blocking): "the commit numbers other than ceb34c0 refer to development history that is not yet public" is unsupported. **Disposition:** the sentence stays. The history of the repository shows that only ceb34c0 is contained in a branch of origin; the four older commits are in local branches and in branches of one other remote; `dev/toylc` entered the main line at ca9a063 by path, without that history.
  - Finding 3 (blocking): the size of ε "borrowed from the Fermi contact interaction" has no checked source. **Disposition:** the page now derives it (contact term, moments, 1s density at the proton). The preparer's check with 30-digit arithmetic reproduces the displayed formula, the expectation of the contact term, and the value recorded in the toy's documentation, −5.406063561244e-08, to all digits. The replacement proposed by the read, which removes the origin, was not applied.
  - Finding 4 (minor): the caption and the registered figure text. **Disposition:** not applied; the figure and its accessible description ("two-centre", "dividing surface") are a registry item (`site/figures/research-toy-lchem/`), not edited.
- **Round 2** (page sha256 `fcfa1b2e125952d44822811c09ef6a16f9bf7c5c47c4823f8ed71de49eb7dd92`; verdict PASS, no finding). The reader found both changes correct (the locators agree with the NIST values and the years named; the contact energy derived from the new sentences is the negative of ε, with the sign of the stated configuration) and ruled that the rejections of findings 2 and 4 stand. Asked whether any sentence of the page claims more than the package supports, given the open points below, it answered no.
- **Not checked by the reader:** the maps, isosurfaces, streamlines, critical-point lists, traced surfaces, explorer values, timing tables and the agreement of the native and WebAssembly builds (these need execution); the scripts other than `page-core.js`; the links and the licence file; the literature beyond its bibliographic data. Bibliographic check by the preparer, outside the reader: Goli and Shahbazian, Theor. Chem. Acc. 129, 235-245 (2011), "Atoms in molecules: beyond Born-Oppenheimer paradigm", is confirmed by the reference list of a later article; the page cites it second-hand.
- **Open and not applied** (findings of the Codex review of 2026-12-11, section above; in scripts pinned by hash or in the registry, not in the text of the page): the page script draws no streamlines at zero magnetic field; the explorer counts two points with J0 = NaN as maxima; the label of the moving-surface statistic; British spelling and "dividing surface" in strings of the scripts and in the accessible text of the registered figure.
- **For the maintainer:** (1) the page says twice, in the note at its top and in the section on the model, that the difference of nine source files between commits 5004a72 and ceb34c0 awaits review. The text is unchanged and still true; this read did not review that difference (earlier reads of the toy's changes are in `reviews/toy-followups-codex-2026-12-11.md` and `reviews/toy-repin-ceb34c0-2026-12-12.md`). (2) The sentence "its source was made public on 2026-12-11 by the maintainer's decision" (the page and `PROVENANCE.txt`) is true of the decision. The first push of `dev/toylc` to origin was on 2026-12-12 at 03:07, with the commit of the site build; ca9a063 of 2026-12-11 had imported it by path.
- **Status:** left in review: the page states that the difference of nine source files awaits review, and a passed page must not say so; the findings of the Codex review of 2026-12-11 in the pinned scripts and the registered figure text are unapplied; and the maps and numerical outputs of the live page have had no independent check. The read of the text of the page passes.
