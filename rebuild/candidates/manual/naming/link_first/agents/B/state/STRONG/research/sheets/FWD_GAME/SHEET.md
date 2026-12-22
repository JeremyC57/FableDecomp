# FWD_GAME: the `_Forward` stubs of the game code, and CFileInstaller::CActiveFile::OnReadFinished
(SR17, reading only: nothing compiled. Drafts are NOT compiled. Why: every row below defines the same C symbol `_Forward`, a hidden LNK2005.)

## Names (full spellings in rows.tsv)
- 00558b00 ~list<EGameAction>: FableWin 022B3DB0 (one PDB name set). 008fe93b ~CAIStateGroupInfo: FableWin 02B1E425 (one PDB name set).
- 0058a724 CTCInventory::ConstructStyleCardsScreen; 005bcf4c CTCInventoryBase::SetQuestPersistFlagForAllItems; 005bca05 SetQuestPersistentFlagForItems (protected); 00661a60 CThingCreatureBase::Save;
  00815870 CTCHitLocations::GetPCombatFirstHitLocationPosInside, the const overload; 00a44610 ~CASuspendableProcess; 009c3510 CFileInstaller::CActiveFile::OnReadFinished: each Ego_r + FableWin; Ego_r sizes 5 / 5 / 65 / 5 / 5 / 5 / 25.
- 00a155c0 CNavigatorQueueManager::RemoveNavigatorFromQueue: Ego_r 00B82AB0 (5 bytes) + FableWin 031C9A70; labels_naming_wave1 has the same name. NOT list::remove_if: that forwarder is 00a17090.

## Rows to edit (14)
- 00558b00, 008fe93b, 009c3510: thin rows of 00558660, 0121f86f, 009c53a0, whose present objects define the function pick-any.
- 0058a724, 005bcf4c, 005bca05, 00661a60, 00815870: whole files, drafts/.
- 00a155c0: draft, strong. The three unit owners that call it get the declaration: 00a1cc30 (one define), 00a1cb40 (draft; local model), 00a1a150 (draft, on the shared header). The thin rows 00a1ceb0, 00a1e370, 00a21640 (of 00a1cc30) and
  00a224d0 (of 00a1cb40) have no edit but must be regraded; their pick-any copies of the function go away.
- 00a44620: draft. The base class loses its declared destructor, so the unoptimised body refers to the compiler-made one; `#pragma optimize("", on)` as the last line lets that one come out as a single jmp. 00a44610: thin row of it.
- Headers, add-only except one line: drafts/NInventory_CTCInventoryBase.h.add.txt (also CCategory.h), drafts/CNavigatorQueueManager.h.edit.txt (the other includers do not define the opt-in and see the present text).
- 005bca05 00a1cb40 00a1cc30 00a1a150 00a44620 are claimed for B already.

## Settled: do not decide again
- No test edit: the tests only print their PASS line.
- 005bcf4c / 005bca05 use the define set of the landed neighbour 005bd328 plus two small declaration opt-ins. The branch FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22 declares both functions already and has the same
  `Categories` member; it is the second way if the opt-ins collide (CCategory still needs its one declaration).
- 00558aa0 (callee of 00558b00) is not edited; the thin row uses the binding of 00558660.
- 00c3b650 (the other old ?OnReadFinished@CActiveFile@@) is A's.

## Other sheets
- 00a1cc30 is named as a definer in PLACEMENT_2 and TREE_ITER_NE, without an edit there.

## Follow-ups, not in this kit
- 00558b30 binds 00558aa0 as ??1CKeyList_00558b30; 0083d800 binds 006a4ba0 as public (UAE, the self is MAE); 005bc7a6 self says CCategory_Retail; 00a44a40 and 006c2e90 bind 00a44620 under two other names.
- 00711b50, 004b9e60, 00a17090 are 5-byte jumps to landed `list::remove_if` bodies: those bodies look like STLport's `_S_remove_if` (as `_S_sort` 006f3a30), the jumps like `remove_if`. Affects 00a16eb0; name question for the family.

## Read or inferred
- Read: retail bytes, sources, headers, PDB name sets, landed callers. Inferred: that VC7.1 tail-jumps in every draft; that 00a44620 keeps its 62 bytes and emits ~CASuspendableProcess optimised.
- If 00a44620 fails: leave it as at HEAD and define 00a44610 alone, as an empty destructor of the derived class. That one stores a vtable, so it needs a ruling: hand it back.

STATUS: READY TO TRY (00a44620 + 00a44610 is the one with a shape question; the other twelve edits do not depend on it)

## Check against the present HEAD (SR26)
- Every retail caller and class-table slot of the nine homes follows: 0041e6d3 (0058a724), 004b1d30 (005bcf4c), 008304a0 and two table slots (00661a60), 006ad700 (00815870), 0122a20a (008fe93b), 0088bbe0 and 00cdd4c0 (00a44620) bind the
  final names already; the five callers of 00a155c0 are in the sheet.
- Corrected: 00a1a150 and 00a44620 had new local models of classes that have a header (local_models.py refuses that); both drafts use engine/CNavigatorQueueManager.h and engine/CBaseClassNonCopyable.h now.
- Three header opt-ins are new (CNavigatorQueueManager.h, NInventory_CTCInventoryBase.h, CCategory.h; the lines they stand next to are unchanged). No source, header or table line changed under the sheet, no row is held.
- FWD_LIGHTNING (2 rows, no common row) may ride in this kit after B_SH_RANGEHOMES_1 has landed.
CHECKED AT 5af3fec296
