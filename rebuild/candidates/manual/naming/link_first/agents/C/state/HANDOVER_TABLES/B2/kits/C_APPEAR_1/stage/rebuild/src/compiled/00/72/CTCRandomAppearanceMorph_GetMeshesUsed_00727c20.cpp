// CTCRandomAppearanceMorph::GetMeshesUsed(std::vector<CMeshInfo>& meshes) const -- adds the main graphic and every part of the morph set, with the size of the main
//   graphic, as primary meshes
// Leaf: ?GetMeshesUsed@CTCRandomAppearanceMorph@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00727C20, 214 bytes.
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
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_VT_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_CONSTRUCT
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#define FABLE_RETAIL_VT_CTCRANDOMAPPEARANCEMORPH
#define FABLE_RETAIL_CMESHINFO_CONSTRUCT
#define FABLE_RETAIL_CENGINEGRAPHIC
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"
#include "engine/CTCRandomAppearanceMorph.h"

void CTCRandomAppearanceMorph::GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo>& meshes) const
{
    const CEngineGraphic& graphic = ParentThing->GetTCGraphicAppearance()->GetMainGraphic();
    meshes.push_back(NGraphicAppearance::CMeshInfo(graphic.BankIndex, graphic.RenderSizeX, true));
    for (const CMeshMorphSet::CMeshMorphSetParts* part = PMeshMorphSet->MeshParts.begin(); part != PMeshMorphSet->MeshParts.end(); ++part)
        meshes.push_back(NGraphicAppearance::CMeshInfo(part->MeshIndex, graphic.RenderSizeX, true));
}
