<!-- The clause table of the SCF verifier against the staged Python tool, as the review of round 4 read it (a hand edit of the author
closed the last gap, G10, after the table of fork B was written). -->

# Clause parity: staged Python SCF verifier and the Wolfram SCF verifier

The Python tool has no verdict classes: it verifies, or raises VerificationError with a message. The Wolfram classes NOT-RUN, UNSUPPORTED and FAIL are an addition, so what is compared is the decision to accept or refuse, and the message.

Compared: the staged tool (dev tool plus the typed KS-PBE hunk) and `QTAIMDiracSCF.wl` with `VerifyDiracSCFReference.wls` at d8bc8a5; the packer half is not compared. `=`: character for character the Python message; `!=`: not. Tests: cases of `TestQTAIMDiracSCF.wls` and the label of the assertion (R refusals, K kspbe, T typing, U unfold, V verify, W wfxreader, C ckreader).

|#|Python condition and message|Wolfram clause|Class, text|Test|Note|
|-|-|-|-|-|-|
|1|argparse usage error: exit 2; CLI: `verification failed: <message>`, exit 2; `verified <kind>: <output>`|(script)|-|none|by hand: no arguments, exit 1; X2C case, exit 2, ... [UNSUPPORTED] (D1)|
|2|file absent: OSError text of resolve(strict)|input_files_present|NOT-RUN !=|R: missing WFX|`cannot read <paths>` (G4)|
|3|output given, no capture result: KS-PBE verification requires a fresh capture result|capture_binding|FAIL =|K: no capture result for a typed reference||
|4|{checkpoint, WFX} digest differs from the requested exact source digest|source_digests|FAIL =|R: checkpoint digest; WFX digest||
|5|cannot read UTF-8 WFX {path}; at typing: cannot read UTF-8 native DIRAC output {path}|input_files_readable|NOT-RUN =|W: a WFX with a byte FF; C: native output with a byte FF|a valid U+FFFD and CRLF pass (W)|
|6|tag not found once (Title last): `WFX requires exactly one <{name}> block`|wfx_container|FAIL =|R: a block twice; W: a tag in lower case|stricter (G1)|
|7|unsupported Hamiltonian/picture {value!r}; requires native 4C-DC; unsupported Kramers mode {mode!r}; requires KR|wfx_hamiltonian; wfx_kramers_mode|UNSUPPORTED =|R: X2C file; Kramers mode|G6|
|8|WFX numeric block contains an invalid value; ... a non-finite value|wfx_container|FAIL !=|W: numeric block with text; integer block with a real|`... an invalid or non-finite value (<tag>)` (G2)|
|9|`WFX <{name}> must contain one integer`|wfx_container|FAIL =|W: one integer expected||
|10|WFX nuclear or electron counts are inconsistent; WFX electron count disagrees with nuclear charge and net charge|wfx_nuclei|FAIL =|W: atomic numbers and nuclei differ; R: electron count against the charges|G2|
|11|WFX large/small primitive arrays have inconsistent sizes|wfx_primitives|FAIL =|W: primitive count||
|12|WFX has no Kramers-pair coefficient records|wfx_pairs|FAIL =|W: no pair records|G1|
|13|pair {i}: WFX Kramers pair {i} has an invalid header; ... has invalid energy or occupation; ... lacks a large or small quaternion block; ... quaternion dimensions are invalid|wfx_pairs|FAIL =|W: pair header; pair energy; pair without a large block|G1, G2|
|14|WFX Kramers pair {i} has invalid ordinal or occupation|wfx_pairs|FAIL =|R: occupation out of range||
|15|SCF WFX requires exactly one ensemble metadata row; ... ensemble row is incomplete; ... row has invalid weight or energy; ... ensemble must contain one finite unit-weight state|wfx_ensemble|FAIL =|W: ensemble with two rows; ensemble weight 0.5||
|16|SCF WFX container must be ordinal 1 / CI_UNRELAXED; WFX contains a selected correlated spinor state, not a plain SCF reference|wfx_container|FAIL =|R: container kind; a correlated state|G1|
|17|basis helper: cannot load basis helper {path}; cannot import ...; basis helper lacks the native C1 unfolding functions|none|-|none|no helper argument (D4)|
|18|checkpoint lacks /result/wavefunctions/scf/mobasis|checkpoint_scf_mobasis|UNSUPPORTED =|R: no MO basis|G9|
|19|checkpoint does not have successful DIRAC execution status|checkpoint_execution_status|FAIL =|R: execution status||
|20|unsupported X2C picture-change {data, MO basis}|checkpoint_no_x2c|UNSUPPORTED =|R: X2C picture change; X2C MO basis||
|21|checkpoint lacks embedded DIRAC input and molecule|embedded_input|UNSUPPORTED =|R: no embedded input|input dataset only|
|22|input or molecule present but unreadable: cannot read input or molecule source|input_files_readable|NOT-RUN =|C: supplied input with a byte FF; supplied molecule with a byte FF||
|23|embedded input {name} must be a vector; not UTF-8: UnicodeDecodeError|embedded_input|UNSUPPORTED =|C: embedded input as one string; embedded input as a table|not UTF-8: own text (C: embedded input with a byte FF)|
|24|supplied input does not match embedded checkpoint input; supplied molecule does not match embedded checkpoint molecule|embedded_input|FAIL =|R: supplied input differs; C: supplied molecule differs|splitlines separators pass (C: the lines of the input ...); `trimRight` removes what `str.rstrip()` removes (the characters whose isspace() is true: \x1c to \x1f, \x85, \xa0, \u2000 to \u200a, \u2028, \u2029, \u3000, the ASCII ones), tested by C: the lines of the input end in \x1f, \xa0 and \u3000 (a copy with the ASCII-only `trimRight` fails it) and C: a trailing x is a difference|
|25|multiple .DFT directives are unsupported; only an exact .DFT PBE functional is supported (two words on the line or on the next); .DFT directive lacks a functional|reference_type|UNSUPPORTED =|T: two directives; two words on the directive line; no functional||
|26|unsupported DIRAC DFT functional {functional!r}; only PBE is supported|reference_type|UNSUPPORTED =|T: B3LYP is refused with its name|G6|
|27|output without .DFT: --ks-pbe-native-output requires an explicit .DFT PBE input|reference_type|UNSUPPORTED =|R: a native output for a plain deck||
|28|.DFT without output: explicit DFT input requires --ks-pbe-native-output; generic SCF identity is unsupported|reference_type|UNSUPPORTED =|R: .DFT without a native output||
|29|native output must identify exactly one Kohn-Sham PBE calculation; native output must report exactly one {PBEx, PBEC} component weight|reference_type|FAIL =|T: another functional; no PBEx; two PBEC||
|30|native output has invalid {c} weight; native output total energy is invalid; ... is non-finite|reference_type|FAIL =|T: a weight that overflows; an energy that overflows|first two unreachable (G7)|
|31|weight farther than 5e-6 from 1: native output {c} weight is not exactly unit PBE|reference_type|FAIL =|T: a weight of 0.5||
|32|native output must contain exactly one total energy|reference_type|FAIL =|T: no energy||
|33|native SCF mobasis lacks {key}; native SCF symmetry count is invalid|native_mobasis|UNSUPPORTED =|R: MO basis without a dataset; C: n_fsym absent; n_fsym zero|unreadable dataset: row 51|
|34|unsupported large/small C1 basis group layout|native_basis_groups|UNSUPPORTED =|C: layout of the groups|G9|
|35|unsupported native SCF C1 coefficient dimensions; unsupported native C1 component count {n}; expected quaternion 4; native C1 occupation/energy/map lengths disagree|native_orbitals|UNSUPPORTED =|R: no electronic orbitals; C: component count 1; occupations as a table|shapes are compared|
|36|native SCF occupations or eigenvalues are invalid; native mo_index_C1 is not a 1-based permutation; native shell_id_C1 positronic mask disagrees with n_po|native_orbitals|FAIL =|R: occupation above 1; map not a permutation; positronic count too small|NaN: row 51|
|37|native and WFX Kramers-pair counts differ|native_orbitals|FAIL =|C: two electronic pairs||
|38|unsupported {large, small} basis angular momentum|native_basis_groups|UNSUPPORTED =|C: angular momentum 8||
|39|geometry size not a multiple of 3: numpy ValueError (cannot reshape array of size {n} into shape (3))|native_geometry|FAIL !=|C: geometry of 4 numbers|checkpoint molecule geometry length is not a multiple of 3|
|40|checkpoint molecule geometry and charges disagree|native_geometry|FAIL =|C: two charges for one atom||
|41|unsupported geometry/basis-center alignment|native_geometry|UNSUPPORTED =|R: geometry not at a center||
|42|unfolding: ValueError Checkpoint shell {n} in {group} has no exact WFX centre.; ... an invalid exponent.; Shell angular momentum l={l} ...; RuntimeError (uncaught) Generated AO count {a} != ...|native_unfold|FAIL !=|U: a center that is not exactly an atom|`cannot unfold the {large, small} basis: <tag>` (G5)|
|43|native and WFX primitive counts differ; WFX {label} primitive {centers, types} differ from the checkpoint basis; WFX {label} exponents differ from the checkpoint basis|basis_matches_wfx|FAIL =|C: three large primitives in the WFX; primitive types of the WFX; R: WFX primitive exponents|large only|
|44|native and WFX {atomic numbers, nuclear coordinates} differ; WFX electron count does not match native nuclear charges/net charge|native_geometry|FAIL =|R: atomic number; WFX coordinates; C: native charge off by 1e-7||
|45|WFX ensemble energy differs from the native SCF energy; native output total energy differs from the checkpoint SCF energy|native_energy|FAIL =|R: ensemble energy; K: output energy|G9|
|46|native Kramers occupations do not sum to the WFX electron count|native_orbitals|FAIL =|R: occupations do not sum to the electron count||
|47|WFX pair occupations differ from native SCF occupations; WFX pair eigenvalues differ from native SCF eigenvalues|pair_occupations; pair_eigenvalues|FAIL =|R: pair occupation; pair energy|atol 1e-13, rtol 1e-13; atol 1e-10, rtol 1e-12|
|48|WFX large/small primitive 1-RDMs differ from the native checkpoint|primitive_1rdm|FAIL =|R: perturbed large coefficient|relative Frobenius 1e-12|
|49|Kramers phase-gauge regression changed the one-particle density|phase_gauge|FAIL =|none|fixed phases (D2); no input makes it|
|50|native and WFX total density differ at deterministic probes|density_probes|FAIL =|C: density differs at the probes, 1-RDMs agree|fixed probes (D2); atol 2e-10, rtol 2e-11|
|51|NaN in the native coefficients: passes (NaN comparisons are false)|native_mobasis|UNSUPPORTED|C: a NaN in the native coefficients|native SCF mobasis dataset orbitals_C1 cannot be read (G3)|
|52|internal asserts: array shape mismatch; matrix shape mismatch; three more (quaternion, phase-gauge and primitive shapes)|state_check_ran|FAIL !=|none|Wolfram: `the SCF check returned <Failure>`; not reached|
|53|capture result unreadable: cannot read capture result {path}|capture_binding|FAIL =|C: unreadable capture result; a capture result with non-ASCII text|Python reads it last; absent: row 2|
|54|native output is not the sole digest-bound captured output|capture_binding|FAIL =|K: output digest in the capture||
|55|{checkpoint, WFX} digest does not match its capture result|capture_binding|FAIL =|R: capture result for another checkpoint; for another WFX||
|56|no Python counterpart|native_wolfram_agrees_with_c; verifier_files_present|FAIL; NOT-RUN|V: the native Wolfram check agrees with libqtaim; C: verifier script that is not there|text of its own (D3)|
|57|receipt verifier (script name, digest), sources.basis_helper (helper path, digest); receipt checks: same keys and definitions; paths by Path.resolve; capture_result.native_output null in plain receipts|(receipt)|-|V: the verifier record names the script and the packages; sources and checks keys|D4; values D2; G8; key omitted D5|
|58|receipt identity: reference kind (AOC kinds); typed receipt v3, verifier v2, method, native_output, two checks|(receipt)|-|V: average of configuration; K: schema v3, verifier v2, claim scope||

