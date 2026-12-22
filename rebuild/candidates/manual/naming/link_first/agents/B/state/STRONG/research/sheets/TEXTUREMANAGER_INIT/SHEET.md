# TEXTUREMANAGER_INIT (home 00a6b620)

## Names
- 00a6b620 std::vector<std::pair<unsigned long,unsigned long> >::vector(unsigned int): STLport 4.6 size constructor; its only caller sorts the same array with the landed std::sort<pair<ulong,ulong>*> 00a6c080, and both PDBs hold the vector type (read; the constructor itself is in no PDB).
- 00a6aaa0 CTextureManager::Initialise(const CArray<CTextureManagerPoolInfo>&): FableWin.pdb 03186960 and the class header; landed caller 00b3cb30 already binds it so (read).

## Rows to edit
- 00a6b620: recipe = explicit instantiation of the shared STLport constructor; strong -> pick-any (allowed: shared-header template).
- 00a6aaa0: recipe. New self; the row's own strong constructor copy goes; 00a6c080 gets its landed name.
- 00b3cb30: binds the new name already. No edit here; the row belongs to SR13's STREAMINFO group. No order needed.

## Settled, do not decide again
- No other landed row binds or defines either name under any spelling.
- Both recipes RELOCATION_MATCH in the wave 2 screen; the caller's copy equals the new home (objects on disk).
- The manifest label of 00a6b620 changes; 00a6aaa0 keeps its label.

STATUS: READY
