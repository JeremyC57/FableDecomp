// CEnginePrimitiveRenderer::UpdateRepeatedStaticMesh(const CEnginePrimitiveHandle& handle, const CAddMeshDesc& desc) -- hand a repeated static mesh's new description to its manager
// Leaf: ?UpdateRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B31FE0, 11 bytes: mov ecx,[ecx+290h] ; jmp 0x00B991D0. Twin of landed 0x00B32000.
// Names: Ego_r.pdb + FableWin.pdb, this function and its callee; RepeatedStaticMeshManager +0x290 (CCountedPointer, Data first).
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_REPEATEDMESH_DECLS
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h"

void CEnginePrimitiveRenderer::UpdateRepeatedStaticMesh(const CEnginePrimitiveHandle& handle,
                                                        const NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc& desc)
{
    RepeatedStaticMeshManager->UpdateRepeatedStaticMesh(handle, desc);
}
