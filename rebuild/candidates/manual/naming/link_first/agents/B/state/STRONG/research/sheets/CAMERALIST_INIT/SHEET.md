# CAMERALIST_INIT (0069a010 InitManualCameraList, 0069a1a0 InitSpecialCameraList; also 0069d2b0)
## Problem
- Both rows define two noinline STAND-IN bodies in their own object: GetDef under a wrong name (0056d0c0) and vector<CDefPointer<const CCameraModeDef> >::_M_insert_overflow under the RIGHT name of 0069dbb0 (read). The second is a differing copy of a landed home already at HEAD: the linker could take the wrong body.
- 0069a1a0 also binds 0069cb80 (__copy) with a const first argument; the self of 0069cb80 and 0069a010 have PAV.
- 0069d2b0 has the self `?Destroy_0069d2b0@@YIXPAUCCountedPointer@@0J@Z`; its four callers 00699bf0 0069a010 0069a1a0 0069dbb0 bind `??$__destroy_aux@PAV?$CDefPointer@$$CBVCCameraModeDef@@@@@std@@...` (read). So those links are broken today.
## Names
- Own names of the two rows: right (both PDBs / FableWin.pdb), stay. 0056d0c0: see GETDEF_CCAMERAMODEDEF. 0069d2b0: STLport name; element type from its callers and from landed 0069dbb0; form of landed 00580a0b.
## Rows to edit (drafts, never compiled)
- 0069a010, 0069a1a0: port to the shared headers. Opt-ins and includes are those of sr/SR7/recipes/00698e40.cpp (same class, same GetDef, RELOCATION_MATCH), plus FABLE_RETAIL_CGAMECAMERAMANAGER_SETCAMERAMANAGERDEF_MODES (declares both methods), CCameraModeDef.h and the STLport opt-ins of the tattoo recipe 0071da70. GetDefName of the local model is GetInstantiationName (slot 10) in the header.
- 0069d2b0: the body stays; local class -> CDefPointer<const CCameraModeDef>, explicit instantiation (strong -> pick-any).
## What must hold after the compile
- The rows' copies of GetDef (0056d0c0, 108 bytes class), _M_insert_overflow (0069dbb0, 245 bytes), __copy (0069cb80), __destroy_aux (0069d2b0) and __uninitialized_copy (0069bfc0) equal their homes. All become pick-any copies in the two rows.
- Why visible bodies are needed: both row heads say that with bare declarations VC7.1 re-reads the def from the frame (254 bytes instead of 228). Do not go back to declarations.
## Fallback if a port moves
- Keep the local text and replace only the stand-in bodies: _M_insert_overflow by the text of landed 0069dbb0 with its helpers, GetDef by the text of engine/CDefinitionManager.h lines 324-334 as a member of CDefinitionManager with `<CCameraModeDef>` and `CDefPointer<const T>*`; in 0069a1a0 also pass `&def` and drop the const casts in erase.
- Then the copies must still equal the homes.
## Order and holders
- Land with or after GETDEF_CCAMERAMODEDEF (it gives 0056d0c0 its name; its sheet says LEAVE for these two rows). 0069d2b0 does not depend on it and may land alone.
- 0069a850 has the self `?SetCameraManagerDef@CGameCameraManager@@QAEXABUCDefPointer@@@Z`; its callers use the PDB type: follow-up (kit CAMERA_MANAGERDEF, not written).
- No claim lines exist for 0069a010 0069a1a0 0069d2b0 0069dbb0. Tests hold a copy of the row text: respell them with the rows.

STATUS: READY TO TRY (compile the 3 drafts; the STLport opt-ins of the two ports are a first guess)
