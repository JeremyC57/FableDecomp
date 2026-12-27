**Problem.** `CPlayerGui` keeps its definition in a private static, `PGuiDef` (0x013B878C, both PDBs). Seven rows called it `g_PlayerGuiDef` with a made-up pointer type, the shared header declared it public, and the seven rows called `CDefinitionManager::GetDef<CPlayerGuiDef>` (0x0043FF30) by a wrong signature.

**Change.** %ROWS% rows:
- 7 member functions use the variable, `PeekGuiDef` and `GetDef<CPlayerGuiDef>` by their PDB names; the definition's members get their Ego_r.pdb names too. 0x00438770 0x00438990 0x00438A20 use the shared `CPlayerGui.h`. 0x004387F0 0x00438AA0 0x0043A080 0x0043A380 keep their own view of `CPlayerGui` and take the definition classes from the shared headers.
- the exit destructor 0x01228B70 defines the variable through the shared header; the initializer 0x0121A360 is a thin row that includes the exit destructor's text.
- 5 rows keep their text; the variable becomes private through the shared header.
