# Independent Review: `research-dmrg-qtaim` ("What is the connection of DMRG methods to atoms in molecules?")

- **Reviewer:** the Wolfram AI (gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author (Claude); not a human review. Codex and Gemini have not reviewed this version. This record was prepared by the agent that realigned the page.
- **Status:** in-review. Wolfram AI full review (2026-12-11): 2 round(s), final verdict PASS. Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers: PASS. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/research-dmrg-qtaim.html`, sha256 `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `1153eba3309250ef2f7cad3683c6fc6d71642c1aa33282561a074a9fae23ced8`.
- **Section:** the examples section ("Benchmarks and worked examples") (`site.json` section `climb`).

## What the realignment changed

- Section: the page is framed for the examples section ("Benchmarks and worked examples"); the eyebrow, the footer and the section link name it (`../ladder/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The lede is a neutral question; QTAIM becomes atoms in molecules throughout (figure labels included); the summary says the calculation is the DMRG run, the electron density is the selector field of this nonrelativistic setting and the atomic properties are integrals of the matrices over the basins.
- Section 11 names the electron-sector density Γ_e as the electron number density J⁰ of the selector postulate taken in the rest frame of the nuclei and ℒ_chem as a research target.
- Titles in the references are unquoted; "Block" in a caption becomes "The block entropy"; "Can basins help DMRG" becomes "Basins as input to DMRG"; spelling is American.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS (round 2).
- **Page read by the final round:** sha256 `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7`. The page was not changed after this round; its sha256 is the one this round read.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers:** PASS (1 read); page sha256 read `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7`. The findings and their dispositions are in the section below.
- **The reviewer could not check:** A rerun of the DMRG calculations (block2), PySCF or libqtaim; the citations marked [abstract] or [record] against their primary texts; the libqtaim runtime beyond the supplied logs.

### Round 1: FAIL (page sha256 `2f533b3fcef242e1685eeb8abb372a26adff2f7615e76e35fe76fe3261bbf51a`)

The reviewer re-derived the Schmidt decomposition and the entropy bound, the density with G and K and the relation K - G = -1/4 laplacian of rho, the regional Lagrangian, the delocalization sum rule, the mode splitting and the single-determinant entropy bound, and found them correct. It did not find the data file that the page names, so it checked none of the numbers; the blocking finding rests on a mistake about the package, and the round is repeated with the file at the path the page names.

- 1 [blocking] "The numbers behind the figures and tables are in ../assets/research-dmrg-qtaim/data.json." The file is not in the package, so no number on the page can be traced. Disposition: Rejected. The file was in the package, as data/data.json (it is in the reviewer's own list of inlined files, with sha256 408d6848...), and the prompt said so. The path differs from the page's link, and the reviewer did not match the two. Round 2 places the file at data/assets/research-dmrg-qtaim/data.json and says in the prompt that this is the file the page names. This round checked no number of the page, so it does not count toward a passing verdict.
- 2 [minor] The letter s names the orbital entropies s_i and s_ij and also the eigenvalues s_k of S(A) (and the probability s). Disposition: Applied. The eigenvalues of S(A), the mode weights and the probability in the inequality are now written with the Greek letter nu. The reviewer proposed lambda, which the page already uses for the localization index. Now s names only the orbital entropies. The change is in five equations, one sentence and the five labels of the splitting figure.
- 3 [minor] The sentence "Its square puts tr[D S(A) S(A)] where the count above has tr[D S(A)]" is misleading, because the expectation of the square of the compressed operator contains two-particle terms. Disposition: Applied in part. The sentence now reads "Its square has the self term tr[D S(A) S(A)] where the count above has tr[D S(A)]". It then says which term differs: the pair term has the same form in both, and only the self term changes (the product of two compressed one-body operators gives S(A) twice). The reviewer's reading, that the sentence equates the expectation of the square with tr[D S(A) S(A)], is not what it said, and the reviewer's rewrite is not used.
- 4 [minor] The caption "Library angular grids: (θ, φ) as listed." refers to grids that the page does not list. Disposition: Applied. The grids are listed in the column headings of the table. The caption now says that they are given there.
- 5 [minor] The tag statement in the references (abstract and record tags, no primary text read in full) means that the package cannot confirm that each citation supports the sentence that cites it; the reviewer proposed a vaguer wording. Disposition: Rejected. The tag statement is the page's own statement of provenance, as the project requires, and the proposed wording would hide which citations rest on abstracts. Checking the citations against their sources is the task of the Gemini recheck.

### Round 2: PASS (page sha256 `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7`)

The reviewer traced the numbers of the small-molecule tables, the H8 tables and the convergence numbers to data.json and the JSON and log files of the package, re-derived the Schmidt decomposition, the density and kinetic densities, the regional Lagrangian, the delocalization index, the mode splitting with the weights nu_k and the single-determinant entropy bound, and found no blocking problem; two minor findings repeated points of round 1.

- 1 [minor] The paragraph of section 5 on the square of the compressed operator is still ambiguous; the reviewer proposed a longer replacement that names the compressed operator O_A. Disposition: Rejected. The sentences are correct and say what differs: the square has the self term tr[D S(A) S(A)] where the exact count has tr[D S(A)], and the page uses the second. The proposed text would call the compressed-operator count "the second form above", which is the form that the page does not use, so it would reverse the page's meaning; it also adds a new operator symbol for one use.
- 2 [minor] The tag statement in the references should be replaced by a longer statement about the degree of checking. Disposition: Rejected. The statement on the page is the page's own provenance statement: it says what each tag means and that no primary text was read in full. The replacement says the same in more words. Checking the citations is the task of the Gemini recheck.

## Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers

- **Why:** the second read of these pages was planned for Gemini, after 2026-12-12 20:48 CST. On 2026-12-11 the maintainer decided that no review waits for Gemini or Codex, so the Wolfram AI made it. It was asked to check only the numbers and the citations, with the data files, the excerpts of the local primary texts that the author read, the text of the drawings and the record inlined.
- **Reads:** 1. **Final verdict:** PASS (read 1).
- **Page read by the final read:** sha256 `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7`. The page was not changed after this read.
- **The reviewer could not check:** The references against their primary texts and abstracts (the page tags them [abstract] or [record]); a rerun of block2, PySCF or libqtaim; behavior of the library beyond the supplied files.

### Read 1: PASS (page sha256 `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7`)

The reviewer traced every number of the tables, captions and figure labels (the library against own integration for LiH and H2, the H8 basin tables, the H2 and LiH dissociation tables, the bond-dimension convergence tables, the figure numbers) to data.json, lib_small.json and cps.json and found them consistent and correctly rounded; three minor findings concerned the statement on the library, the tag statement and the missing titles in some references.

- 1 [minor] "libqtaim 1.5.0 does not export these matrices" cannot be verified beyond the supplied files; the reviewer proposed "libqtaim 1.5.0 (as used here) does not export these matrices". Disposition: Rejected. The sentence is about the release, and it is accurate: for this read I searched the public header of release 1.5.0 (commit 6db4612), and the word overlap occurs there only in a comment on the primitive overlap that checks the orthonormality of the orbitals; no function returns atomic overlap matrices. The proposed parenthetical would say the same in more words.
- 2 [minor] The tag statement in the references should be followed by a sentence saying that claims that rely on the full text are supported only by a [read] tag with an excerpt. Disposition: Rejected. The statement is the page's own statement of provenance, and it already says that no primary text was read in full; the added sentence repeats it.
- 3 [minor] Some reference entries give no title (for example Barcza and others, Phys. Rev. A 83, 012508). Disposition: Rejected. Every entry gives its authors and its journal, volume, page and year, or its arXiv identifier, which identify the paper; the page names the papers it uses in its text. Adding titles to a reference list is outside a realignment.

## Spelling pass (2026-12-11, after the full review)

Spelling only, and no change. The page, its figure sources and its assets were scanned by script for British forms by pattern, not by word list: -ise, -isation, -isable and -isably, -yse, -our, -re, doubled l as in the past tense of label and model, -wards, ae and oe, and a list of other British words; the British and American aspell dictionaries were compared as well. The snapshot of this page had 5 distinct British forms, all converted by the realignment; the scan of the text of the committed page finds none (every hit is an American word such as the plural of coefficient). No quotation or title of a cited work was touched.

## Numbers

None added or removed. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- No earlier review record existed for this page.
- The references carry [abstract] and [record] tags only; the page says no primary text was read in full.
- The computed H₂, LiH and H₈ numbers rest on scripts and output in `build/handoff/research-dmrg-qtaim/` (untracked) and on `site/assets/research-dmrg-qtaim/data.json`; the DMRG scratch files are not supplied.
- The page says libqtaim 1.5.0 does not export the basin overlap matrices; that statement is about the 1.5.0 release and was not rechecked against the current library.

## Mechanical checks, on the committed bytes

- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 3 of 12 inline drawings differ from the snapshot's (labels, wording or spelling; the plotted data are unchanged).
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `site/assets/research-dmrg-qtaim/data.json` (in the repository); `build/handoff/research-dmrg-qtaim/` (not tracked by Git, without the `tmp_*` scratch folders): scripts, `chain_*.json`, `h2.json`, `lih.json`, `cps.json`, logs and the wavefunction files.
- Round 1 of the Wolfram AI review did not match the page's link `../assets/research-dmrg-qtaim/data.json` with the package's `data/data.json` and checked no number; round 2 carried the file at `data/assets/research-dmrg-qtaim/data.json`, and the scripts and logs as `.txt` copies (the review driver reads no `.py` or `.log` files).

## Not verified

The Wolfram AI reviewer worked from the inlined text only (no web, no programs, no Lean, no PySCF), so statements about files not inlined, sources that were not supplied and the citation details that it could not confirm remain unverified, in the full review and in the second read. Gemini and Codex have not reviewed this version. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
