# Independent review: audit-banner items on conventions and the zero-flux Q&A (commit b09ca23)

Date: 2026-12-05. Branch `dev-site-banner5`, commit `b09ca23` (signed, no attribution lines), parent `ad5289d`
(published master). Pages `conventions` and `qa-zero-flux`. The reviewer wrote neither the pages nor the change.

## Verdict: PASS

## Checked

- Diff: three files. Two items added to the conventions list and a new one-item list for `qa-zero-flux` in
  `site/audit-notices.json` (valid JSON); one paragraph appended to each page's record. No article change.
- Builds of `ad5289d` and `b09ca23`: 78 pages, 0 problems each; only `conventions` and `qa-zero-flux` differ. The
  fresh build of master equals both published pages.
- The three items quote the published text and its section numbers correctly (conventions section 6; Q&A section 4).
- Momentum sign: for one particle, ∂_t g_i = ∂_j σ_ij + force, and for the Maxwell field
  ∂_t g_i = ∂_j T_ij − force, so the total flux is −σ − T with T the Maxwell stress (symbolic balance in the horizon
  review). The page's −σ + T^EM, T^EM being its Maxwell stress, has the relative sign wrong.
- Amplitude row: (i/2)ψ̄γ^μ(εψ) − (i/2)(εψ̄)γ^μψ = 0 for real ε, so it gives no −¼∇ of the Dirac densities.
- Zero flux on every patch: no variation forces it. The regional identities hold for any wall.

## Note

The Q&A banner is new and sits under the common header "Under audit (4 December 2026)"; its item gives its own date.

## Not checked

The rest of either page; the other banner items.
