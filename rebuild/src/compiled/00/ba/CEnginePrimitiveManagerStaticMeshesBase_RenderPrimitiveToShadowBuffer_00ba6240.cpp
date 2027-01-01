// CEnginePrimitiveManagerStaticMeshesBase::RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase& primitive) -- draw a static mesh's shadow mesh into the shadow buffer: skip disabled managers, primitives flagged 0x2000 and primitives without a shadow mesh; with shaders on and the render state captured, clip the shadow mesh's world-space sphere against the shadow caster volume, pick the LOD, fetch the mesh, then for every visible primitive set the colour-buffer depth-pack stage (technique 2), the shadow vertex / pixel shaders and the alpha test (transparent materials also get their diffuse texture at the mipmap they need) and draw its static blocks; finally release the stream, indices and textures
// Leaf: ?RenderPrimitiveToShadowBuffer@CEnginePrimitiveManagerStaticMeshesBase@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BA6240, 2937 bytes, thiscall `ret 4`, ebp frame (sub esp,2BCh), no EH frame.
// Identity: vtable 0x012A50DC slot 8; Ego_r.pdb 0x00A5D4E0 / FableWin.pdb 0x02E9FE30 (same mangled name).
// Retail-asm: 0x00BA6A6F..0x00BA6A89 `fld [ebp-1Ch] ; fsub [ebp-68h] ; fistp dword ptr [ebp-3Ch] ; fild [ebp-3Ch] ; fadd [ebp-44h] ; fstp [ebp-54h] ;
//   mov eax,[ebp-1Ch] ; cmp eax,[ebp-54h] ; jne ; inc dword ptr [ebp-3Ch]` = the shared engine/GFFloatToLongFloor.h helper (the mipmap size
//   floor inside the expanded GetAppropriateMipmap, as in the same-TU row 0x00BA5260); this row carries no asm of its own.
// Globals: NEngineInternal::GPRenderManager 0x01436E18, GPShaderRenderManager 0x01436E14, GPPrimitiveRendererSharedData 0x01436E78,
//   GPPrimitiveRenderer 0x01436E80, GPShadowRenderer 0x01436E60, GPCamera 0x01436EA0 (names: WellingtonGame Xbox PDB globals + the
//   same-TU row 0x00BA5260's source), GTopBitInByteTable 0x0143B990, DELTA_NOTIONAL_ZERO 0x0129BA3C.
// Same TU (EVIDENCED): retail compiled this row with the bodies of the three callees that receive &texture_stages visible above it
//   (SetupFirstTextures 0x00B9D670 landed, RenderMeshPrimitiveBlocksIndexBuffer 0x00B9E5B0 staged acctC_c19a, SetupStaticBlocks
//   0x00BA50A0 + its callee SetupStaticBlocksBlankTextures 0x00BA4A40 landed), so c2 knew the stages object is not captured: the
//   technique / ctor stores schedule around pointer loads (0x00BA66B8..0x00BA66D0 `xor edx,edx ; cmp esi,2 ; mov [ebp-8],edx ; ...
//   mov [ebp-0Ch],dl ; jne ; add ecx,32Ch`) and the UseBlankTextures stores move into the expanded mipmap / alpha-test code
//   (0x00BA696F, 0x00BA6B3A). With declarations only: DIFFER(2937v2937), 45 masked lines. The unit has all of them.
// Spellings: technique read before the C3DTextureStages declaration (EVIDENCED: retail drops the ctor's dead Diffuse = -1 store, an
//   address-taken local's store cannot pass a later pointer load); `mipmap = 0` before the stages (FITTED: store order mipmap, Bump,
//   UseBlank with the shared zero register dl); UseBlankTextures = false before the mipmap call (FITTED: store position 0x00BA696F);
//   the depth-pack constant as a C4DVector temporary built from a named const float (FITTED: retail loads MinWClamp first, copies it
//   with integer moves and stores X, Y, Z, W after the pushes; a named C4DVector gives the X store before the load); the
//   used_blank_textures flag in its own { } block round the SetupStaticBlocks call (FITTED: c2 frame packer puts it at ebp-2Dh as
//   retail; at function or loop scope it sorts first, ebp-1).
// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp"
