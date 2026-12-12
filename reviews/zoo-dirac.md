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

## Geometry, density planes, contours and IAS review, 2026-12-10

**PASS.** This review covers the published catalogue inputs described above and the independently checked spatial display in the frozen release candidate. The scene index SHA-256 is `ed95a47841b3482fc738044636cbd44f6fc42a13fb5d30dc2c1ad2bfd5873e5d`. Its catalogue SHA-256 is `4f5ee0ad9b1c714a59dd9bdb86e394880c96fb81c9290775994d8c5c4fba6ae5`. The pre-existing WFX ZIP SHA-256 is `7800218a4e5191ddeefd85cff0b5dcfa43f7b0c6bc9af5d9699fbbfb08da002e`.

All 232 cases remain selectable. An independent coordinate audit traced 164 geometries to their sources. These comprise 53 coordinate lists matching the archived WFX centers exactly, 72 DIRAC molecule records, 28 XYZ-format records, and 11 XYZ excerpts in the documentation. The assigned sources, units, symmetry expansions, ghost centers and embedding charges were checked. The 68 other records disclose missing geometry. In particular, the chlorine XYZ example near the carbon command in case 114 cannot establish the latter's coordinates. The eight archived basin replays and 45 additional topology-only records retain separate statuses. The graphical and text inventories identify the 13 topology-only searches with warnings.

