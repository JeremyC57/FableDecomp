// CEnginePrimitiveManagerStaticMeshesBase::SetupStaticBlocksBlankTextures(C3DPrimitive2& mesh_prim, CEngineInternalPrimitiveStaticMesh& prim, C3DTextureStages& stages, const C3DMeshMaterial* material, bool* already_set_up) -- give every static block of a mesh primitive the texture bank's BLANK textures (used while the real ones are not wanted): if the primitive already recorded this texture-bank frame and these stages, report *already_set_up = true; otherwise pick block 0's blank diffuse (stage active; type of the material's diffuse graphic, opaque when it has none) and blank bump (type of its bump graphic, TEXTURE_TYPE_BUMP when none), copy both to every later block, record the frame and the stages, and return true
// Leaf: ?SetupStaticBlocksBlankTextures@CEnginePrimitiveManagerStaticMeshesBase@@AAE_NAAVC3DPrimitive2@@AAVCEngineInternalPrimitiveStaticMesh@@AAVC3DTextureStages@@PBVC3DMeshMaterial@@PA_N@Z
// Inline-budget: FABLE_FORCEINLINE on CGraphicDataBank::PeekGraphicInfoFrame -- retail expands it at both uses (0x00BA4AB6 / 0x00BA4B48); plain `inline` leaves two calls (267 bytes) once it is used twice.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BA4A40, 463 bytes (+1 int3 pad), private `__fastcall` whose `this` is never read
//   (ecx untouched), five stack arguments, `ret 14h`. Only caller: SetupStaticBlocks 0x00BA50A0.
// Name: Ego_r.pdb (0x00A5A8A0) and FableWin.pdb, same mangled name as the Leaf line.
// Callees: CGraphicDataBank::GetBlankTexture(ETextureType) const 0x009FD150 (the only call). Everything else is inline in retail:
//   C3DMeshInfo::PeekTextureBank (mesh info +4 -> bank +0x3D4), CResourceBank::GetCurrentFrame (+0x194 of the graphic bank),
//   C3DPrimitive2::GetRecordedFrame / PeekRecordedTextureStages / SetRecordedFrame / SetRecordedTextureStages (+0x7C / +0x6C),
//   C3DTextureStages::operator==, C3DMeshMaterial::GetDiffuseMapBankIndex / GetBumpMapBankIndex (+0x10 / +0x14),
//   CGraphicDataBank::PeekGraphicInfoFrame -> PeekGraphic twice (the branchy bounds test, then the cmp/sbb/and select),
//   CGraphicInfoFrame::GetTextureType -> CGraphicInfo::GetTextureType (+0xC, then +0x1C).
// Headers (overlay opt-ins, hdr/README.md): FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSTATICMESHESBASE_BLANKTEXTURES (the private
//   declaration), FABLE_RETAIL_C3DTEXTURESTAGES_EQUALS, FABLE_RETAIL_C3DPRIMITIVE2_RECORDEDSTATE, FABLE_RETAIL_CGRAPHICINFO_TEXTURETYPE.
// Shape: the frame is homed in the dead `prim` argument slot ([esp+10h]) and the first block in the dead `already_set_up` slot
//   ([esp+24h]); `texture_type` is declared (with its default) BEFORE the material's bank index is read -- that order puts the
//   material in ecx / edx and the type in eax (`mov ecx,[esp+20h] ; mov edi,[ecx+10h] ; xor eax,eax`, 0x00BA4AA9). A graphic index
//   past the list still dereferences the null frame (0x00BA4B17 `xor eax,eax ; mov ecx,[eax+0Ch]`), as the original does. The
//   block loop reloads StaticBlocks each iteration (GetStaticBlock) and reads the first block's textures through the reference.
// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp"
