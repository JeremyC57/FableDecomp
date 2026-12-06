# runs/cp (agent DEF20, 2026-12-06): PRIORITY def21 item 1, CList::ChangePosition + DEF19's cp as ONE unit

land_scripted run dir, worktree wt_DEF20 (HEAD 3b0b513016). Ruling 1 of landing_def19_s1: 0x00537956 is ported in the same unit, so
0x0052E9C0 goes straight to agree_pdb.

| row | old self | new self |
|---|---|---|
| 0x00537956 CList::ChangePosition | `?ChangePosition@CList@NUISystem@@UAEXABVC2DVector@@M_N@Z` | unchanged; its base call now references the UAE `CComponent::ChangePosition` (was the QAE binder) |
| 0x0052E9C0 CComponent::ChangePosition | `?ChangePosition@CComponent@@QAEXABVC2DVector@@MJ@Z` | `?ChangePosition@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z` (DEF19's row, unchanged) |
| 0x0055B9F0 CDraggable::ChangePosition | `?ChangePosition@CDraggable@NUISystem@@QAEXABVC2DVector@@M_N@Z` | `?ChangePosition@CDraggable@NUISystem@@UAEXABVC2DVector@@M_N@Z` (DEF19's row, unchanged) |

0x00537956 drops its row-local CComponent / CList model (VPAD-free v000.. slots, made-up GetOwner / TransformPosition / RefreshLayout /
RefreshChildren / RefreshScrollBars) for engine/NUISystem_CList.h, NUISystem_CUIDef.h (`UseViewArea` +0x220) and CDefPointer.h:
LoadAndReturnDef (slot 108), CanMove (110), ComputeChildrenVisibility (185), ComputeScrollBarZoom (187), ComputeScrollBarPosition (186) --
the CList vftable 0x012462E4 slots 185-187 are 0x005379F5 / 0x0053B0BF / 0x0053664C (rtti-vtables-full.tsv). Same /Os frame-pointer TU
as the sibling CanMove 0x00537776. The test's host-model names follow (LoadAndReturnDef, UseViewArea, CanMove).

TABLE_CHANGES.tsv: delete the QAE binder `?ChangePosition@CComponent@NUISystem@@QAEXABVC2DVector@@M_N@Z` -> 0x0052E9C0 (witness 0x00537956;
census: no other landed source references the base ChangePosition directly). HAND_TABLE_CHANGES.tsv (the coordinator applies it after the
land): the slot-31 add `?ChangePosition@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z` -> 0x0052E9C0, witness 0x0053E950 (real: its
object's `??_7CScrollingViewport@NUISystem@@6BCUIInterface@1@@` slot 31, read with witness501s `one`, compile-only).

Checks (evidence/): strict vland (STRICT_HEADERS + STRICT_LEAF) RELOCATION_MATCH PASS x3 (HEAD strict: 0x00537956 / 0x0052E9C0 rejected by
SHARED_HEADER_AVAILABLE, 0x0055B9F0 LEAF_MISMATCH); pk vs HEAD 0 NEQ / 0 new x3; relsym 0 problems; vtgate: no ??_7 emitted; ppcheck same;
stale 0; land_check pre: OK except the claim line (coordinator), land_check rest PASS. No header touched (HEADERS/ empty).
EXPECTED_MOVES.tsv: tracker on the post state (SELF_SYMBOLS + TABLE_CHANGES + the HAND line, rows replaced) v base: exactly 2 moves.
0x00537956 stays agree_pdb.

Witness note: 0x00537956 (base call) and 0x0055B9F0 (base call) both leaf-call the same UAE symbol, so the lander's own NF501 witness pass
after the land derives the same (symbol, 0x0052E9C0) pair with witness 0x00537956 / 0x0055B9F0. Apply ONE line for the pair: either the HAND
line here (slot witness 0x0053E950, from the coordinator's PAIRS.tsv line `??_7CScrollingViewport@NUISystem@@6BCUIInterface@1@@#31`) before
the witness pass, or the pass's leaf-call add instead of it; a second line for the same pair is a dup for apply_table. The tracker move is the
same either way (measured with the HAND line).
