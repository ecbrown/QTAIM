# The QTAIM proof standard (adopted by the maintainer, 2026-12-04)

A versioned set of definitions and theorem statements that anyone can check, or dispute line by line.

## Rules

1. Never say "QTAIM is proven in Lean". Say which statement, under which assumptions.
2. The maintainer reads and approves every theorem statement and every definition it rests on. Proofs need no reading;
   Lean checks them.
3. Every claim carries one label: **proved** (a statement here, checked by Lean), **computed** (numbers with their
   provenance), **tested** (code behaviour against independent references), or **chosen** (definitions, conventions,
   postulates).
4. No `sorry`, `admit`, added `axiom` or `native_decide`. An automatic check fails the build otherwise.
5. One command reproduces everything from the pinned toolchain and library versions. Lean never gates the C library.

## Approval

- `STATEMENTS.md` lists each theorem: plain words beside the Lean statement, its assumptions, what it does not show,
  ours or theirs, and its approval state.
- An approval is recorded against a hash of the statement and the definitions it uses. If either changes, the approval
  lapses and the check says so.
- States: proposed (written, not reviewed), reviewed (independent review passed), approved (maintainer), disputed.
- Only approved statements may be cited on the site as proved.

## Versioning

The standard carries its own version. Adding a statement is a minor change; changing or withdrawing an approved
statement is a major change and is listed with the reason. Toolchain and library upgrades must reproduce every
approved statement unchanged.

## Attribution

Upstream results stay theirs, under their licences. The ledger (`LEDGER.md`) records what each of our results uses.
