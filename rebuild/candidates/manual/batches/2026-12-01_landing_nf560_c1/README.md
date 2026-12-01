# NF560 landing (2026-12-01): three CGameScriptInterface class moves, three engine slot rows, and CThingMapManager::InitPos

The hand-back is in `pending/2026-12-01_nf560_handback/`. Rulings NF560-1..4 (with the coordinator's checks) are in BRIEF_NF_BATCH.md.
Batches: `_c1/` (this one), `_e1/`, `_s1/`. 7 pool rows plus an owner edit; agree_pdb 32,559 -> 32,566 (8 moves: seven to agree_pdb,
0x00B90390 rtti_identified -> split_fixable, a narrowing that SUMMARY counts as one more split until F560-10 lands). Landed with
`land_all.sh` against NF559's post rec dump; every stage passed on the first run, and S1's witness was re-run with the includer thin rows
0x00637B10 / 0x00637E70.

## Runs
- **C1 (3 rows):** 0x008A0A20 PlaySoundOnThing, 0x008A08A0 EntityStartScreamerSuperAttackThing and 0x00896D20 KickOffDeathScreen move
  onto engine/CGameScriptInterface.h + CScriptThing.h on NF558 B3's recipe and take their slot selves. 0x00896D20 also binds 0x005E4740
  as `?Activate@CTCQuestCompletionUI@@QAEXW4CompletionType@1@ABVCCharString@@_NABVCWideString@@2@Z` (Ego_r 0x008D6A50 pushes 3 and
  calls it at the same point); the stand-in `CTCQuestCompletionUIMethods` line is deleted and T3 nf291 0x005E4740 closes.
- **E1 (3 rows):** 0x00B9E8C0, 0x00B90390 (CEngineInternalPrimitiveOcclusionBase::ResetOcclusionInfo) and 0x00BB6D70
  (CEngineInternalPrimitiveParticleDecalGroup::Update) onto their engine headers; one HAND add binds the Update spelling to 0x00BB6D70
  from 0x00BBA1E0's vftable slot 5.
- **S1 (2 rows):** the Option S thin row 0x00637DA0 (CThingMapManager::InitPos) and its owner 0x00637FC0, whose text is reordered to
  retail address order for s_unit_check (same 37 functions and the same sorted disassembly).

## Not landed
13 rows header lane (F560-1..5, F560-8; HEADER_QUEUE), 0x008A9020 / 0x008A7F60 held (F560-6 / F560-7, NF562 pool). See HOLDS.tsv.
