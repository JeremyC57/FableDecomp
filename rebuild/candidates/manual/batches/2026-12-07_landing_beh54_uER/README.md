# Landing BEH54 (2026-12-07): the thing_manager.obj persistence setters and the CMemoryDataOutputStream dtor emitters on the shared headers

Two runs land (6 rows); uGP and uCZ are held (`held_uGP`, `held_uCZ`).

| record | rows | kind |
|---|---|---|
| this (uER) | SetLevelPersistentScript 0x00523790, SetGamePersistentScript 0x005237F0 and SetGamePersistentSaveDataCompressed 0x00523910 move onto engine/NThingManager_CEntityRuntimePersistence.h (landing beh53's R522_7 leads). The made-up `?resize@CEntityScriptArray@...` line at 0x0052C6A0 is deleted: the rows now call STLport `vector<CEntityScriptInfo>::resize` out of line, the FableWin spelling the owner 0x00523CF0 already binds there. 1 hand rewitness moves `?resize@?$CArray@E@@QAEXIABE@Z`'s witness to 0x00BEC8D0. No header changed | port |
| `..._uMO` | NAnimationEvents::CManager::SaveBinary 0x006F92A0, CWorldMap::SaveWorldToBinaryFile 0x004FBDE0 and CDefinitionManager::Compile 0x009B08C0 move onto the shared headers and destroy the stream through the PDB `??1CMemoryDataOutputStream@@UAE@XZ` (0x00996B30). The made-up non-virtual `??1CMemoryDataOutputStream@@QAE@XZ` line is deleted; a census of 196 landed objects finds no other emitter. Add-only opt-ins in CWorldMap.h, CMapInfo.h, CRegion.h and CDefinitionManager.h (includer proof 1775 SAME) | port |

## Rulings
1. **R54-1, accepted (the R53-2 form):** each uMO object gains a pick-any `??_7CDiskFileWin32@@6B@` copy that vtgate2 reads BAD at slot 7 only.
   - The slot is `?GetPosition@CDiskFileWin32@@UBEJXZ`; the gate wants 0x0099ABD0's made-up self `@GetPosition_0099abd0@4`.
   - The slot list is identical to the copy HEAD's 0x006FA4E0 emits, which reads BAD the same way, so there is no new BAD content.
   - uGP fixes it.
2. **R54-2, ruled: the header-default route for uGP.**
   - CDiskFileWin32.h declares GetPosition out of line by default (the retail way: callers call it).
   - The body sits under an opt-in that only the owner 0x0099ABD0 defines.
   - This is not add-only, so every landed includer is regraded and shown identical to HEAD (R38-2 terms).
   - The ~25 objects that define the inline copy must be shown to no longer emit it.
   - The per-TU macro alternative (b) is rejected: it scatters the same fact over 25 rows.
3. **R54-3, not adopted:** the Ego_d PUB32 statics `UsingCompiledDefs` / `CreateCompiledDefs` / `CreateChecksums` (protected, CDefinitionManager) for
   the descriptive `g_bLoadBinaryDefinitions` / `g_bSaveBinaryDefinitions` / `g_bCheckDefDependencies` (0x013CA7D8 / 0x0138E188 / 0x0138E189).
   - One PDB set, no address, and the mapping of three names to three addresses is inference.
   - The globals stay as landed until an address-level second source exists (queued as a lead).

## Coordinator checks
- The four uMO headers are unchanged since the agent's worktree. The changes are add-only apart from the CompiledFileName retype in a new nested
  branch, which the hdrcheck2 / includer proof covers.
- land_check pre PASS; land 3 + 3, 0 held; the hand line was applied after the land and the hand-line gate confirms it.
- pk OK on both runs (0 NEQ).
- Witness OK: uER 3 of 3 rows paired; uMO 3 of 3, control 9 of 9.

Derived slot lines (uMO): the witness derived 6.
- 4 were applied (`..._uMO/DERIVED_TABLE_CHANGES_applied.tsv`):
  - CDiskFileWin32 slots 9-11 (GetLength / IsOpen / GetPathname).
  - CAFile slot 15 (GetFileInformation).
  - Each target is already agree_pdb under that spelling, and their tables read OK except R54-1's slot 7, which is a naming artefact of
    0x0099ABD0, not a layout error.
- 2 were skipped:
  - the `??_E` line (CONFLICT with the made-up scalar-deleting self at 0x004016B0);
  - GetPosition at 0x0099ABD0 (CONFLICT; uGP's job).

Tracker after the derived lines: exactly 1 move (0x0052C6A0 split_fixable → agree_pdb). agree_pdb is now 34,035.

## Notes
- 0x005239CD is an address inside RuntimeSaveEntities 0x005239C0, not a function: a boundary artefact (AGENT_NOTES). 0x00523790's caller comment is
  corrected.
- 0x005248B0 (LoadFromGameStateScript) gives a HEAD LNK2005 against 0x005237F0: not new (R52-1), queued.

## Open (`PRIORITY beh55`)
- uGP (R54-2).
- uCZ: the census of 30 row-local CCompressorZlib sources first, then the Decompress port at 0x00A3ABE0, the 7 slot lines and 0x00A3AB00's
  `_Retail` self.
- The 0x0099AA90 CDiskFileWriter::Write made-up self.
- The R522_7 leads 0x004AFB00 / 0x004C7CF0.
- 0x005248B0.
- BEH50's eight vftable leads.
- The 0x00859A20 FinishAction callers.
- The older queue lines, the scope-4 leads, and the pool (57).
