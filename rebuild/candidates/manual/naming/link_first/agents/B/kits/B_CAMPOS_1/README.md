# B_CAMPOS_1: CShaderRenderManager::SetCameraPos takes its PDB spelling and CEngineCamera::RefreshD3DTransforms binds it (wrong binding cleared; frees SetFogColour's PDB spelling for 0x009886C0)

B1 (account B) link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_CAMPOS_1.tsv`, `logs/edits.patch`). Built at 9ab3e1dfbd. Gated at 9ab3e1dfbd: `KIT_B_CAMPOS_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00988320 `?SetCameraPos@CShaderRenderManager@@QAEXABVC3DVector@@@Z` (was `?CShaderRenderManager_SetFogColour@@YIXPAVCShaderRenderManager@@PAXPBUColour@@@Z`).

**Headers.** none

**Why first.** B_LIST group 1 rows 0x00988600 / 0x009886C0 (kit B_FOGSET_1, parked until this kit lands) need ?SetFogColour@CShaderRenderManager@@QAEXABVCRGBFloatColour@@@Z for 0x009886C0, but at HEAD 0x00B2FC50 binds that spelling to 0x00988320, so the build's second-target refusal (respell_batch step 4, read from HEAD reloc_bindings) reverts them in one kit. This kit moves that binding to 0x00988320's own PDB name.
**Row 0x00988320.** Was the stand-in ?CShaderRenderManager_SetFogColour (a __fastcall free function on a padded struct). It is SetCameraPos (CameraPos +0x380, UPDATE_FLAG_CAMERA_POS, the camera position passed) and is now that member on the shared header engine/CShaderRenderManager.h (FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER for the class variant that carries the UPDATE_FLAG enum); MATCH.
**Out-of-band row 0x00B2FC50 (binding fix).** CEngineCamera::RefreshD3DTransforms (not on B_LIST) bound 0x00988320 as ?SetFogColour@CShaderRenderManager@@QAEXABVCRGBFloatColour@@@Z. It now declares SetCameraPos(const C3DVector&) (engine/C3DVector.h) and binds it; code unchanged (OBJEQ_RENAME, RELOCATION_MATCH as at HEAD); its now-unused local CRGBFloatColour model is dropped.
**Home changes:** none. **Out of band:** 0x00988320 (not on B_LIST; self respell, above) and 0x00B2FC50 (binding only).
**Ownership.** Account B link-first (B_LIST group 1 prerequisite), producer B1.

**Link items cleared (1).** Wrong binding cleared: 0x00B2FC50 -> 0x00988320 was ?SetFogColour@CShaderRenderManager@@QAEXABVCRGBFloatColour@@@Z (0x009886C0's PDB spelling), now ?SetCameraPos@CShaderRenderManager@@QAEXABVC3DVector@@@Z, 0x00988320's own. Unblocks B_FOGSET_1 (group-1 collision ?SetFogColour@CShaderRenderManager@@QAEXPAVCRGBFloatColour@@@Z, 0x00988600 / 0x009886C0).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00988320 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CShaderRenderManager::SetCameraPos takes its PDB spelling and CEngineCamera::RefreshD3DTransforms binds it (wrong binding cleared; frees SetFogColour's PDB spelling for 0x009886C0), 1 rows, 1 tracker moves (B1 kit B_CAMPOS_1)`
- Body: `The shader render manager's camera position setter takes its PDB spelling on the shared header instead of a free-function stand-in, and RefreshD3DTransforms binds it instead of SetFogColour's PDB spelling. Built at 9ab3e1dfbd: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
