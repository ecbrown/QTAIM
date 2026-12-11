# Independent review: “What Does a Zero-Flux Surface Say About Particle Transport?”

- **Verdict:** passed for the source snapshot below.
- **Reviewed source:** `site/articles/qa-q071-q088-moving-zero-flux.html`
- **SHA-256:** `731c689105cb2448fcb62d1087e7639f6bd513d1b3eff222f239c93f78a9bf46` (11,407 bytes)
- **Date:** 7 December 2026.
- **Scope:** independent derivation of the displayed hydrogenic example and moving-boundary balance; review of the stated spatial/transport distinctions, linked claims, source XML, MathML arities, and local links. No model output is introduced by this page.

## Independent checks

For the normalized hydrogenic state

\[
\psi_{2p,+1}=\frac{r e^{-r/2}\sin\theta}{8\sqrt{\pi}}e^{i\phi},
\]

direct integration gives unit norm. Its density is
\(\rho=r^2e^{-r}\sin^2\theta/(64\pi)\), and in atomic units its Schrödinger number current is
\(\mathbf j=\operatorname{Im}(\psi^*\nabla\psi)=\rho\,\mathbf e_\phi/(r\sin\theta)\). Thus every regular meridional half-plane has
\(\nabla\rho\cdot\mathbf e_\phi=0\), while its current with the stated orientation is

\[
\int_0^\infty\!dr\int_0^\pi\!d\theta\;r\,\mathbf j\cdot\mathbf e_\phi
=\frac{1}{64\pi}\left(\int_0^\infty r^2e^{-r}\,dr\right)
\left(\int_0^\pi\sin\theta\,d\theta\right)
=\frac{1}{16\pi}.
\]

The normalization, density, current orientation, half-plane area element and integrated flux are correct. The compensating currents on the two faces of a wedge are consistent with the stationary continuity equation. The Bohmian velocity is \(\mathbf j/\rho=\mathbf e_\phi/(r\sin\theta)\); away from the nodal axis its integral curves keep \(r,\theta\) fixed and cross a fixed meridional half-plane once per revolution. The stated many-electron marginal caveat is appropriate.

Applying Reynolds transport to \(\partial_t\rho+\nabla\cdot\mathbf j=0\) gives, with outward normal \(\mathbf n\) and boundary velocity \(\mathbf v_S\),
\[
\frac{d}{dt}\int_{\Omega(t)}\rho\,dV
=-\oint_{\partial\Omega(t)}(\mathbf j-\rho\mathbf v_S)\cdot\mathbf n\,dS.
\]
The sign convention and the interpretation as current relative to the boundary are correct. A density-gradient normal condition constrains the instantaneous spatial surface orientation; it does not make this relative current vanish or make a one-electron trajectory tangent to that surface. The distinctions between the spatial selector, spacetime critical points, and an event horizon are correctly stated.

The Dirac-action paragraph is consistent with the scope of the linked reviewed result: static scalar potential in the nuclear frame, its specified component-gradient action representative and variation class, and \(\Gamma_e=J_e^0=\psi^\dagger\psi\). It does not infer a current-flux condition. The spacetime-study link resolves, as does the `component-gradient` fragment in the Dirac-study link.

The fragment parses with `xml.etree.ElementTree`; the checked MathML operator arities are valid; no raw backticks, exclamation marks, `mathvariant="bold"`, or builder-forbidden wall terms occur. Both relative links resolve to existing article sources.

## Review-scope note

The linked `research-spacetime-cp-tests` review record scopes its passed verdict to HTML hash
`40a8757a4726d8761c1529ad029d655fb0c9aaaa6ddc11d93b19f242b009a869` and expressly excludes later section 8 wording and subsequent inertia implementation. This review relies only on its earlier reviewed molecular examples for the sentence pointing readers to that study; it does not extend or renew that study's review. No review status or manifest entry was changed here.
