# Shared browser assets

These files are exact copies of first-party assets already tracked in `docs/assets/` and deployed with the QTAIM site.
They are imported from the RFwB working tree so the QTAIM site source can build without that checkout. No RFwB
research modules or private inputs are included.

| File | RFwB source | Source commit | Bytes | SHA-256 | Browser API |
| --- | --- | --- | ---: | --- | --- |
| `scene-render.js` | `tools/research/web/scene-render.js` | `f70c3e04ff9fe43913d27515c3c23765617f60db` | 5,099 | `9b55de0b4643badc92fc28f660401c96dda7d40c3aa9a5554a655a4a1d925bb8` | `RfwbScene`: `resolve`, `quadricMeridian`, `toMeridian`, `linspace`; also CommonJS export |
| `rfwb-views.js` | `tools/research/web/rfwb-views.js` | `0ef393c7b8cc1e7d844c1b520bde4c50084178cc` | 28,024 | `56829e3db0726540af9f5bf8a84e74f1e27e96af836137a273d6c4980d43b723` | `RfwbViews`: `classic`, `graph`, `Space`, `mini`, `niceTicks`, `fmtTick`, `el`, `text`, `rich`, `cssColour` |
| `toy-views.js` | `tools/research/web/toy-views.js` | `6a65db57841b2e6e5cca7153637473b27e6c50b9` | 8,999 | `fd059654ca8b28b551c37855b03aa3b3816e5946da5c5d298f3531b4edd6fe3c` | `ToyViews`: `graph1d`, `lchem`, `eq`, `fill`, `M`; uses `RfwbViews` |

All three local files compare byte-for-byte with both their RFwB source and the corresponding deployed `docs/assets/`
copy. The sources were read from RFwB checkout `5b9c3c4aa65b95c10817b593ed6702d2dc7bb8d3`.

RFwB's root `LICENSE` reserves all rights and grants no general copy or distribution licence; these files have no
separate permissive licence headers. Their inclusion here is authorized by the copyright holder for this QTAIM site
source import. This provenance note does not relicense the RFwB source or authorize reuse outside that scope.