## Deliberate differences

- D1 Every refusal has a class and a `clauses` record; the CLI line ends in `[<VERDICT>]`. Python exits 2 for the exceptions its `main` catches, 1 with a traceback for others.
- D2 Fixed probes and phases: Python's 4 offsets per atom and 3 midpoint points stay; its 64 random points (seed 20261211) become the first 64 of a Kronecker sequence in the same box, its random phases (seed 20261210) phi_k = pi (2 frac(k (sqrt 5 - 1)/2) - 1). The probe count is the same.
- D3 Rows 47 to 50 come from libqtaim's `qtaim_state_check_scf` and its native Wolfram twin, which must agree (the floors are in the package), not from numpy; the bounds are Python's.
- D4 No helper: the unfolding is the package (`sources.basis_helper`); `verifier` is script + package + readers (digest of their bytes concatenated).
- D5 Plain receipts omit `sources.capture_result.native_output` (staged tool: null) and add `qtaim_wolfram`.

## Stricter in Wolfram, kept on purpose

These refuse text that no DIRAC run writes, so no valid file is refused; each has a test.

- G1 Tags: exact case, no space before `>`, one opening and one closing tag; Python ignores case and spaces and pairs non-greedily (accepts `<Title>a<Title>b</Title>`). Likewise pair, quaternion, RDM tags.
- G2 Numbers: Python takes `nan`, `inf` and `1_0`; Wolfram refuses any character but digits, signs, point, E, e, D, d. A size that is not a multiple of 3 or 4 gives numpy text in Python. Row 8 differs always; rows 10 and 13 for such sizes.
- G3 NaN in a native dataset: Python passes it (NaN compares false in its 1-RDM and density tests); Wolfram's HDF5 import fails, so the dataset is refused as unreadable (row 51); in the occupations or eigenvalues Python refuses with its invalid-values text, Wolfram says the dataset cannot be read.

## Other differences

- G4 Wolfram checks first that all files exist (NOT-RUN, own text); Python gives the OS error and reads the capture result last.
- G5 Unfolding texts differ (row 42). G6 `!r` escapes quotes and non-printables; Wolfram adds plain quotes. G7 Overflowing tokens (1e999): inf in Python, `invalid` texts (row 30) in Wolfram.
- G8 Receipt paths: Python resolves links (equal for the archived cases).
- G9 Missing datasets (energy, basis groups): KeyError in Python, UNSUPPORTED in Wolfram; a group without datasets: Python goes on, Wolfram calls it absent.
- Rows with Test `none` are made by no case: 1, 17, 49, 52. Row 49 cannot be made: a phase rotation leaves D unchanged.

## Typed Kohn-Sham PBE logic

Rows 3, 25 to 32, 45, 54, 58 run only on synthetic fixtures (T: strings; K: one-atom fixtures); no real DIRAC output has met the parser. d1a8a477 (`.DFT` B3LYP), the one archived `.DFT` input, is refused by the staged tool and by Wolfram with the text of row 26; the unpatched tool accepted it.
