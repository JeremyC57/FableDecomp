# NF510 item 1: 0x013CAA28 CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass -- the last three g_pDriveManager binders (batch P5)

- P5 (ACCEPT, 3 rows, P4 form): 0x00407040 CUserProfileManager::DeleteProfile, 0x004A05C0 CWorld::SaveGameState, 0x004A2D70
  CWorld::LoadHeroStateInternal read the datum through `CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get()`. The stand-in spelling
  `?g_pDriveManager@@3UCDriveManagerPointer@@A` has no witness left: its table line is a `delete` (TABLE_CHANGES, witness 0x00407040
  in the run); three DATUM_WITNESSES lines.
- The datum does NOT close (the brief's expected agree_pdb does not hold): `?g_DriveManager@@3V?$CCountedPointer@VCDriveManager@@@@A`
  is still bound by 0x009A60D0 CSystemManager::Uninitialise (the S4 sub-shape, header lane: NF508) and by 0x0049E740
  CWorld::DeleteCheckPointSave (UND in its census object, `extern CCountedPointer<CDriveManager> g_DriveManager`; a binder the table
  never recorded). Tracker dry run: 0x013CAA28 split_fixable 3 -> 2 spellings, 0 status moves, 0 new splits.
- Route to close: 0x0049E740 in the P4 form (F510-1), then 0x009A60D0 (F508-5: header-lane CCountedPointer::Reset body opt-in, the
  row's counted-pointer port, then `Set(0)`); the g_DriveManager line then deletes.
