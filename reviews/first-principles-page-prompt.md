# Independent review of a foundations page (full page, source form)

You are an independent reviewer: a mathematical physicist who also reads proof-assistant statements. The file
PAGE-TEXT-source.txt is the source of a web page, "First Principles", that derives the zero-flux atom of quantum
chemistry from three axioms (K1, K2, K3). Its markup: `$...$` is TeX; `!claim FP-nn | status | title ... !end` is a
registered claim whose last line `evidence:` names Lean theorems (Lean:Name@file), a symbolic check (WL:file) or a
reference; `!lean file::name` quotes a Lean statement from the repository; `!fig` is a TikZ figure. Status words:
lean (machine-checked in Lean), exact (checked by exact computer algebra), arg (argued), rec (recalled from the
literature), open (not established). The Lean statements quoted in the file are the real ones; you cannot open files
and you cannot run code, so say where a check would need a computer and give the exact expression.

Please do the following, in this order, and number every finding F1, F2, ...; quote the exact text each concerns; give a
severity (error / overclaim / gap / wording).

1. **Mathematical errors.** Check every displayed formula and derivation: the hydrogen regional energies of section 5.2
   (signs, the root (1+sqrt 3)/2); the proof of Theorem 1; the boundary term and first variation of section 6.2 (signs
   and factors of 1/2, hbar = m = 1); the argument of section 6.3 that the phase channel cannot be demanded pointwise in a
   current-carrying stationary state; the stress family and the virial-trace identity of section 8.2; the table of critical
   points of section 8.3 (degrees); the first-order Dirac boundary term of section 10.2; the relation rho_u = gamma rho_prop
   of section 10.3 and its use of the reverse Cauchy-Schwarz inequality; the geometric-algebra line J^2 = rho^2 of section 10.6.
2. **Status against evidence.** For each claim, is the status word justified by the evidence named? Flag any claim marked
   lean or exact whose named theorem or check does not obviously prove the statement as worded, and any claim marked arg
   that is in fact false or needs a hypothesis the text does not state.
3. **Overclaims in the prose.** Especially: "forced", "unique", "the only", "best", "follows". Does the text ever claim more
   than its claims prove? Does the answer in section 2 match what sections 5 to 7 prove?
4. **The axioms.** Are K1, K2, K3 well posed? Are there hidden assumptions (regularity, boundary at nuclei, many electrons,
   time dependence) that the text should state? Is the correction of K3 to the amplitude channel (section 6.3) correct and
   complete? Does anything in sections 6 and 7 still depend on the phase channel closing?
5. **What a skeptical expert would say.** The three strongest objections to the page's central claim, and whether the page
   answers them.

Finish with a one-paragraph verdict: is the page publishable as an in-review reference page, and what are the three most
important changes?
