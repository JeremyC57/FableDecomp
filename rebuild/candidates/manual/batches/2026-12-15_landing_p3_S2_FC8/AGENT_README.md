# Plan 3 kit S2_FC8: CGroundNavigatorExternalInterface::GetMinPathCost / GetMaxPathCost replace referenced fake stand-in GetSubDef copies with the home's real body

Staged and gated; nothing landed. Gated on origin/FullDecomp 0892fbdc83; the run ends with `KIT_S2_FC8_GATES_PASS`. N2 round 10, family (c), rank 3 (home-first).
The home 0x006CD2F0 is NODUPLICATES, so **S2_FC8S (its selection fix) must follow this kit directly** (S2_SUBDEF-4).

- 2 landed rows change (sources only; tests unchanged): 0x006CDB50 GetMinPathCost and 0x006CDB90 GetMaxPathCost, the vtable slot 18 / 19 twins.
- The def side now comes from the shared headers:
  - CDefClassBase, CDefPointer and CDefinitionManager with GETSUBDEF_BODY;
  - engine/CCreatureNavigationDef.h via FABLE_RETAIL_CCREATURENAVIGATIONDEF + _SUBDEF_BASE, which carries the in-class inline StatGetTypeName and MinPathCost +0x28 / MaxPathCost +0x2C.
- This replaces the local pointee / def / pointer / CDefClassBase models and a same-TU stand-in GetSubDef over the made-up FindDef_CDefClassBase_GetSubDef_0.
- The local CDefHolder shape helper (a release with no null test) is gone: with the body visible, the shared CDefPointer's destructor compiles to the same release.
- Both selves are byte-identical to HEAD in the lane. They are 52 B with the same COMDAT hashes, 83aa70064585 and 17e555787d8d, checked by symbol.
- No header, table, catalog or tracker change (0 moves); no excl10 address, no N1 / K02 / K02b / n13 row.

| caller | HEAD copy of GetSubDef<CCreatureNavigationDef> | kit copy |
|---|---|---|
| 0x006CDB50 | pick-any 25 B stand-in 9ebeacb76a09 | 182 B 89889cd03c92, IDENTICAL to the home |
| 0x006CDB90 | pick-any 25 B stand-in 9ebeacb76a09 | 182 B 89889cd03c92, IDENTICAL |

Copy census (`logs/COPIES_BEFORE_AFTER.tsv`; `logs/CENSUS.tsv` is the gate's residual census), with this kit applied: all 23 landed TUs that name CCreatureNavigationDef compiled (excl10 left out). The definers are 0x006CD2F0 (NODUPLICATES), and 0x006CDB50, 0x006CDB90 and 0x00918B90 (all pick-any), all IDENTICAL (`logs/COPIES_BEFORE_AFTER.tsv`).

## T3
- No line is fixed.
- `nf306 0x006CD2F0 port (same-TU body)` stays open: its binders 0x006CD890 / 0x009195D0 / 0x0092C070 are untouched. They spell the non-template stand-in, a different symbol.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 2 staged sources, 0 gained warnings (HDR_AS_HEAD: the landed local models) |
| regrade | 2 / 2 RELOCATION_MATCH with test PASS (strict headers, strict leaf) |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes; 2 HEAD debts: the rows' pick-any copies v the NODUPLICATES home 0x006CD2F0, cleared by S2_FC8S |
| LEAFEQ | 2 / 2 (52 B, 1 relocation each) |
| owner link (7b, with 0x006CD2F0 and 0x00918B90) | 1 LNK2005 line on both sides (0x006CD2F0), 0 LNK1169 lines in the saved logs, 0 gained |
| tracker | 0 moves |

## Landing
S2_FC8S follows directly.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC8 \
      "land: CGroundNavigatorExternalInterface::GetMinPathCost / GetMaxPathCost replace referenced fake stand-in GetSubDef copies with the home's real body (PLAN3 kit S2_FC8)" \
      "PLAN3 N2 S2_FC8: 2 caller copies DIFFERENT -> IDENTICAL, 0 tracker moves; S2_FC8S follows."
