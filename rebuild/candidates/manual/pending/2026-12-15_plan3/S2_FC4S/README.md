# Plan 3 kit S2_FC4S: the GetSubDef<CLightDef> home 0x0059346A emits its COMDAT pick-any, as its caller's copy now does

Staged and gated; nothing landed. N2 round 11, family (c): the selection fix S2_SUBDEF-4 requires as the very next kit after S2_FC4.
- Gated on origin/FullDecomp 3e673ac130, the tip with S2_FC4 landed (`logs/GATED_AT.txt`). The run ends with `KIT_S2_FC4S_GATES_PASS` (`logs/land_check.log`).

- 1 landed row changes (source only): 0x0059346A CDefClassBase::GetSubDef<CLightDef>. The explicit specialization becomes `template <> inline`
  with r16's address-taking scaffolding helper (the S2_SELFIX2 form). Bytes and relocations are unchanged; the selection goes 1 (NODUPLICATES)
  -> 2 (pick-any).
- No header, table, catalog or tracker change (0 moves). The catalog entry is multi-line, so no CATALOG_REINDENT.
- T3: no queue line names 0x0059346A.
- No excl10 address, and no N1 / K02 / K02b / n13 row.

## Copy census (at 3e673ac130 with the kit text; `logs/COPIES_BEFORE_AFTER.tsv`)
Every landed TU that names CLightDef (23) was compiled at the tip with the kit's home text applied (23 / 23 rc=0). S2_FC4 is landed, so its
0x00583CD4 and CLightDef.h are the tip's own.

| symbol | definers | sel | size | hash | result |
|---|---|---|---|---|---|
| GetSubDef<CLightDef> | 0x00583CD4, 0x0059346A | 2 / 2 | 162 B | 831f3edf5df9 | IDENTICAL |
| CLightDef::StatGetTypeName | 0x00583CD4, 0x0059346A | 2 / 2 | 19 B | 1aa4c659a2eb | IDENTICAL |

No strong definer and no DIFFERENT copy is left, so the selection change makes no silent pick (the S2_SELFIX-5 condition).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 1 staged source, 0 gained warnings |
| regrade | 1 / 1 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| residual-binder census | 0 |
| pk_all | 0 NEQ gained; 0 NEQ_AMBIG in the pk logs |
| 6b | 0 clashes, 0 HEAD debt; the tools02g selection change read (1 symbol); new-self check: 3 objects read, 1 defining copy, identical pick-any, 0 T3 debt |
| LEAFEQ | 0x0059346A 162 B, 4 relocations, PASS |
| owner link (7b, with 0x00583CD4) | HEAD 1 LNK2005 line + 1 LNK1169 (rc=145); kit 0 LNK2005, 0 LNK1169, rc=0; 0 gained |
| tracker | 0 moves, 0 expected |

No table, catalog, header or T3 change (T3_ADD empty, no line struck). No S kit follows: this is the S kit of S2_FC4.

## Landing
Directly behind S2_FC4 (landed 3e673ac130).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC4S \
      "land: the GetSubDef<CLightDef> home 0x0059346A emits its COMDAT pick-any like its caller's identical copy, ending an LNK2005 (PLAN3 kit S2_FC4S)" \
      "PLAN3 N2 S2_FC4S: 1 selection fix (NODUPLICATES -> pick-any, bytes unchanged), copy census all identical, 0 tracker moves."
