// Leaf: ?GetAllMeshes@CTCGraphicAppearance@NGraphicAppearance@@QBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z
// NGraphicAppearance::CTCGraphicAppearance::GetAllMeshes(CMeshVector& meshes) -- reserve room for four, then let every appearance component append its meshes
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004BD420, length 54 bytes. Callees: the vector reserve @ 0x004C46C0 (manifest
// "VectorReserve"), each component's virtual slot 2 (+0x08) with the same vector.
// Shape: the output vector held in ebx for every call; the Components list (STLport header-node pointer at +0x3c) walked with
// the entry test against the loaded header and the header member re-read at the bottom (virtual call in the loop); the
// aligned loop head is reached by a short `jmp` over the padding (speed TU).
// Layout (Ego_r.pdb CTCGraphicAppearance, 116 bytes; retail 0x5c: the two STLport maps 12 bytes, the two STLport lists one
// header-node pointer each): CTCBase +0x00..+0x0b (ParentThing +0x04), MeshEffects +0x0c, TintColours +0x18, PTCAnimation +0x24,
// CachedStaticFocalPosOffset +0x28, Scale +0x34, Primitives +0x38, Components +0x3c, LightingChannel +0x40, MainGraphic +0x44,
// ActivePersistenceFlags +0x52, FrameUpdatedWasRenderedFlag +0x54, UpdatePrimitiveReasons +0x58, the flag bits +0x59
// (SelfIlluminating 0, ForceResendEveryRenderFrame 1, ResendPrimsEveryRenderFrame 2, DisableOcclusionTesting 3, DrawAfterWater 4,
// CachedStaticFocalPos 5, RenderedLastFrame 6, PrimitivesDrawn 7), Alpha +0x5a, ByPassColorFilter +0x5b.
// NF556 (2026-11-30): onto engine/NGraphicAppearance_CTCGraphicAppearance.h (FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPER_BODY declares the const
//   member, line 221; Components the typed STLport list) with the landed 0x004BE3E0's body (it defines the same member inline in its TU and
//   binds the PDB reserve here): self Ego_r + FableWin ?GetAllMeshes@CTCGraphicAppearance@NGraphicAppearance@@QBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z;
//   the reserve callee is the PDB spelling tabled to 0x004C46C0 (witness 0x004BE3E0).
// Row-carried pick-any form (NF543-3 / NF550-1, as NF554's 0x009CC210): eleven landed objects (0x004BDA30 / 0x004BDB40 / 0x004BDD70 / 0x004BDE90 /
//   0x004BE000 / 0x004BE170 / 0x004BE2C0 / 0x004BE3E0 / 0x004C0560 / 0x004C08C0 / 0x004C0C80) already emit this body pick-any from the same inline
//   definition, the ones pk resolves EQ at 0x004BD420; a strong definition here would duplicate them. A TU-local user compiled with
//   inline_depth(0) emits the body as this row's COMDAT copy. DEBT: retail's shape is one out-of-line copy.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPER_BODY
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPERNAMES
#include "engine/ETCInterfaceType.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#include "engine/NGraphicAppearance_CMeshInfo.h"

namespace NGraphicAppearance {

inline void CTCGraphicAppearance::GetAllMeshes(std::vector<CMeshInfo>& meshes) const
{
    meshes.reserve(4);
    for (std::list<CAGraphicAppearanceComponent*>::const_iterator it = Components.begin(); it != Components.end(); ++it)
        (*it)->GetMeshesUsed(meshes);
}

}

namespace {
#pragma inline_depth(0)
void UseGetAllMeshes(const NGraphicAppearance::CTCGraphicAppearance& appearance, std::vector<NGraphicAppearance::CMeshInfo>& meshes)
{
    appearance.GetAllMeshes(meshes);
}
#pragma inline_depth()
}