Each of the 53 WFX-bearing cases has three fixed, orthonormal sampled planes. Of the 159 planes, 150 use 33 × 33 nodes and nine use 81 × 81. The archive contains 47 distinct WFX inputs. For an occupation-weighted spinor expansion the density is the sum of the squared component moduli weighted by occupation. All 37 4C-DC case entries include large and small components. Fourteen X2C entries use their represented decoupled density, with no reconstructed picture-change plane. The two spin-free Dyall cases include their stored large and small components under the spin-free model. DIRAC distinguishes these Hamiltonians in its exporter and manual. [DIRAC Hamiltonians](https://www.diracprogram.org/doc/release-25/manual/hamiltonian.html) · [Dyall’s spin-free Hamiltonian](https://doi.org/10.1063/1.466508)

An independent contraction of the archived Gaussian spinors at 15 grid addresses per case reproduced O₂ 001, methane 012, X2C water 149 and Cm 182. Maximum absolute discrepancies were respectively 1.67 × 10⁻¹⁶, 1.11 × 10⁻¹⁶, 1.11 × 10⁻¹⁶ and 1.74 × 10⁻¹⁸ electrons/bohr³. The Cm check covered H- and I-shell primitives through WFX type 84. Its plane origin is the midpoint of the two recorded centers, including a zero-charge center. Analytic Gaussian overlaps gave 15.996028646734747 large-component and 0.003971353265255395 small-component electrons for O₂. The archived bond-point density and the central plane node agree with the independent spinor evaluation at 0.544539009882273 electrons/bohr³. [WFX Cartesian primitive ordering](https://www.aim.tkgristmill.com/wfxformat.html)

On an exact reflection plane of a differentiable reflection-invariant density, the normal derivative vanishes. The actual O₂ evidence is finite. Cases 001 and 210 alias the same WFX and each display a 3.5-bohr-radius midplane patch with 673 vertices and 1,296 faces. Its record contains 288 reflected density comparisons and 96 plane-gradient samples. An independent analytic gradient check at 13 face centroids found a largest absolute normal component of 1.47 × 10⁻¹⁶ electrons/bohr⁴. Only the u₂–u₃ section has this sampled density-reflection evidence. In that section the renderer draws the finite mesh footprint with 48 exterior edges. Each transverse section yields 28 segments totaling 7 bohr. The archive identifies nine single-attractor cases, 42 cases with pending IAS charts, and 179 without a WFX. These checks support a bounded sampled patch. Global interface coverage and unsampled basin ownership remain outside this review. [Bader’s zero-flux condition](https://academic.oup.com/book/53229/chapter-abstract/422009872)

All 164 data files listed in the release preview manifest matched their digests, including the 160 per-case details. The two copies of the plain-text inventory enumerate all 232 cases, link to 160 scene records and have SHA-256 `85e7ba2eb90c5e95f5d4dedc397993887b843b48bba0d8c7e2e587cb3adcc26d`. All local references on both editions resolved. Chromium verified mouse, touch and keyboard rotation, zoom and reset, signed embedding-center markers in cases 043 and 057, fixed-plane readouts, equal scales in bohr on both contour axes, correct nearest-node coordinates, and plane-specific reflection and IAS annotations. The graphical HTML SHA-256 is `2a995b9adf2d593b8a2151babd7c851104c906de83ae57a7083224797249c3d2`. The text HTML SHA-256 is `117cc08eedf4908423601b7fb5af9469f0a7d4922efbb9eab44ed2da22d1b563`. This review covers the integrated preview and excludes the separate experimental basin-flow pilot.

## Narrow-view layout review, 2026-12-10

**PASS.** Chromium independently checked O₂ case 001 and X2C water case 149 at 320, 360, 375, 390, and 414 CSS pixels. Page content stayed within the viewport. At 320, 375, and 390 CSS pixels, changing the contour plane, enabling a scalar plane, and using the readout also passed. Wide tables scroll within their own containers. The reviewed CSS SHA-256 is `c5cde0eb533fe4f0b3cc9f5ad7c418aa3472adac9ba3e0555a60b3716a3bccff`. The viewer scripts, the two page editions, and the reviewed case and scene data match the existing release.

## Case 012 archived methane replay supplement, 2026-12-10

**GO after separate artifact review.** Case 012 displays one archived PBE,
four-component Dirac–Coulomb analysis for the full density
`J0 = rho_L + rho_S`. The source is DIRAC's
`test/tutorial_projection_analysis/PBE.inp` and
`test/tutorial_projection_analysis/CH4.xyz`, cited at
`doc/tutorials/analysis/projection_analysis.rst:65`. Its WFX SHA-256
`5f46d1154ee1d68c25e0d8a424625db4edbc9400a050bcf06b41f5b0de772865`
matches the already published case-012 WFX and all three existing scalar
plane records. The planes are unchanged.

The separately audited replay uses QTAIM commit
`4c4f9666db6a08f724eaad8082577e28f31d08f1` and library SHA-256
`739cfb448cde68b419405bec29c877e871ba2e8230f86906ca525d5666214308`.
Its `result.json`, `aim.json`, and `aim.h5` SHA-256 values are respectively
`73c9a9426b08d64ec03db98f268074b2c50198483beb29569077f4e3dd4da990`,
`519e40edf9f98fbae648c5450685ff3f05ec5956987dd8634c78c2d28441a87a`, and
`f60933ba779a214f49795ea0713d103ce47e643bf2974656997f673c95a7fb25`.
The audit checked the WFX and replay links and all 25 HDF5 arrays. The
displayed supplemental JSON is pinned by SHA-256
`362185eba738ee62d950619b04c51be7f0eca3073fc4477bf11b730ab7226b97`.

The archived topology search returned five attractors and four bond critical
points, flags 0, Euler sum 1, and zero failed local tests. These are the
recorded search results, not an exhaustive topology certificate. Each of five
basin integrations has status 0, flags 0, and converged panels; there are no
non-nuclear or unconverged basins. The uncorrected population sum is
10.000005496762777 e against the recorded 10.000000000000005 e, giving raw
closure `+5.49676277117328e-6 e`; the raw sum of basin `L` is
`-8.511214799611366e-8 Ha`. The browser identifies this as an archived
supplement, not a recomputation with QTAIM 1.10.0. The source replay JSON,
manifest, and HDF5 file are not members of the frozen 1.10.0 ZIP. The case
has `pending_chart` IAS status and no IAS mesh is displayed.

Archived bond-path arrays begin at their recorded bond critical point. The
scene places direction arrows only when each stored half begins within
`1e-6 bohr` of that saddle; arrows follow the archived sample order outward.
The scene distinguishes these solid QTAIM path trajectories from dashed
source-listed geometry connectivity.

The O₂ case 001 view starts with its WFX-matched finite IAS mesh enabled and
selects the signed full-spatial-Laplacian map on `u1-u2` in the contour panel.
The `u2-u3` selector remains available for the matching sampled density
plane, IAS trace, and on-plane bond critical point. The mesh remains a finite
radius-3.5-bohr disk (673 vertices, 1,296 faces), not a complete closed
interatomic surface.

## Case 001 oxygen trajectories and Laplacian, 2026-12-10

**PASS.** The independent reviewer verified the frozen O₂ WFX, its scene
sidecar, and the C evaluator used for both supplemental calculations. The
WFX SHA-256 is `f3902e30b1ed79d87f4ef0302a173c1800e96c38b0cf2732b0fea9ccdfbefc5f`.
The C evaluator SHA-256 is `dbc0d34164e21c5b27890d8f64e4d7a7f47eb34746b3f505095442f9ce764f2e`
from QTAIM commit `275b589ff7a48deae17f99db9aee199f9345da85`. The public
JSON SHA-256 is `c5bdde3c51b606c83654d24d1fff350558afdbbaebaa58e5fe32bec4b02633df`.

The off-axis paths use the normalized spatial gradient of the full
four-component Dirac–Coulomb electron density. Three fixed-step RK4
curves start from explicit seeds, and their three partners follow by
midplane reflection. The path parameter is spatial arclength. The sampled
density increases along each curve. The independent expanded-WFX reader
agrees with the C density at the stored vertices within
`2.84e-13 e bohr^-3`. Independent gradient directions at sampled vertices
agree to a cosine above `0.9999999987`. Across the reflected pairs the
reviewer found a maximum direct-reader density difference of
`1.14e-13 e bohr^-3`. The curves illustrate the field along the selected
seeds. Their fixed step and finite endpoints delimit the plotted paths.
The atom-to-atom bond path and earlier IAS mesh retain their archived
provenance. The trajectory input JSON SHA-256 is
`fff0bb53b5df514f93972005db607a031a7abbb852f185deaaa5722e65066641`.

The `u1-u2` property map evaluates the full three-dimensional spatial
Laplacian of the same electron density, including the plane-normal
derivative, at all 6,561 nodes of the archived 81×81 plane. Units are
`e bohr^-5`. The C density agrees with the archived grid within
`8.53e-14 e bohr^-3`. The independent reviewer reproduced the direct-reader
central-difference checks at three grid nodes. Halving the step reduced
the errors by a factor of four at those nodes. The producer's finest
step was `0.000625 bohr` with maximum relative error `1.39e-6` at the
sampled checkpoints. The property input JSON SHA-256 is
`ae7ab00f4124d00b736ee3d4237fb7ff1a24630a607bfff65c7b44190344ee7c`.

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** "catalogue" became "catalog" (the meta description and four sentences), "source-labelled" became "source-labeled", and "archived QTAIM bond paths" became "archived AIM bond paths".
- Not changed: the page script (`dirac-zoo.js`) still shows "catalogue" and "unlabelled" in a few messages, and the pinned data files carry the same spelling; they are outside the page source. "Stock QTAIM" (the library) keeps its name.
- **sha256:** before this realignment `41e0c2fef3ee50ec6de8fd884cdedae563b4f280197a30b6495716089aec0c04`; after `2855d2004030086d881a54571e86d63c84ba4964cbfc06d3c51d3d9d1131e23b`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS, for sha256 `2855d2004030086d881a54571e86d63c84ba4964cbfc06d3c51d3d9d1131e23b`. The changes are names, spellings and the title suffix only; the agent confirmed that the diff changes no claim, number, equation, opening or framing, that names follow the standard, that the spelling is American, and that the page builds with 0 problems.

**Change after review (2026-12-12, maintainer: water is drawn with the oxygen on top):** the signs of a plane's axes
come from the symmetry analysis and carry no meaning. For water, the contour renderer (`site/assets/dirac-zoo-contours.js`)
now reverses the second axis of a plane, and shows its rows in reverse order, when the maximum of the lower half is more
than twice that of the upper half. That is the oxygen below the center line. The plot's note says so for those planes.
A Node check against the archived scenes found that the eight water molecular planes flip (cases 149 to 154, 246 and
248). Every sample keeps its value exactly and its position to 9e-16 bohr. No other molecule's plane changes. The
archived scene files are unchanged.
