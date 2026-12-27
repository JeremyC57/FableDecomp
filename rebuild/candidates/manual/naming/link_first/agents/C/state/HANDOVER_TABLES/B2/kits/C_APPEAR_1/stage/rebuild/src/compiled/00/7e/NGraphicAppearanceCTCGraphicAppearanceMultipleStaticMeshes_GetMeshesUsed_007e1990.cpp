// NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes::GetMeshesUsed(std::vector<CMeshInfo>& meshes) const -- adds every mesh of the definition, with the
//   size of the main graphic, as a primary mesh
// Leaf: ?GetMeshesUsed@CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E1990, 214 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: std::vector<CMeshInfo>::_M_insert_overflow 0x007091A0.
// Compiled with /Gr: Fable.exe calls STLport's __uninitialized_copy 0x004C2AD0 in 0x007091A0 with arguments in ecx and edx; STLport gives this function no calling
//   convention.
// Flags: /Gr
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_REGISTERCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMESHINFO_CONSTRUCT
#define FABLE_RETAIL_CENGINEGRAPHIC
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CMULTISTATICMESHENTRYDEF
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearanceMultipleStaticMeshes.h"
#include "engine/CMultiStaticMeshEntryDef.h"
#include "engine/CMultiStaticMeshDef.h"

namespace NGraphicAppearance {

void CTCGraphicAppearanceMultipleStaticMeshes::GetMeshesUsed(std::vector<CMeshInfo>& meshes) const
{
    const CEngineGraphic& graphic = ParentThing->GetTCGraphicAppearance()->GetMainGraphic();
    for (unsigned long i = 0; i < PDef->Meshes.size(); ++i)
        meshes.push_back(CMeshInfo(PDef->Meshes[i].Mesh, graphic.RenderSizeX, true));
}

}
