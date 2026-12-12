# State

Live status: read it first, update it last, keep it under 100 lines; earlier handoffs in [HANDOFF.md](HANDOFF.md).

*Updated 2026-12-12.*

## Released

AIM 1.11.0 on 2026-12-12: annotated, signed tag `v1.11.0` at `b2e30b8` ("Build the reviewed AIM 1.11.0 website"),
`master` and `dev-1.11.0` pushed to GitHub, Gitea and GitLab; staged data and site uploaded (`tools/upload.py --go`,
0 problems). Release notes: [RELEASE_1_11.md](RELEASE_1_11.md). Final validation on the release tree: CTest 201 of
201 (including the Wolfram calling and native tests), then after item 3's merge the quick suite 164 of 164 and the 28
state, SCF, cartoon and bridge tests. Lean: 67 headlines approved and recorded, 2678 theorems, no lapsed record,
standard axioms only. Website: 55 pages published; 54 stay in review (the maintainer chose to publish the 55).

AIM 1.11.1 on 2026-12-12: point release (Windows build fix, DIRAC input, website, the compiler-launcher fix for the C++17
header check). Tag `v1.11.1`, `master` and `dev-1.11.0` pushed to GitHub, Gitea and GitLab; site uploaded. Notes:
[RELEASE_1_11.md](RELEASE_1_11.md). Quick suite 168 of 168 on Linux (gcc, clang, icx, `zig cc`) and macOS (Apple clang,
`zig cc`); full suites at `2cec420` on Linux (gcc, clang) and macOS (four configurations).

## Focus: 1.12.0

AIM 1.11.1 was cut on 2026-12-12 (see Released). Its open backlog was moved to 1.12.0 the same day: HANDOFF.md, Part 12,
items 14 to 18 (re-read and republish the 20 pages in review; platform runs; deferred items; item 3's decisions; the
queue). The rest of the plan is Part 12, items 1 to 13, including native Wolfram mirrors of both critical-point search
drivers, cartoon-guided brackets for basin integration, correlated 2-RDM chemistry, body-frame non-Born-Oppenheimer
chemistry, open-bath states, and cavity QED and software edge cases.

Not finished in 1.11.1: the Windows full suites (MSVC and clang-cl built, 34 and 46 tests passed, no failure, runs not
completed; MinGW, icx and `zig cc` not run) and the 20 pages still in review.

## Decisions (2026-12-11/12)

- Reviews: Codex returns 2026-12-18 22:23; meanwhile the Wolfram AI review server (`review_submit.sh <pkg> <out>
  gpt-5.4`). Packages carry no names, emails, home paths, `lean/approvals.json` or `STATE.md`.
- Proof status: "proved in Lean" for exactly the 67 theorems in `lean/approvals.json`; otherwise "Lean checks the
  proof".
- Lean: hash rule hardened (structure field order); optional build out; Aim modules supporting only; register 1.5.
- The ray port's number changes accepted; the cartoon-seeded search opt-in and bridge only.

## Running processes

- The Wolfram AI review server: launcher PID 1295324 (`build/review-packages/wlai/run_review_guarded.sh`); a file
  named STOP in `build/review-packages/wlai/queue/` ends it.

## Checkouts

- `~/src/QTAIM` on `dev-1.11.0`, equal to `master` and the remotes at the release. Push nothing more without a go.
- Agent worktrees in `.claude/worktrees/agent-*`: merged ones can be removed once their harness lock is released;
  the five stopped on 2026-12-12 hold the deferred partial work.
- `TMPDIR` for ecbrown is `/run/media/ecbrown/ssd4t/ecbrown/tmp`.
