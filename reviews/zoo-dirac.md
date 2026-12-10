# Scientific review of the DIRAC Zoo

Independent review passed on 2026-12-09.

This review covers the frozen catalogue of 232 examples and the eight
frozen case entries with stored AIM analyses, 001–007 and 210. The
53 WFX exports represent 47 distinct WFX files. Case 210 shares the WFX
of case 001. The archive reviewed here is 90,674,359 bytes, with SHA-256
7800218a4e5191ddeefd85cff0b5dcfa43f7b0c6bc9af5d9699fbbfb08da002e.

## Mathematics

For spinor components \(\psi_{ia}\) with occupations \(n_i\), the
molecular-frame electron number density is
\(\Gamma_e=J_e^0=\sum_{ia}n_i|\psi_{ia}|^2\). Splitting the component sum
gives \(\rho_L+\rho_S\). The scalar Laplacian identity is

\[
\nabla^2|\psi_{ia}|^2
 = 2|\nabla\psi_{ia}|^2
   +2\operatorname{Re}(\psi_{ia}^*\nabla^2\psi_{ia}).
\]

Thus the integrated quadratic forms with coefficients \(+1/2\) and
\(-1/2\) give \(L(\Omega)=K(\Omega)-G(\Omega)
=-\tfrac14\int_\Omega\nabla^2\Gamma_e\,d^3r\).
These are the basin forms defined in the article. Their values and
integration flags are preserved as computed. Critical point search and
basin quadrature have independent numerical statuses.

## Release data

CRC checks passed for all 458 ZIP members. The independent audit checked
the hashes of all 180 HDF5 arrays, 12 replay references and their WFX
links, and the 53 effective input decks. The stored data record the
DIRAC source-deck checkout revision and inputs and preserve the raw basin totals
and closures. The input inventory, the WFX export status, and the
availability of AIM results have distinct meanings. Cases 016, 018
and 019 remain pending in this snapshot, and case 008 has no WFX.
[DIRAC program paper](https://doi.org/10.1063/5.0004844)

The DIRAC source-deck checkout revision is
`30795b412d01f2124e6be82361aba434cc0e88d6` and the RFwB campaign
checkout was based on `145dc7e02a97074f2e8609bea1c3f0393b8ab8a2`.
The primary AIM manifests record QTAIM revision
`10dbd28b5f56d8e1cce2fde51dd37847607ee7d5` and library SHA-256
`e7c131370a455968d3aeced4d2e0214a1aee8d321d44007fee362ec7153b8f75`.

## External comparisons

Critic2 and Multiwfn were run on the six distinct WFX files that have
stored AIM results. Their native WFX readers evaluated the standard
scalar large-component density from these exports. For O₂, the bond
critical point is at the origin in both readers. Its independently
evaluated large-component density is \(0.544526352623288\)
e/bohr³. Adding the small component \(0.0000126572589847\)
e/bohr³ gives \(0.544539009882273\) e/bohr³, in agreement with
the archived full-spinor value. Both readers independently recovered
the origin critical point on a scalar WFX reconstructed from the full
spinor density. They reported \(0.5445390099\) e/bohr³ and
\(\nabla^2\Gamma_e=-1.091036948\) e/bohr⁵ at that point.
Multiwfn's raw basin populations on this density were
8.0000107271 and 8.0000102828 electrons. These checks apply to the
specified O₂ input and used grids. [Critic2 program paper](https://doi.org/10.1016/j.cpc.2013.10.026) · [Multiwfn program paper](https://doi.org/10.1002/jcc.22885)

The independent comparison record, including the input hashes and command
sequences, has SHA-256
`f54bc327013d7904b430b59f66305dba14354c15e4fae97826661e010c1c10a0`.

The default native searches do not report a midpoint bond critical point
for the two artificial X₂ cases. The displayed alternate AIM searches
use the full electron density and a density floor of \(10^{-288}\)
e/bohr³. The stored midpoint density of approximately
\(4.90378\times10^{-287}\) e/bohr³ is specific to that run.
The default scalar searches do not settle the topology at that floor.

## Site verification

The frozen preview passed the executable viewer checks and 194 local
link and anchor checks. The graphical and text editions preserve the
alternate X₂ search and the default integration flags. The ordinary
cache build and the build that stages the frozen ZIP both passed.
Their catalogues match the reviewed JSON and text byte for byte.
Both generated editions use the hosted download URL. The independent
production fixture check found all 174 local references across the four
Zoo and text entry pages.
