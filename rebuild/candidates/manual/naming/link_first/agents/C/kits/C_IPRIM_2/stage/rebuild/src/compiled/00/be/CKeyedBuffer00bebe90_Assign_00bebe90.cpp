// CEngineInternalPrimitiveMorphInfo::SetHiddenMaterials(const std::set<CCharString>& hidden_material_names) -- take over the names and empty the per-material flags, which the next InitialiseHiddenMaterials builds again
// Leaf: ?SetHiddenMaterials@CEngineInternalPrimitiveMorphInfo@@QAEXABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BEBE90, 56 bytes.
// Identity: the spelling is in Ego_r.pdb (0x00AA4CD0) and FableWin.pdb (0x02EE4090); called by CEngineInternalPrimitiveMorphedStaticMesh::Update 0x00B9E570,
//   CEngineInternalPrimitiveMorphedAnimatedMesh::Update 0x00BD2B70 and CEngineInternalPrimitive2DMorphedAnimatedMesh::Update 0x00BD2D50 with the primitive's
//   HiddenMaterialNames. HiddenMaterialNames stands at +0x20, HiddenMaterials at +0x2C.
// Callees: the set's tree assignment 0x006B9E00; memmove 0x00BFEAE6 from the expanded vector erase(begin(), end()) (never reached: `cmp eax,eax`).
// Pick-any: ?erase@?$vector@EV?$allocator@E@std@@@std@@QAEPAEPAE0@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x004A21F0's copy (EXTRA_RULES 2026-12-18 pick-any debt); retail's own at 0x00485B18 was built for size
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_ENGINE_MORPH_INFO_DESTRUCTION
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_SETHIDDENMATERIALS
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
void CEngineInternalPrimitiveMorphInfo::SetHiddenMaterials(const std::set<CCharString>& hidden_material_names)
{
    HiddenMaterialNames = hidden_material_names;
    HiddenMaterials.clear();
}
