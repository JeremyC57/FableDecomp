# runs/openphotojournal (agent DEF, 2026-12-06, round six): 0x0055DDF0 respelt to CTCPhotojournalCapture::OpenPhotojournalCapture (NAME_FIXES PRIORITY def5)

land_scripted run dir, 1 row, worktree 478e3f6186.
- **0x0055DDF0:** HEAD's free __fastcall stand-in `?CEditInputProcessCopyPaste_AddToInterface@@YIXPAVCEditInputProcessCopyPaste@@@Z`
  (a propagated catalog label) re-authored on engine/CTCPhotojournalCapture.h with the landed _OPENPHOTOJOURNALCAPTURE opt-in:
  `DiscardScreenShot = false; CreateScreen();` (9 bytes, `mov byte ptr [ecx+10h],0 ; jmp 0x0055DC00`). Name: Ego_r.pdb 0x005D7190
  `?OpenPhotojournalCapture@CTCPhotojournalCapture@@QAEXXZ` (one PDB: used as proven, ONE_PDB).
- **Table:** delete the stand-in `?AddToInterfaceBase@@YIXPAVCEditInputProcessCopyPaste@@@Z 0055dc00` (witness 0x0055DDF0, its only
  emitter); add `?CreateScreen@CTCPhotojournalCapture@@AAEXXZ 0055dc00` (witness 0x0055DDF0; the landed 0x0055DC00's Leaf).
- **Binders:** no landed row binds 0x0055DDF0. Its caller CPlayer::InitModeTakePhotojournalScreenshot 0x00636A80 (held in b14) is
  graded in batches/b15, BEST AFTER this run and runs/removefrominterface.
- **Tests:** tests/0055ddf0_test.cpp, a new behaviour test without inline asm (HEAD's used `__asm`); keeps the PassPattern OK_0x0055ddf0.
- **Catalog:** relabel.tsv (was CEditInputProcessCopyPaste::AddToInterface).
- **Tracker:** 0x0055DDF0 agree_unverified -> agree_pdb and 0x0055DC00 split_fixable -> agree_pdb (EXPECTED_MOVES.tsv).
- **land_check pre:** PASS (lc/r6_openphotojournal).
