# Transferability across candidate selectors: protocol (not yet run)

*2026-12-12, from the maintainer's question "do the green fields virtually demand where we look for chemistry and
transferability, and does one do it better?", and his "yes" to running the comparison. Protocol for review before any run.
Context: First Principles page, section 9.1 (FP-36 to FP-38).*

## Question

For atoms and groups defined by different candidate selectors, how much do the properties of the same group vary from
one molecule to another? The green selectors give one partition (FP-36), so within them there is nothing to compare except the reading of descriptors.
The comparison is therefore between the green partition and the partitions of other candidates.

## Candidates, and how each is obtained

| Candidate | Tier | Tool | Role |
| --- | --- | --- | --- |
| $\rho$ | Green | `libqtaim` basins; checked against Multiwfn and critic2 | the reference partition |
| $f(\rho)$: $\rho^2$, $\sqrt\rho$, $\ln\rho$ | Green | the same gradient flow run on $f(\rho)$ (Multiwfn user function, or the library with the transformed field) | null control: the partition must agree with $\rho$'s to the integration tolerance; any difference is a numerical defect, not chemistry |
| ELF basins | Red | Multiwfn (installed) | different kind of domain (cores, lone pairs, synaptic basins); compared on basin populations, and on atoms assigned by the dominant core basin |
| $J^0$ in space ($\rho_u$ on a named slice) against the large-component density, the scalar density and the Gordon surface | Green; Red; Red; not scored | the project's DIRAC examples (`zoo/dirac`, the heavy-hydride study) | the relativistic comparison; already done for five hydrides in the site page, to be extended to the same groups across a series |
| $J^0$ in spacetime (worldtubes of the slice basins) | Yellow | the project's time-dependent examples (`h2p-driven`, `h2p-laser`, `h2p-sta`, `essay-qtaim-in-time`) | the time-dependent comparison: for a group, the time series of its population, volume and energy under the same drive, compared across molecules and across field strengths; transferability in time is how closely the series of the same group in different molecules follow each other; the moving-boundary balance residual (FP-40, FP-43) is reported with every run |
| $\rho_{\mathrm{prop}}$, $\Gamma_{\mathrm{MC}}$ | Red (open) | Dirac evaluators (not yet written; `concordance/admissible-selectors.md`) | after the evaluators exist |

## Measure

For a group $g$ (an atom, or a union of atoms such as a methyl) and a property $P$ (population, charge, atomic volume, atomic kinetic
energy, an IQA energy), over a family of molecules in which $g$ has the same chemical environment: the transferability spread
$\Delta_P(g)=\max-\min$ and the standard deviation of $P$. Report the spreads per selector in one table, with the number of
molecules. No threshold is fixed in advance; the table is the result. Additivity is checked on each partition (the sum over the atoms of a molecule equals the molecule's value).

## Data

The families already computed for the site: the straight-chain alkanes of `qa-alkane-methyls`, the molecules of `qa-functional-group`
(hydroxyl, carbonyl, methyl), and the heavy hydrides of `research-heavy-hydride-surfaces`. The input files and their provenance
are to be located from those pages before any run; nothing is recomputed unless a page's data is missing.

## Controls and failure modes

- The $f(\rho)$ null control must reproduce $\rho$'s populations to the library's tolerance.
- The ELF comparison must state its integration grid; Multiwfn and the library are different integrators, so the $\rho$ partition is computed with both and the difference is reported as the integration floor.
- A family that differs in the group's environment is not a transferability test; the environments are listed before the run.
- A result is a statement about the molecules computed. It is not a theorem, and FP-38 stays open until the table exists.

## Resources

One job at a time on each machine (AGENTS.md). Not started: the Omarchy machine is running a test configuration.
