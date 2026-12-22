# GETDEF_CCAMERAMODEDEF
## Names
- 0056d0c0 ??$GetDef@VCCameraModeDef@@@CDefinitionManager@@QBE_NJPAV...: exact spelling in FableWin.pdb 0x0220B7B0 (one PDB, read); 00698e40 passes CCameraManagerDef::ZTargetMode and hands the result to PreparePendingMode(CDefPointer<const CCameraModeDef>) (read). Twins 0042aeda 0042b374 00512e60 00513160 006a3060 006f0ef0: told apart by the callers' def type.
- 00698840 ?PreparePendingMode@CGameCameraManager@@AAEXV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z: both PDB name lists (read). Self changes.
## Rows to edit
- 0056d0c0: sr/SR7/try/0056d0c0.cpp (matched there), explicit instantiation; strong -> pick-any. This clears the hold.
- 00698e40: sr/SR7/recipes/00698e40.cpp (RELOCATION_MATCH on the merged headers), binds both names above.
- 00698840 (no recipe): rename the local CDefPointer_CCameraModeDef to the template CDefPointer<const CCameraModeDef> with the same body, member private. its call to 0084d270 then takes the PDB form that 00698f50 binds already, ?AllocMain@CBaseInit@NCameraModes@@QBEPAVCBase@2@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z (reloc_bindings has the line; the self of 0084d270 stays, follow-up).
- 006988b0, 00698c30 (no recipe): local handle class (CDefPointer_CCameraModeDef, CCameraDefPointer) -> CDefPointer<const CCameraModeDef>; the call to 00698840 has the right name then.
## Leave
- 0069a010 and 0069a1a0 define a local GetDef under a wrong template argument ($$CBV..., one of them on CGameDefinitionManager). A plain respell would give a second, different copy of the home. They need a port to the CDefinitionManager.h body: sheet CAMERALIST_INIT.
- 0056be00, 00698d10 are right.
- 00698840 is also edited by CAMERAMODES_ALLOCMAIN; its drafts/00698840.cpp does both edits. Best land the two together.
## Settled
- Strong -> pick-any is allowed: no landed object defines the new name; the copy in 00698e40 is IDENTICAL.
- 00698e40 must not land without 00698840: it would call a name that no row has.
- Unclaimed: 00698840 006988b0 00698c30. The `camera` sheet of another reader does not list these rows.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY TO TRY (compile 00698840 006988b0 00698c30 with the template handle; the other two match)
