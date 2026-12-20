# B_FOGSET_1: CShaderRenderManager::SetFogTransform / SetFogColour take their PDB spellings, and their caller binds them (group-1 collision and two unresolved bindings cleared)

B1 (account B) link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_FOGSET_1.tsv`, `logs/edits.patch`). Built at a97afc01b5. Gated at a97afc01b5: `KIT_B_FOGSET_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00988600 `?SetFogTransform@CShaderRenderManager@@QAEXABVC4DVector@@@Z` (was `?SetFogColour@CShaderRenderManager@@QAEXPAVCRGBFloatColour@@@Z`), 0x009886C0 `?SetFogColour@CShaderRenderManager@@QAEXABVCRGBFloatColour@@@Z` (was `?SetFogColour@CShaderRenderManager@@QAEXPAVCRGBFloatColour@@@Z`).

**Headers.** none

**Rows.** 0x00988600 and 0x009886C0 both defined ?SetFogColour@CShaderRenderManager@@QAEXPAVCRGBFloatColour@@@Z strongly (padded local models with a pointer parameter; group-1 collision, LNK2005). The member each one is follows from its field and flag (engine/CShaderRenderManager.h: FogTransform +0x370 with the two fog-transform update flags; FogColour +0x1BC with UPDATE_FLAG_FOG_COLOUR) and from the caller's binding. Both now compile on the shared header (FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER for the class variant that carries the UPDATE_FLAG enum) and grade MATCH.
**Binding row 0x00B47630** CEngineLightingManager::SetupDefaultFogStates (in band, not on B_LIST) declared the callees on a row-local CShaderRenderManager model with pointer parameters and bound ?SetFogTransform@CShaderRenderManager@@QAEXPBVC4DVector@@@Z / ?SetFogColour@CShaderRenderManager@@QAEXPBVCRGBFloatColour@@@Z, which no row defines. Per main's preference (11:05) and A's ship check, its row-local models (C4DVector, CRGBFloatColour, CThemeChannel, CMatrix3x4, CEngineCamera, CShaderRenderManager, CShaderConstantBlock, CEngineLightingManager) are replaced by the shared headers (the opt-ins of the landed sibling 0x00B451D0 CalculateFogTransformMatrix, plus FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER); the fog-parameter store is the header's inline SetPixelShaderConstant(3, ...). The code is unchanged (LEAFEQ, RELOCATION_MATCH as at HEAD).
**Split.** The former third row 0x00988320 (SetCameraPos) and its caller 0x00B2FC50 landed first as B_CAMPOS_1 (25f2b8b89f); this kit is built on top of it.
**Finding (comment only, not changed).** engine/CShaderRenderManager.h line 560 (the default class variant) comments `void SetFogColour(const CRGBFloatColour&); // 0x00988320`; 0x00988320 is SetCameraPos (B_CAMPOS_1) and SetFogColour is 0x009886C0 (this kit).
**Home changes:** none. **Out of band:** none. **In band, not on B_LIST:** 0x00B47630 (binding row).
**Ownership.** Account B link-first (B_LIST group 1), producer B1.

**Link items cleared (2).** group 1 collision cleared: ?SetFogColour@CShaderRenderManager@@QAEXPAVCRGBFloatColour@@@Z loses both selves (0x00988600, 0x009886C0). Unresolved cleared: ?SetFogTransform@CShaderRenderManager@@QAEXPBVC4DVector@@@Z and ?SetFogColour@CShaderRenderManager@@QAEXPBVCRGBFloatColour@@@Z (0x00B47630) now bind the defined PDB spellings.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00988600 split_unknown -> agree_pdb; 009886c0 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CShaderRenderManager::SetFogTransform / SetFogColour take their PDB spellings, and their caller binds them (group-1 collision and two unresolved bindings cleared), 2 rows, 2 tracker moves (B1 kit B_FOGSET_1)`
- Body: `The shader render manager's fog transform and fog colour setters take their PDB spellings on the shared header instead of a pointer-parameter stand-in defined at two addresses, and SetupDefaultFogStates (now on the shared headers) binds them. Built at a97afc01b5: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
