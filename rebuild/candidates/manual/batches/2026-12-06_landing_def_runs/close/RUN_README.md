# runs/close (agent DEF, 2026-12-06): 0x0066E73D respelt to NHeroInformationScreens::CManager::Close (NAME_FIXES_QUEUE land1116gn)

land_scripted run dir, 1 row. Worktree 70e46677ca for compiles.
- **Row:** the landed row defined the stand-in `?M@C0066e73d@@QAEXXZ` (catalog _global::SetMemberConst_0066e73d). rows/0066e73d.cpp defines
  `?Close@CManager@NHeroInformationScreens@@QAEXXZ` (Ego_r.pdb S_GPROC32 in hero_information_screens_manager.obj, 5 bytes, + FableWin.pdb
  0x02114280) on engine/NHeroInformationScreens_CManager.h (_LAYOUT + _REGIONLOAD: Close declared, the open flag at +0x34 that FableWin's
  inline IsOpen reads). tests/0066e73d_test.cpp: a behaviour test (clears +0x34 only); it keeps the manifest PassPattern OK_0066e73d.
- **Binders:** the one table line, ?Close@CManager@NHeroInformationScreens@@QAEXXZ 0x0066E73D witnessed by CWorld::PrepareForLoad 0x004A0220,
  already has the new spelling: no binder edit, no table change. The caller CWorld::EACloseInGameMenu 0x00629D60 is in the agent's batch
  payload (batches/b11), to land after this run.
- **Catalog:** relabel.tsv 0x0066E73D -> NHeroInformationScreens::CManager / Close.
- **Tracker:** EXPECTED_MOVES.tsv: 0x0066E73D split_fixable -> agree_pdb.
