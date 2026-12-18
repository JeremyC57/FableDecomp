# Kit MC1_CCOMP_1: 21 new rows, the NUISystem::CComponent virtuals 0x0052F1C0..0x0052F3C0 (missing-code round, MC1)

Producer MC1 (missing-code inventory, 2026-12-18). Base commit 52cad2a275 (origin/FullDecomp). Gated in a clean clone by the shared
`coordinator/kit/land_check.sh`: `logs/land_check.log`, last line `KIT_MC1_CCOMP_1_GATES_PASS`. Nothing committed.

## What the kit does
- **21 new manifest functions** (NEW_ROWS `manifest = add`, BOUNDS.tsv, LABELS.tsv, SELF_SYMBOLS.tsv). Each is a vftable slot of
  NUISystem::CComponent's primary vftable 0x0124608C with no manifest line until now; all 21 are in the full-link probe's 109
  unresolved class-(b) code symbols (`missing109.tsv`), so landing them resolves 21 externals of the landed vftable emitters.
- Every row is plain C++ on the shared header `engine/NUISystem_CComponent.h` (no opt-in, no pragma, no flags): **21 MATCH**, tests PASS.
- Names: each leaf is the exact spelling the landed callers already reference, and a public of both Ego_r.pdb and FableWin.pdb.
  The slot of each row was read from the image (vftable 0x0124608C + 4 x slot == row address, 21 of 21) and agrees with the header's
  declaration order. No descriptive names.

| address | bytes | slot | leaf |
|---|---:|---:|---|
| 0x0052F1C0 | 15 | 104 | IsLayerIndependent (Flags bit 5) |
| 0x0052F1D0 | 12 | 105 | IsDrawFromViewport (FlagsSetTwo bit 0) |
| 0x0052F1E0 | 14 | 106 | IsPositionIsCenter (FlagsSetTwo bit 1) |
| 0x0052F1F0 | 7 | 107 | GetDefIndex |
| 0x0052F200 | 1 | 109 | OnObserverRemove (empty) |
| 0x0052F210 | 21 | 110 | CanMove (returns the move) |
| 0x0052F230 | 24 | 114 | SetRelativeParentPosition |
| 0x0052F250 | 24 | 115 | SetRelativeParentZoom |
| 0x0052F270 | 24 | 118 | GetRelativeRenderPosition |
| 0x0052F290 | 24 | 119 | GetRelativeRenderZoom |
| 0x0052F2B0 | 23 | 120 | SetRelativeRenderPosition |
| 0x0052F2D0 | 40 | 121 | SetRelativeRenderZoom (store, return the stored value) |
| 0x0052F300 | 13 | 125 | SetPositionParent |
| 0x0052F310 | 7 | 126 | GetPositionParent |
| 0x0052F320 | 3 | 132 | IsClickable (false) |
| 0x0052F330 | 13 | 51 | SetParent |
| 0x0052F340 | 14 | 44 | HasState (state == 0) |
| 0x0052F350 | 72 | 98 | IsAllowedToScroll (render alpha, parent, parent's target alpha) |
| 0x0052F3A0 | 15 | 116 | IsUsingRelativeZoom (FlagsSetTwo bit 6) |
| 0x0052F3B0 | 11 | 117 | IsUsingRelativePosition (FlagsSetTwo bit 7) |
| 0x0052F3C0 | 25 | 128 | PositionParentDying |

## Gate notes
- Tracker: 0 moves (all 21 addresses are already agree_pdb in NAMES.tsv); EXPECTED_MOVES is the header only.
- pk_all: 0 NEQ. Four rows (CanMove, GetRelativeRenderPosition, GetRelativeRenderZoom, SetRelativeRenderZoom) emit the unreached
  pick-any `??0C2DVector@@QAE@ABV0@@Z` copy, listed unbooked (NOHOME_gained.txt), as the landed sibling 0x0052E890 GetPosition does.
- vtgate2: no row emits a vftable. Link: 0 LNK2005. GAPS.tsv adds nothing (the rows lie in the existing gap after 0x0052F100).
- The tests are self-contained C++98 models of each body.

## Landing
- Queue subject: `land: MC1_CCOMP_1, 21 NUISystem::CComponent virtuals (0x0052F1C0..0x0052F3C0) get new manifest rows and byte-matching sources, 21 rows (missing-code kit MC1_CCOMP_1)`
- Body: `The 21 virtuals sit in vftable 0x0124608C slots with no manifest line, so the full-link probe found their spellings unresolved. Each new row is plain C++ on engine/NUISystem_CComponent.h under its Ego_r + FableWin spelling, as the landed callers already reference it: 21 MATCH, tests PASS, 0 tracker moves (already agree_pdb), 0 LNK2005.`
