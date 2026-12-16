# Plan 3 kit S2_FC8S: the GetSubDef<CCreatureNavigationDef> home 0x006CD2F0 emits its COMDAT pick-any, as its callers' copies now do

Staged and gated; nothing landed. N2 round 11, family (c): the selection fix S2_SUBDEF-4 requires as the very next kit after S2_FC8.
- Gated on origin/FullDecomp 19df2bd3ed, the tip with S2_FC8 landed (`logs/GATED_AT.txt`). The run ends with `KIT_S2_FC8S_GATES_PASS` (`logs/land_check.log`).

- 1 landed row changes (source only): 0x006CD2F0 CDefClassBase::GetSubDef<CCreatureNavigationDef>. The explicit specialization becomes
  `template <> inline` with r16's address-taking scaffolding helper (the S2_SELFIX2 form). Bytes and relocations are unchanged (lane copy
  182 B 89889cd03c92); the selection goes 1 (NODUPLICATES) -> 2 (pick-any).
- No header, table, catalog or tracker change (0 moves). The catalog entry is multi-line (no CATALOG_REINDENT).
- T3: `nf306 0x006CD2F0` stays open (its binders 0x006CD890 / 0x009195D0 / 0x0092C070 are untouched).
- No excl10 address, and no N1 / K02 / K02b / n13 row.

## Copy census (at 19df2bd3ed with the kit text; `logs/COPIES_BEFORE_AFTER.tsv`)
All 23 landed TUs that name CCreatureNavigationDef were compiled at the tip with the kit's home text applied (23 / 23 rc=0). The definers besides the
home are 0x006CDB50, 0x006CDB90 and 0x00918B90, all pick-any. Each has GetSubDef 182 B 89889cd03c92 and StatGetTypeName 19 B 2af86130205e,
IDENTICAL to the home. No strong definer and no DIFFERENT copy is left (the S2_SELFIX-5 condition).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 1 staged source, 0 gained warnings |
| regrade | 1 / 1 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| residual-binder census | 0 |
| pk_all | 0 NEQ gained; 0 NEQ_AMBIG in the pk logs |
| 6b | 0 clashes, 0 HEAD debt; the tools02g selection change read (1 symbol); new-self check: 6 objects read, 3 defining copies, all identical pick-any, 0 T3 debt |
| LEAFEQ | 0x006CD2F0 182 B, 4 relocations, PASS |
| owner link (7b, with the 3 definers) | HEAD 3 LNK2005 lines (one per caller copy v the home) + 1 LNK1169 (rc=145); kit 0 LNK2005, 0 LNK1169, rc=0; 0 gained |
| tracker | 0 moves, 0 expected |

No table, catalog, header or T3 change (T3_ADD empty, no line struck). No S kit follows: this is the S kit of S2_FC8.

## Landing
Directly behind S2_FC8 (landed 19df2bd3ed).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC8S \
      "land: the GetSubDef<CCreatureNavigationDef> home 0x006CD2F0 emits its COMDAT pick-any like its callers' identical copies, ending three LNK2005 lines (PLAN3 kit S2_FC8S)" \
      "PLAN3 N2 S2_FC8S: 1 selection fix (NODUPLICATES -> pick-any, bytes unchanged), copy census all identical, 0 tracker moves."
