# runs/recentre (agent DEF, 2026-12-06): 0x006978C0 respelt to CGameCameraManager::RecentreCamera (NAME_FIXES_QUEUE PRIORITY def3)

land_scripted run dir, 1 row. Worktree 70e46677ca for compiles.
- **Row:** the landed row defined the propagated free function `?AskHeroQuestion@@YIXPAUS@@@Z` on a stand-in struct S (catalog
  CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion). rows/006978c0.cpp defines `?RecentreCamera@CGameCameraManager@@QAEXXZ`
  (Ego_r.pdb 0x006BE4C0 + FableWin.pdb 0x021FD460; Ego_r donor order TellEngineThatCameraHasMoved / RecentreCamera / GetInterpolatedCamera =
  retail 0x00697860 / 0x006978C0 / 0x006978D0, both neighbours landed) on engine/CGameCameraManager.h (FABLE_RETAIL_CGAMECAMERAMANAGER +
  _RECENTRECAMERA, landed in def3) and engine/NCameraModes_CBase.h _CYLINDER (the branch whose vtable puts Recentre at slot 16, `jmp
  [eax+40h]`; the default branch's VSLOTS block puts it at slot 11). tests/006978c0_test.cpp: the same behaviour, renamed.
- **Binders:** none. No table line or landed source names 0x006978C0 or either spelling; the caller CWorld::EACentreCamera 0x006295A0 is in
  the agent's batch payload (batches/b11), to land after this run.
- **Catalog:** relabel.tsv 0x006978C0 -> CGameCameraManager / RecentreCamera. **Tables:** none (the new body has no relocations).
- **Tracker:** EXPECTED_MOVES.tsv: 0x006978C0 agree_unverified -> agree_pdb.
