# Landing c32x_k2 (2026-12-12): in-place run k2 of landing group C32XS

Agent C32X (Codex pass 32 regate), coordinator account A, landing group C32XS (land_cw.sh: session_kit/run_template.sh, land_check
pre / land / post). Agent README: AGENT_README.md.

## Rows (in place)

| address | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x008FCF60 | `?GetThingManager@CAIStateGroupBase@@IBEAAVCThingManager@@XZ` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x0091B890 | `??$for_each@U?$_List_iterator@PAVCTCPerceiveThing@@U?$_Nonconst_traits@PAVCTCPerceiveTh...` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x0091B910 | `??1?$_List_base@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@QAE@XZ` | LEAF_MISMATCH(?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x007F7E70 | `??R?$unary_negate@VCIsTriggerActivated@@@std@@QBE_NABQBVCThing@@@Z` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x007F7870 | `?FrameUpdate@CTCActivationReceptorBase@@UAEXXZ` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x006CE210 | `??0?$vector@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@QAE@...` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x006CE220 | `??1?$vector@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@QAE@XZ` | LEAF_MISMATCH(?OnReadFinished@@YIXPAUS@@@Z) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x006CE230 | `?reserve@?$vector@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std...` | LEAF_MISMATCH(?reserve@?$vector@PBVCThingCreatureBase@@U?$allocator@PBVCTh) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x006CE2A0 | `?_M_clear@?$vector@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@st...` | LEAF_MISMATCH(?OnReadFinished@@YIXPAUS@@@Z) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x006CE2B0 | `??$_M_allocate_and_copy@PAPBVCThingCreatureBase@@@?$vector@PBVCThingCreatureBase@@V?$al...` | LEAF_MISMATCH(??$_M_allocate_and_copy@PBQBVCThingCreatureBase@@@?$vector@P) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x0062E7E0 | `?push_back@?$vector@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@QAEXABQA...` | LEAF_MISMATCH(?PushBack_dword_0062e7e0@CRetailVector_dword@@QAEXABJ@Z) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x007304F0 | `??$random_shuffle@PAPAVCThingMarker@@@std@@YIXPAPAVCThingMarker@@0@Z` | LEAF_MISMATCH(??$random_shuffle@PAPAVCUnprovenElement_007304f0@@@std@@YIXP) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

## Notes
- Part of slice S1A: STL / stand-in re-authors (vector, list, for_each, random_shuffle, __find_if instantiations) that replace made-up
  helper names with the instantiations the rows emit. 0x008FCF60's test is ported (it called the old made-up helper and gave LINK_FAIL on
  the agent's first grade); it now links the row object. 0x006CE210 / 0x006CE220 are the vector ctor / dtor (see k1 Notes for the T3 lines).

## Coordinator's checks (land_check reports)
- screen ($L/k2): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XS done; no T3 line, live lock or open claim names any of the 12 rows
- results: RESULTS.tsv has one header and one line per row (12)
- stale: orig/ equals HEAD (24 files); head/payload.json equals a fresh payload for all 12 rows
- stale: HEAD graded into headwd/ and pk_all run on all 12 HEAD objects (pk_head_<addr>.tsv)
- lander: 12 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 12 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 12 rows): rows with a missing pair 0 of 12; control 4 of 4 table lines reproduced (0 through a slot), 0 not
(group) tracker against base.json: exactly the 29 expected moves; agree_pdb 34502, agree_std 5680

## Debt
- R-HOSTMODEL: HEAD's model-only tests kept unchanged (DEBT.tsv, one line per row that has one).

