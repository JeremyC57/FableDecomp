# Plan 3 kit S2_FC2: CTCCoopSpirit::OnCreate replaces two referenced fake stand-in copies with the homes' real bodies

Staged and gated; nothing landed. Gated on origin/FullDecomp d436ec226b (S2_FC2S on origin as 50b4de159f); the run ends with
`KIT_S2_FC2_GATES_PASS`. S2_FC2T (the home 0x00670B90's selection fix) follows directly behind it.

- 1 landed row changes (source only): 0x006700F0 CTCCoopSpirit::OnCreate (`?OnCreate@CTCCoopSpirit@@EAEXXZ`).
- No header, table, catalog or tracker change (0 moves).
- T3: no queue line names 0x00670B90. `S2_K002 0x0042AF3C` stays open; 1 more of its 37 copies (0x006700F0) is now IDENTICAL.
- No excl10 address, no N1 / K02 / K02b / n13 row.
- Family (c): HEAD's same-TU stand-in bodies defined two PDB-named pick-any COMDATs with fake bytes (25 B each), both referenced by the graded call. Both pairs are home-first in catalog order (rank 3).

| symbol | home (selection) | before | after |
|---|---|---|---|
| GetSubDef<CCoopSpiritDef> | 0x00670B90 (NODUPLICATES; S2_FC2T fixes it next) | pick-any 25 B stand-in | 182 B a895b2ff3834, IDENTICAL |
| GetDef<CThingBaseDef> | 0x0042AF3C (pick-any) | pick-any 25 B stand-in | 98 B e56672cd39e3 (size-mode body), IDENTICAL |

Device: as S2_FC1 / 0x006BF9E0. The def side comes from engine/CCoopSpiritDef.h (FABLE_RETAIL_CTCCOOPSPIRIT_DEF, its in-class inline
StatGetTypeName), CThingBaseDef.h and CDefinitionManager.h: the visible noinline GETSUBDEF_BODY, and the home's size-mode
GetDef<CThingBaseDef> body with the REREAD SetDynamicCast. The graded disassembly is unchanged in the lane (SAME_TEXT; strict-leaf
regrade RELOCATION_MATCH PASS).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| regrade | 1 / 1 RELOCATION_MATCH with test PASS (strict headers, strict leaf) |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes, 1 HEAD debt (the NODUPLICATES home 0x00670B90); selection-change check 0 |
| LEAFEQ | 1 / 1 (162 B, 10 relocations) |
| owner link (7b, with the 3 homes) | 1 LNK2005 line on both sides (0x00670B90), 0 LNK1169 lines in the saved logs, 0 gained |
| tracker | 0 moves |

## Landing
Directly behind S2_FC2S (landed); S2_FC2T follows directly.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC2 \
      "land: CTCCoopSpirit::OnCreate replaces two referenced fake stand-in copies with the homes' real bodies on the shared def headers (PLAN3 kit S2_FC2)" \
      "PLAN3 N2 S2_FC2: 2 caller copies DIFFERENT -> IDENTICAL, 0 tracker moves."
