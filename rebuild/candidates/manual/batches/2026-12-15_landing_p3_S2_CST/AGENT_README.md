# Plan 3 kit S2_CST: the CThingSearchTools flattened-branch opt-ins for GetPFirstThing, GetAllLeafThings and PeekTypeList (2 rows take their PDB selves; 6 held)

Staged and gated; nothing landed. This is the PLAN3 N2 header kit for the CThingSearchTools template selves that S2_TSE left for a header
round (S2_TSE T3_ADD). It was built by hand in respell_batch's file formats (respell_batch has no header mode yet) and gated by the shared
kit gate (stub `land_check.sh`), including the header equivalence of step 4b.
- 1 shared header changes, `rebuild/include/engine/CThingSearchTools.h`, with three add-only flattened-branch opt-ins (S2_CST-1).
- 2 landed rows change, both at or above 0x00840000: 0x00986E30 and 0x00947780.
- There are no `reloc_bindings.tsv` changes and 2 tracker moves.
- 6 of the 8 candidates are held. OBJEQ passes for 7 of them, but landed callers define the same PDB names with other bodies (S2_CST-2, S2_CST-3, S2_CST-4).
- No row below 0x00840000 is edited, and no K02 / K02b / n13 address or row is touched.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_S2_CST_GATES_PASS` (`logs/land_check.log`).

## Rate (PILOT.tsv, 8 lines)
- **2 PASS, 6 HELD.**
- 7 / 7 class ports pass OBJEQ_RENAME on their own. The second check, below, keeps 2 of them.
- That check: no other landed object may define the new self with a different body. `logs/CALLER_COPIES.tsv` holds the comdat_cmp and the owner + caller link.

## Changes
| file | change |
|---|---|
| `engine/CThingSearchTools.h` | Flattened branch only. `FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_DECL` declares `GetPFirstThing<Filter,T>(const Filter&,T**) const`. `_ALLLEAFTHINGS_DECL` declares `GetAllLeafThings<T,Container,Filter>(const Filter&,Container&) const`. `_PEEKTYPELIST` declares the protected `PeekTypeList(long) const` (Ego_r / FableWin `IBE`, retail 0x0049C780). The `CClass` / `std::list` forward declarations now open for `PEEKCLASSLIST` or `PEEKTYPELIST`. Declarations only, no layout change. No includer defines the new names. |
| 0x00986E30 `GetPFirstThing<CFilter_Bind3<CThingFilter_IsNot, CThingFilter_IsCreatureType, CThingFilter_In2DRange>, const CThingAICreature>` | Was on the stand-in `CThingSearchToolsMethods` (`QAE`). Now `CThingSearchTools`'s own const member template (`QBE`). OBJEQ_RENAME with 1 map line. |
| 0x00947780 `GetAllLeafThings<CThingBuilding, vector<CThing*>, CThingFilter_HasTC>` | The same move (`QAE` -> `QBE`). Its list getter is rebound from the stand-in `?PeekTypeList@CThingSearchToolsMethods@@QAEPAUCThingList@@J@Z` to the PDB `?PeekTypeList@CThingSearchTools@@IBE...J@Z`, which is already bound at 0x0049C780 (the NF448 PeekClassList form, S2_CST-7). OBJEQ_RENAME with 2 map lines. |

Each row gains a full `// Leaf:` line and a `Name fix (PLAN3 S2_CST port)` note.

## Held (T3_ADD.tsv)
| rows | why |
|---|---|
| 0x008ADBA0, 0x008ADC30, 0x00939AF0 | The callers 0x008A8890 / 0x008A9C40, 0x008A8AF0 and 0x009395F0 define the PDB self **strongly**, as same-TU write-only stand-ins with selection 1. The owner + caller link gains a real LNK2005 (HEAD: 0). The callers have to be ported first. |
| 0x008ABDF0, 0x00982450 | The callers 0x008930F0 / 0x0097FEA0 emit pick-any copies of the PDB self whose body differs (comdat_cmp DIFFERENT): one name, two bodies. |
| 0x008AC5D0 | Coordinator checks 1 and 2 (S2_CST-4). The shared STLport `std::list` is required, and passes LEAFEQ. But 0x00894EC0 defines the self strongly, and 0x005064C0's `list<CThing*>::push_back` copy differs. |

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 2 staged sources, 0 gained warnings (both rows HDR_AS_HEAD) |
| regrade | 2 / 2 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| header equivalence (4b) | 409 includers; 2 differ, the kit rows only |
| rename equality | OBJEQ_RENAME PASS 2 / 2 (1 and 2 map lines) |
| pk_all | 0 NEQ gained |
| vtgate2 | no vftable objects |
| strong-definition pre-check | 0 clashes, 0 HEAD debt |
| owner link (7b) | 0 LNK2005 (HEAD 0), with the callers 0x00985440 and 0x00946F90 as OWNER_DEFINERS |
| residual-binder census | 0 |
| tracker | 2 moves, both in EXPECTED_MOVES: split_fixable -> agree_pdb |
| caller copies (by hand, `logs/CALLER_COPIES.tsv`) | 0x00985440 / 0x00946F90 copies comdat_cmp IDENTICAL to the respelt owners |

## Findings (`FINDINGS.tsv`)
- S2_CST-1: the opt-ins.
- S2_CST-2: the strong caller stand-ins, and the gate gap (6b reads only one direction; the link reads only declared definers).
- S2_CST-3: the pick-any caller copies.
- S2_CST-4: 0x008AC5D0 and the coordinator's checks.
- S2_CST-5: the two opt-ins the held rows need.
- S2_CST-6: the same check on the landed S2_TSE selves (3 DIFFERENT pick-any pairs).
- S2_CST-7: the PeekTypeList route.

## Landing
Independent of the other kits. It touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_CST \
      "land: CThingSearchTools gains flattened-branch opt-ins for GetPFirstThing, GetAllLeafThings and PeekTypeList, two template rows take their PDB selves (PLAN3 kit S2_CST)" \
      "PLAN3 N2 S2_CST: 1 header (add-only opt-ins, 409 includers equal), objeq_rename 2 / 2, 2 tracker moves, no table change; 6 rows held on caller copies (T3_ADD)."
