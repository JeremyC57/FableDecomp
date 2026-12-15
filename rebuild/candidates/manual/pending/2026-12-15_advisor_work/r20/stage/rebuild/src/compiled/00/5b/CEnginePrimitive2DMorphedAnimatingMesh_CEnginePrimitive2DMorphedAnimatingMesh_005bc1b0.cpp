// CEnginePrimitive2DMorphedAnimatingMesh::CEnginePrimitive2DMorphedAnimatingMesh(unsigned __int64, unsigned long, const vector<CEngineTextureMorph>&,
//   const set<CCharString>&, const C3DAnimationBlendState&, const C2DBoxF&, const C3DBoundingSphere&, const C3DOrientationInterpolator&,
//   EEngineInterpolationSet, unsigned char, CRGBColour) -- the inline header constructor, emitted by the CTCInventoryClothing compiland.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC1B0, 102 bytes: a COMDAT of the clothing object (0x005B9641's TU), between that TU's copies
//   0x005BC0D3 (~vector<CEngineTextureMorph>) and 0x005BC277 / 0x005BC29E / 0x005BC2D7 (the mesh-and-morph pair helpers), all byte-equal
//   to the 0x005B9641 object's copies (pk_all EQ); 0x005B9641 calls it at both primitive sites.
// Option S thin row (advisor kit r20, 2026-12-15): this address is produced by the parent's translation unit, included below, which emits the
//   constructor from engine/CEnginePrimitive2DMorphedAnimatingMesh.h (FABLE_RETAIL_CLOTHING_PRIMITIVE_CTORS_PASS33: "the original clothing
//   compiland emits both inline constructor definitions"). It replaces a row-local model that defined the constructor strongly, which
//   a real link of the parent row's pick-any copy turned into LNK2005 (kit r20 logs). No code of its own; edits go to the parent.
// Leaf: ??0CEnginePrimitive2DMorphedAnimatingMesh@@QAE@_KKABV?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@ABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@2@ABVC3DAnimationBlendState@@ABVC2DBoxF@@ABVC3DBoundingSphere@@ABVC3DOrientationInterpolator@@W4EEngineInterpolationSet@@EVCRGBColour@@@Z
// Flags: /Gr /Os
#include "../src/compiled/00/5b/CTCInventoryClothing_DrawPreparePrimitivesForRendering_005b9641.cpp"
