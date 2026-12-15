# Plan 3 kit S2_FC2T: the GetSubDef home 0x00670B90 emits its COMDAT pick-any, as its caller's copy now does

Staged and gated; nothing landed. Gated on origin/FullDecomp 1b28621ba2 (S2_FC2 on origin as 11869287d7); the run ends with
`KIT_S2_FC2T_GATES_PASS`. It goes directly behind S2_FC2 (S2_SUBDEF-4).

- 1 landed row change (sources only): 0x00670B90 CDefClassBase::GetSubDef<CCoopSpiritDef>. The explicit specialization becomes `template <> inline` with r16's
  address-taking scaffolding helper (the S2_SELFIX2 form). Bytes and relocations are unchanged; the selection goes 1 (NODUPLICATES) -> 2 (pick-any).
- No header, table, catalog or tracker change (0 moves).
- No excl10 address, and no N1 / K02 / K02b / n13 row.
- T3: no queue line names 0x00670B90. T3_ADD books the CCombatAbilityBlock triple as a row port (callers 0x00739030 / 0x00739140 / 0x00739250, homes 0x007380D0 / 0x007381F0 / 0x007382B0), as agreed with the coordinator.

## Copy census (lane, with S2_FC2 applied; `logs/COPIES_BEFORE_AFTER.tsv`)
| home | HEAD | kit | definers | result |
|---|---|---|---|---|
| 0x00670B90 GetSubDef<CCoopSpiritDef> | NODUPLICATES | pick-any | 0x006700F0 | 182 B a895b2ff3834, all IDENTICAL; 18 TUs naming the def read |

Every landed TU that names the def class was compiled at the tip with S2_FC2's text applied. No strong definer and no DIFFERENT
copy is left, so the selection change makes no silent pick (the S2_SELFIX-5 condition). Gate result: 7b drops the home's LNK2005 line; 6b sees the selection change with every copy IDENTICAL.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| regrade | 1 / 1 RELOCATION_MATCH with test PASS (strict headers, strict leaf) |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes, 0 HEAD debt; selection-change check: 1 symbol now pick-any, every copy IDENTICAL |
| LEAFEQ | 1 / 1 (182 B, 4 relocations) |
| owner link (7b, with the 2 definers) | LNK2005 1 -> 0 (HEAD: 0x006700F0 v the home), 0 LNK1169 lines in the saved logs, rc 145 -> 0 |
| tracker | 0 moves |
| 8b | 1 T3_PORT_QUEUE line added (the CCombatAbilityBlock triple port) |

## Landing
Directly behind S2_FC2.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC2T \
      "land: the GetSubDef home 0x00670B90 emits its COMDAT pick-any like its caller's identical copy, ending an LNK2005 (PLAN3 kit S2_FC2T)" \
      "PLAN3 N2 S2_FC2T: 1 selection fix (NODUPLICATES -> pick-any, bytes unchanged), copy census all identical, 0 tracker moves."
