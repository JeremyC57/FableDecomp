// CEnginePrimitiveManagerStaticMeshesBase::SetupRenderModeShadersAndConstants(ERenderPassType pass, const C3DMeshMaterial* material, CEngineSubPrimitiveStaticMesh& sub_primitive, C3DTextureStages& texture_stages, long mipmap_level, unsigned long* shader_flags, bool* render_degenerate_triangles) -- pick and apply the vertex / pixel shaders, shader constants, extra texture stages and pass-specific render states for one static-mesh sub-primitive; always returns true
// Grade: RELOCATION_MATCH (wfB3d) -- what closed it: the BODIES of GetReflectionTexture / Get2DAlphaMaskTexture are in the TU (c2 reads same-TU callee bodies for address capture, LESSONS_wfB5): neither touches its bool& parameter, so the shared flag `tinted` is no longer aliased and its definition is `setne byte ptr [esp+10h]` (0x00BA23C0) with retail's schedule; plus 18 + 1 dead release asserts (below).
// Inferred: 18 dead release asserts at the top of the row (FABLE_RETAIL_ASSERT(material), fable_assert.h dead arm) + 1 in GFDebugPDynamicCast (overlay opt-in FABLE_RETAIL_GFDEBUGPDYNAMICCAST_ASSERT, FableWin size gap = one ASSERT). The row count 18 is FITTED (only value that matches: 0..26 swept, 17 / 19 leave 4 / 1 bookmark load orders wrong; FableWin's row gap suggests ~3); they emit no bytes and act only through c2 record ids (bookmark test/or and load order of the 34 inline SetRenderState expansions).
// wfB3 statement-shape facts (each EVIDENCED by retail bytes, see NOTES.md): the last two passes are two arms with the whole body duplicated (0x00BA45CF..0x00BA4672);
//   cases 16/17/18 fetch `mask` before the texture_stages stores (0x00BA3214 / 0x00BA3555 / 0x00BA399A); case 5 copies the camera window by value (BRX at +8 of a 16-byte slot,
//   0x00BA275E) and passes a named filter-mode local to the two filter setters (0x00BA27BD..0x00BA2840; name `filter_mode` made up); CArray::operator[] through begin()
//   (FABLE_RETAIL_CARRAY; 0x00BA248D `mov ecx,eax`); the bool out-flag of GetReflectionTexture / Get2DAlphaMaskTexture is the tint flag itself (retail +10h holds the setne and all nine
//   address-takes; neither callee reads or writes the flag, so behaviour is unchanged). FITTED (grading only): the four named floats left/top/right/bottom next to the by-value window; the name `tinted`.
// Retail: Fable.exe 0x00BA2350, 9632 bytes (+ 18-entry jump table 0x00BA48A8, entry 14 = 0), private thiscall, `ret 1Ch`, esp frame sub esp,0B0h.
// Identity: Ego_r.pdb / FableWin.pdb ?SetupRenderModeShadersAndConstants@CEnginePrimitiveManagerStaticMeshesBase@@AAE_NW4ERenderPassType@@PBVC3DMeshMaterial@@AAVCEngineSubPrimitiveStaticMesh@@AAVC3DTextureStages@@JPAKPA_N@Z; caller RenderMeshPrimitive 0x00BA5260.
// Callees: CShaderRenderManager::ApplyVertexShader 0x00988020 / ApplyPixelShader 0x00988140 / SetUserVertexShaderConstant(KMMMM) 0x00989B00 /
//   (K,C3DVector,M) 0x00989A60; CEngineLightingManager::SetupShaderPointLights 0x00B44F20 / UpdateGlobalLightingStates 0x00B46C80 /
//   SetupShaderSpotLight(CMatrix3x4) 0x00B47390; CEngineShadowRenderer::SetupShadowFuncRenderStates 0x00B4FC40; CEngineScreenEffectOutlineGlow::
//   SetupDepthBufferTransform 0x00B89070; CEnginePrimitiveManagerMeshBase::GetReflectionTexture 0x00BA9830 / Get2DAlphaMaskTexture 0x00BA9A70;
//   CEnginePrimitiveRenderUtil::SetupOutlineSmoothStencilStates 0x00BEFD90 / SetupOutlineSmoothAlphaStencilMaskStates 0x00BF01E0 /
//   SetupOutlineStencilStates 0x00BF0740 / SetupOutlineFillStates 0x00BF0B20 / SetupOutlineSmoothFillStates 0x00BF2240; __ftol2 0x00BFEA70;
//   IDirect3DDevice9::SetTexture (+0x104, inline AttachTextureToStage).
//   CEnginePrimitiveRenderUtil::SetTextureFactor / ApplyPixelShader / SetupBlankTextures / DisableTextureFiltering / Set2DAlphaMaskTextureMode /
//   GetCurrent2DAlphaMaskInfo; header opt-ins in hdr/README.md.
// Retail-asm: (same-TU RenderMeshPrimitive 0x00BA5260, not this row) 0x00BA5519..0x00BA5533 `fld [ebp-2Ch] ; fsub [ebp-14h] ; fistp dword ptr [ebp-20h] ; fild [ebp-20h] ; fadd [ebp-1Ch] ; fstp [ebp-30h] ;
//   mov eax,[ebp-2Ch] ; cmp eax,[ebp-30h] ; jne ; inc dword ptr [ebp-20h]` = the shared engine/GFFloatToLongFloor.h helper (the mipmap size
//   floor inside the expanded GetAppropriateMipmap). Per-site attempts table (ASM_RULES 30 + 10): NOT built yet (row parked, see NOTES.md).
// Leaf: ?SetupRenderModeShadersAndConstants@CEnginePrimitiveManagerStaticMeshesBase@@AAE_NW4ERenderPassType@@PBVC3DMeshMaterial@@AAVCEngineSubPrimitiveStaticMesh@@AAVC3DTextureStages@@JPAKPA_N@Z
// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp"
