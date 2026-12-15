# Plan 3 kit S2_FC1S: the GetSubDef homes 0x00696130, 0x006C1B00 emit their COMDAT pick-any, as the callers' copies now do

Staged and gated; nothing landed. Gated on origin/FullDecomp a5b212c80a (S2_FC1 on origin as cac2af0e0d); the run ends with
`KIT_S2_FC1S_GATES_PASS`. It goes directly behind S2_FC1 (S2_SUBDEF-4).

- 2 landed rows change (sources only): 0x00696130, 0x006C1B00. Each explicit specialization becomes `template <> inline` with r16's
  address-taking scaffolding helper (the S2_SELFIX2 form). Bytes and relocations are unchanged; the selection goes 1 (NODUPLICATES) -> 2 (pick-any).
- No header, table, catalog or tracker change (0 moves).
- T3: no queue line is fixed. `nf306 0x00696130 port (same-TU body)` stays open; its binders 0x00858A20 / 0x00838BC0 are untouched.
- No excl10 address, and no N1 / K02 / K02b / n13 row.

## Copy census (lane, with S2_FC1 applied; `logs/COPIES_BEFORE_AFTER.tsv`)
| home | HEAD | kit | definers | result |
|---|---|---|---|---|
| 0x00696130 GetSubDef<CCreatureStatsDef> | NODUPLICATES | pick-any | 0x00692C30 | 182 B f85733152ff9, all IDENTICAL; 48 TUs naming the def read |
| 0x006C1B00 GetSubDef<CBuyableHouseDef> | NODUPLICATES | pick-any | 0x006BF9E0, 0x006C14D0 | 182 B efa7ffd010ba, all IDENTICAL; 48 TUs naming the def read |

Every landed TU that names the def class was compiled at the tip with S2_FC1's text applied. No strong definer and no DIFFERENT
copy is left, so the selection change makes no silent pick (the S2_SELFIX-5 condition). Gate result: 7b drops the homes' LNK2005 lines; 6b sees the selection change with every copy IDENTICAL.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| regrade | 2 / 2 RELOCATION_MATCH with test PASS (strict headers, strict leaf) |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes, 0 HEAD debt; selection-change check: 2 symbols now pick-any, every copy IDENTICAL |
| LEAFEQ | 2 / 2 (182 B, 4 relocations each) |
| owner link (7b, with the 3 definers) | LNK2005 3 -> 0 (HEAD: 00692c30, 006bf9e0, 006c14d0 against the homes), 0 LNK1169 lines in the saved logs, rc 145 -> 0 |
| tracker | 0 moves |

## Landing
Directly behind S2_FC1.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC1S \
      "land: the GetSubDef homes 0x00696130, 0x006C1B00 emit their COMDAT pick-any like the callers' identical copies, ending an LNK2005 (PLAN3 kit S2_FC1S)" \
      "PLAN3 N2 S2_FC1S: 2 selection fixes (NODUPLICATES -> pick-any, bytes unchanged), copy census all identical, 0 tracker moves."
