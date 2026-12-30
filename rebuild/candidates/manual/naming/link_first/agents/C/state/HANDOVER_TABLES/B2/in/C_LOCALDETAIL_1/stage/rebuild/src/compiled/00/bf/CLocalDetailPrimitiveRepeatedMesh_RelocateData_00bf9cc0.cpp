// CLocalDetailPrimitiveRepeatedMesh::RelocateData(id, old_block, new_block, size) -- the first of five pointers that lies in the old block moves to the new one; the renderer updates the primitive
// Leaf: ?RelocateData@CLocalDetailPrimitiveRepeatedMesh@@UAEXJPAX0J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF9CC0, 240 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: GFDataIsInsideBlock<C4DVector*> 0x00BFB750, SetupPrimitiveDesc 0x00BF9BC0, CEnginePrimitiveRenderer::UpdateRepeatedStaticMesh 0x00B31FE0.
// Source: engine_local_detail_primitives.cpp 170-203 (FableWin.pdb).
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_PASS22_REPEATED_MESH_CLIP_SIMD
#define FABLE_RETAIL_REPEATED_MESH_LOAD_PASS30
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_SETUPPRIMITIVEDESC
#define FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
#include "engine/CLocalDetailPrimitiveRepeatedMesh.h"
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/GFRelocateData.h"

namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80

void CLocalDetailPrimitiveRepeatedMesh::RelocateData(long, void* old_block, void* new_block, long size)
{
    if (GFDataIsInsideBlock(WindDelayArray, old_block, size))
        GFRelocateData(WindDelayArray, old_block, new_block);
    else if (GFDataIsInsideBlock(LandscapeNormalArray, old_block, size))
        GFRelocateData(LandscapeNormalArray, old_block, new_block);
    else if (GFDataIsInsideBlock(SubSections, old_block, size))
        GFRelocateData(SubSections, old_block, new_block);
    else if (GFDataIsInsideBlock(ObjectMatricies, old_block, size))
        GFRelocateData(ObjectMatricies, old_block, new_block);
    else if (GFDataIsInsideBlock(ObjectOffsets, old_block, size))
        GFRelocateData(ObjectOffsets, old_block, new_block);
    NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc desc = SetupPrimitiveDesc();
    NEngineInternal::GPPrimitiveRenderer->UpdateRepeatedStaticMesh(PrimitiveHandle, desc);
}
