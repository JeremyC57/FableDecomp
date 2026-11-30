# NF511 item 1: 0x013CAA28 CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass -- 0x0049E740, its last unrecorded stand-in binder (batch P6)

- P6 (ACCEPT, 1 row, P4 / P5 form): 0x0049E740 CWorld::DeleteCheckPointSave reads the datum through
  `CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get()` instead of `extern CCountedPointer<CDriveManager> g_DriveManager`. One
  DATUM_WITNESSES line (PClass at 0x013CAA28, raw sha1 of the new row). No table change: the row's `g_DriveManager` binding was never
  in reloc_bindings.tsv (F510-1), and the line `?g_DriveManager@@3V?$CCountedPointer@VCDriveManager@@@@A -> 013caa28` keeps its only
  witness 0x009A60D0.
- Exact move: 0 tracker moves (0 changed recs). 0x013CAA28 stays split_fixable with 2 spellings: PClass and the 0x009A60D0
  g_DriveManager. The narrowing is in the objects: binders of g_DriveManager {0x009A60D0, 0x0049E740} -> {0x009A60D0}
  (definer link UNRESOLVED 2 -> 1).
- To close 0x013CAA28: 0x009A60D0 alone (F508-5, header-lane CCountedPointer::Reset route, not mine); its `g_DriveManager` table
  line deletes with it.
