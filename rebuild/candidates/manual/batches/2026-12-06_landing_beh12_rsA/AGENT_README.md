# runs/rsA -- PRIORITY beh10 / beh11 respells for the Clean family + the LightWorkCandle slot (agent BEH12, HEAD c566cd6a43)
land_scripted run dir, with TABLE_CHANGES.tsv (1 delete, 1 replace) and RENAME_MAP.tsv (binder 0x00917B50, land_check post 5b). No header change.

| row | orig -> rows | kind |
|---|---|---|
| 0x00917AF0 ?InitStateGroup@CAIStateGroup_CleanHouse@@MAEXABVCWorld@@AAVCThingAICreature@@@Z | row-local pad class (UAE, CAIBrain& signature, made-up members) -> member of CleanHouse.h's landed _VIRTUAL_MODEL (Clean.h members), GetTC through CThing.h GETTC_EXPANDED (landed 0x009365E0 form) | rename + **port** |
| 0x00946630 ?ShouldBeLit@CAIStateGroup_LightWorkCandle@@MBE_NXZ | free stand-in on local struct S -> member of LightWorkCandle.h's landed _VIRTUAL_MODEL; PeekWorld() (CAIStateGroupBase.h _PEEK + _PEEK_PROTECTED) .PeekGameTimeManager() (CWorld.h) .IsDay(); callee @GetS_946630@0 -> 0x008FCFA0's self (TABLE delete) | rename + **port** |
| 0x00917A10 ?IsRunnable@CAIStateGroup_Clean@@MAE_NXZ | UAE -> MAE: one access label in the row-local model | rename |
| 0x00917B50 (binder) | the row-local base model's IsRunnable protected, so the base call binds MAE (TABLE replace + RENAME_MAP) | rename (binder) |

## Gates
| gate | result |
|---|---|
| vland --recheck-landed, STRICT_LEAF=1, non-strict headers (logs/vland_new_nonstrict.log) | 4 RELOCATION_MATCH, test PASS x4; no RELOC_IDENTITY / RELOC_CONFLICT |
| same, STRICT_HEADERS=1 on the final four rows (logs/vland_new_strict.log) | 0x00917AF0 / 0x00946630 RELOCATION_MATCH PASS; 0x00917A10 / 0x00917B50 HEADER_POLICY, as their unchanged HEAD row-local models (ruling 4, RN-DEF3-3: not worse) |
| objsec / symsec HEAD v new under self old -> new | 0x00917A10, 0x00917B50 (+ the RENAME_MAP name): ALL_EQ. 0x00917AF0 leaf sha 9f1ed56d0d4c = HEAD (gains the GetTC inline COMDATs, as 0x009365E0). 0x00946630 leaf sha 5c825dacb7aa = HEAD, relocation GetS_946630 -> PeekWorld (gains NOADDR PeekGameTimeManager) |
| pk_all (PK_new.tsv) | 0 NEQ x4 |
| vtgate2 (../vtgate_runs.txt) | no object emits a ??_7 (GATE2 OK x4) |
| tracker (trksim) | exactly EXPECTED_MOVES.tsv (3 rtti_identified -> agree_pdb); the binder does not move |
| land_check pre (../../lc/rsA.log) | screen OK; stops at the claim check. holds.py: none; orig/ == repo x4 |
