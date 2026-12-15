# Plan 3 kit S2_FC3S: the GetSubDef homes 0x006B0FA0, 0x005C0CFB emit their COMDAT pick-any, as the callers' copies now do

Staged and gated; nothing landed. N2 round 11, family (c): the selection fix S2_SUBDEF-4 requires as the very next kit after S2_FC3.
- Gated on origin/FullDecomp 81425e07ec, the tip with S2_FC3 landed (`logs/GATED_AT.txt`). The run ends with `KIT_S2_FC3S_GATES_PASS` (`logs/land_check.log`).
- 2 landed rows change (sources only): 0x006B0FA0, 0x005C0CFB. Each explicit specialization becomes `template <> inline` with r16's
  address-taking scaffolding helper (the S2_SELFIX2 form). Bytes and relocations are unchanged; the selection goes 1 (NODUPLICATES) -> 2 (pick-any).
- No header, table, catalog or tracker change (0 moves).
- No excl10 address, and no N1 / K02 / K02b / n13 row.

## Copy census (at 81425e07ec with the kit text; `logs/COPIES_BEFORE_AFTER.tsv`)
Every landed TU that names CPhysicsDef (56) or CResurrectionItemDef (12), 68 in all, was compiled at the tip with the kit's text applied (68 / 68 rc=0).
| home | HEAD | kit | other definers | result |
|---|---|---|---|---|
| 0x006B0FA0 GetSubDef<CPhysicsDef> | NODUPLICATES | pick-any | 0x006B0780 | 182 B e16cd90f7f50, IDENTICAL |
| 0x005C0CFB GetSubDef<CResurrectionItemDef> | NODUPLICATES | pick-any | 0x005BF77D | 162 B 18a1d0c7720d (size-mode TU), IDENTICAL |

No strong definer and no DIFFERENT copy is left, so the selection change makes no silent pick (the S2_SELFIX-5 condition).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 2 staged sources, 0 gained warnings (both HDR_AS_HEAD) |
| regrade | 2 / 2 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| residual-binder census | 0 |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes, 0 HEAD debt; the tools02g selection change read (2 symbols); new-self check: 2 defining copies, both identical pick-any, 0 T3 debt |
| LEAFEQ | 0x006B0FA0 182 B / 4 relocations PASS; 0x005C0CFB 162 B / 4 relocations PASS |
| owner link (7b, with 0x006B0780 / 0x005BF77D) | HEAD: 2 LNK2005 lines (one per home) + 1 LNK1169; kit: 0 LNK2005, 0 LNK1169, rc=0; 0 gained |
| tracker | 0 moves, 0 expected (EXPECTED_MOVES empty) |

No table, catalog, header or T3 change (T3_ADD empty, no T3 line struck). No S kit follows: this is the S kit of S2_FC3.

## Landing
Directly behind S2_FC3 (landed 81425e07ec).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC3S \
      "land: the GetSubDef homes 0x006B0FA0, 0x005C0CFB emit their COMDAT pick-any like the callers' identical copies, ending an LNK2005 (PLAN3 kit S2_FC3S)" \
      "PLAN3 N2 S2_FC3S: 2 selection fixes (NODUPLICATES -> pick-any, bytes unchanged), copy census all identical, 0 tracker moves."
