# Plan 3 kit S2_FC7: two S2_FC5 leftovers, a stale comment and a test spelling

Staged and gated; nothing landed. Gated on origin/FullDecomp 9e2b92a1b2 (with S2_FC5); the run ends with `KIT_S2_FC7_GATES_PASS`.
Comment and test text only (the coordinator asked for this kit once S2_FC5 landed as 64a6ad3f2f). There is **no S kit**, and the kit can land at any pair boundary.

- 0x00801A50 CTCIdleScheduler::ChooseNewIdle: the "Shape:" comment still described the same-TU `auto_inline(off)` stand-ins "(see below)" that S2_FC5 removed. It now names the visible GetDef<CThingBaseDef> size body and GETSUBDEF_BODY that replaced them. Comment only.
- 0x00747480 CTCStealth::UpdateViewability: the test's standalone CEngineThemeDef model respells the made-up `StealthFactor` as Ego_r `CoverValue`, as S2_FC5 did in the row (FINDINGS S2_FC5-1). The row source is staged unchanged, so the regrade runs the respelt test.
- Graded disassembly unchanged in the lane (0x00801A50 SAME_TEXT); no header, table, catalog, T3 or tracker change (0 moves).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 3 staged files, 0 gained warnings |
| regrade | 2 / 2 RELOCATION_MATCH with test PASS (strict headers, strict leaf) |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes, 0 HEAD debt |
| LEAFEQ | 2 / 2 |
| owner link (7b) | LNK2005 0 / 0, LNK1169 0 / 0 |
| tracker | 0 moves |

## Landing
Any pair boundary (no S kit).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC7 \
      "land: two S2_FC5 leftovers, the 0x00801A50 shape comment and the 0x00747480 test's CoverValue spelling (PLAN3 kit S2_FC7)" \
      "PLAN3 N2 S2_FC7: comment / test text only, regrade unchanged, 0 tracker moves, no S kit."
