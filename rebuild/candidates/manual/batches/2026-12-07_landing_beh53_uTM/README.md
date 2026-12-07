# Landing BEH53 (2026-12-07): the thing_manager.obj chain as one Option S unit (uTM); supersedes the held uLU

uTM lands (16 rows). It replaces the uLU run held at landings beh51 / beh52 (`..._beh51_uCS/held_uLU`, `..._beh52_uNG/held_uLU`), which keeps
no stand-in now.

| record | rows | kind |
|---|---|---|
| this (uTM) | The thing_manager.obj owner 0x00523CF0 holds the real bodies of RuntimeSaveEntities 0x005239C0, SaveThingsOnLevelReadyForUnloading 0x005252B0, OnLevelsUnload 0x00525CD0 and OnLevelUnload 0x00525D90, in retail order on the shared headers; those four become Option S thin rows. The thunk 0x005271B0 (`??_9@$BKM@AE`, the landing beh52 helper form) and 0x004FEEC0 ride along. Nine owner includers have unchanged sources and gain an alternatename block in their tests. Add-only opt-ins in CThingManager.h, NThingManager_CEntityRuntimePersistence.h, CThing.h, CClassFactory.h and CQuestManager.h. T3 nf310 / nf306 / nf311 / nf420 retired; 1 replace (SavePersistentState → RuntimeSaveEntities) plus uLU's lines; 1 hand rewitness; relabel | port |

SaveThings was the hard row. VC7.1 expanded `toDelete.push_back` in place (365 bytes against retail's 312) until the loop used FableWin's own
prologue, the VC6 for-scope idiom `if (false) {} else for` (GOTCHAS hand3c); every other body in the unit stays EQ. The retail lengths are
0x005252B0 = 312 and 0x00525CD0 = 179.

## Rulings
1. **R53-1, accepted:** one object of the unit plus 0x004FEEC0 and 0x005271B0 links clean, and the run retires HEAD's real LNK2005 between the
   owner and 0x005239C0. Thin rows that include the owner fail to link with each other by construction: that is the Option S convention
   (GOTCHAS 528), since those rows are not separate retail objects. R52-1 is about distinct objects.
2. **R53-2, accepted:** the four thin rows emit the owner's HEAD BAD `??_7CCompressorZlib@@6B@`, byte-identical; no new BAD content.
3. **R53-3, accepted:** the 9 test-only includer rows, and the two stale T3 pulls nf311 / nf420 (both rows were already thin rows of the
   ported owner).
4. **R53-4, waived (R50-4 + R-WFB1-AMBIG):** the post pk gate listed 45 gained copies at table addresses in the four thin rows.
   - The NEQ ones (`_Rb_global<bool>` `_M_increment` / `_M_decrement`, `vector<CCharString>::clear`) are the owner unit's HEAD debt. symeq
     shows each identical in the owner and all four thin rows (`evidence/symeq_gained.txt`, `DEBT.tsv`).
   - The `??_GCCharString` lines are EQ_AMBIG, each with an equal-length EQ target.
5. **Coordinator table change:** the post witness control did not reproduce two table lines. They bound the made-up `?SaveThingList@` spellings
   (`CRetailVector` / `CRetailPtrVector` stand-in types) to 0x00521EB0, whose PDB name `SaveEntitiesToScript` is already bound; their witnesses
   0x00522600 / 0x00522880 are owner-unit rows that no longer emit them. Both made-up second spellings were deleted
   (`COORDINATOR_TABLE_CHANGES_applied.tsv`), the witness reran clean (30 of 30), and 0x00521EB0 moved split_fixable → agree_pdb.

## Coordinator checks
The five headers are unchanged since the agent's worktree; all changes are add-only (45 lines). land_check pre PASS; land 16, 0 held; the hand
line was applied after the land, and the hand-line gate confirms it. pk as ruling 4. Witness OK after ruling 5.

Derived slot lines: the witness derived 7 compressor slot lines (CACompressor / CCompressorZlib) from the `??_7CCompressorZlib` model that reads
BAD at HEAD (ruling 2). Their parameter spellings could carry that model's errors, and one conflicts with a `_Retail` self at 0x00A3ABE0, so none
were applied (`DERIVED_skipped_bad_vftable.tsv`; queued).

Tracker: exactly 5 moves (`EXPECTED_MOVES_ALL_coordinator.tsv`):
- 0x005239C0, 0x005252B0 and 0x00525CD0 to agree_pdb.
- 0x005271B0 to agree_std.
- 0x00521EB0 to agree_pdb (ruling 5).

agree_pdb is now 34,033.

## Open (`PRIORITY beh54`)
- The made-up `??1CMemoryDataOutputStream@@QAE@XZ` still emitted by three rows.
- The five R522_7 re-port leads.
- The CCompressorZlib vftable model and its 7 slot lines.
- BEH50's eight vftable leads.
- The 0x00859A20 FinishAction callers.
- The older queue lines.
- The scope-4 leads.
- The pool (57).
