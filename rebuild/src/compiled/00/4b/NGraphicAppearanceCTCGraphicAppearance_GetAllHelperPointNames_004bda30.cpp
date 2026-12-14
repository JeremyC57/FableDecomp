// NGraphicAppearance::CTCGraphicAppearance::GetAllHelperPointNames(vector<CCharString>& names) const -- gather every component's meshes, build each mesh's C3DMeshObject at unit scale and append its helper-point names
//
// Retail 0x004BDA30, 272 bytes incl. padding (`ret 4`). The catalog/manifest label GetAllDummyObjectNames is wrong: Ego_r.pdb
// source order is GetAllMeshes, GetAllHelperPointNames, GetAllDummyObjectNames, GetHelperPointNamesStartingWith,
// GetDummyObjectNamesStartingWith, matching 0x004BD420, 0x004BDA30, 0x004BDB40, 0x004BDC50, 0x004BDD70, and this body reaches the
// flag-0 (helper) C3DMeshStats getter. Ego_r.pdb `?GetAllHelperPointNames@CTCGraphicAppearance@
// NGraphicAppearance@@QBEXAAV?$vector@VCCharString@@...@std@@@Z`.
// Callees: vector<CMeshInfo>::reserve @ 0x004C46C0 (manifest "VectorReserve"), each component's GetAllMeshes (virtual slot
// 2, +0x08), CBaseClass::CBaseClass @ 0x0099A2D0 / ~CBaseClass @ 0x0099A2E0, CTCGraphicAppearance::GetMeshObject(const CMeshInfo&, float,
// C3DMeshObject&) const @ 0x004BC4F0 (Ego_r.pdb `?GetMeshObject@...@IBEXABVCMeshInfo@2@MAAVC3DMeshObject@@@Z`; manifest
// "CTCGraphicAppearance_CreateAbilityMeshObject"), C3DMeshObject::GetAllHelperPointNames @ 0x00A35AF0 (manifest
// "CMainGameComponent::BeginInputLoading" is propagated; it forwards to C3DMeshStats 0x00A2F120 with the helper-section flag 0), operator delete @ 0x00BFE9BC (the mesh count block), free
// @ 0x00BFEA14 (the vector buffer). C3DMeshObject vtable 0x01239860.
// Layout: retail CTCGraphicAppearance as the landed GetAllMeshes 0x004BD420 (Components list header pointer +0x3c);
// CMeshInfo (Ego_r.pdb, 0xc): Index +0; C3DMeshObject (0x78): Mesh counted pointer +8/+0xc, InversePositionMatrixSetup +0x40.
// Shape: the landed GetAllMeshes inlined at the top (reserve(4), the component list walk re-reading the header); each mesh
// with a non-zero index gets a block-scoped C3DMeshObject (inline default ctor: ~CBase base ctor out of line, vtable, zeroed
// counted pointer, cleared flag; inline dtor: vtable, counted release re-reading the block, both words zeroed, ~CBase); the
// vector's begin stays in eax for the trailing free.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Name fix (NF217, 2026-11-21, q12369): the caller's names are STLport std::vector<CCharString> from the shared
//   stlport/fable_containers.h (was a CStdVector stand-in; NF108's 0x004BDB40 pattern, respelled in place in the existing local
//   C3DMeshObject model). Own leaf: both PDBs (Ego_r.pdb 0x004C0FC0, FableWin.pdb 0x01D0B490) spell it public const over
//   std::vector<CCharString>&; the C3DMeshObject call binds the PDB ?GetAllHelperPointNames@C3DMeshObject@@QBEXAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z (0x00A35AF0).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004bda30 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetAllHelperPointNames@CTCGraphicAppearance@NGraphicAppearance@@QBEXAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPERNAMES
#define FABLE_RETAIL_C3DMESHOBJECT_GETNAMES
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPER_BODY
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DMESHOBJECT_INLINE
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"

namespace NGraphicAppearance {
inline void CTCGraphicAppearance::GetAllMeshes(std::vector<CMeshInfo>& meshes) const
{
    meshes.reserve(4);
    for (std::list<CAGraphicAppearanceComponent*>::const_iterator it = Components.begin(); it != Components.end(); ++it)
        (*it)->GetMeshesUsed(meshes);
}}
#include "engine/C3DMeshObject.h"

void NGraphicAppearance::CTCGraphicAppearance::GetAllHelperPointNames(std::vector<CCharString>& names) const
{
    std::vector<CMeshInfo> meshes;
    GetAllMeshes(meshes);
    for (std::vector<CMeshInfo>::iterator mesh = meshes.begin(); mesh != meshes.end(); ++mesh) {
        if (mesh->Index != 0) {
            C3DMeshObject object;
            GetMeshObject(*mesh, 1.0f, object);
            object.GetAllHelperPointNames(names);
        }
    }
}
