// CEnginePrimitiveRenderer::UpdateRepeatedStaticMesh(const CEnginePrimitiveHandle& handle, const CAddMeshDesc& desc) -- hand a repeated static mesh's new description to the repeated-mesh manager
// Leaf: ?UpdateRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B31FE0, 11 bytes: mov ecx,[ecx+290h] ; jmp 0x00B991D0.
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb (public), MAP P1; the landed caller 0x00BF9CC0
//   CLocalDetailPrimitiveRepeatedMesh::RelocateData calls it (respelt in this kit from a local CLocalDetailRenderer view). The callee is
//   ?UpdateRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z
//   (Ego_r.pdb + FableWin.pdb, retail 0x00B991D0) through RepeatedStaticMeshManager (+0x290, CCountedPointer, Data first).
//   Was the shared stand-in ?Run@T@@QAEXXZ (89 rows, a strong duplicate).
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_UPDATEREPEATEDSTATICMESH
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h"

void CEnginePrimitiveRenderer::UpdateRepeatedStaticMesh(const CEnginePrimitiveHandle& handle,
                                                        const NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc& desc)
{
    RepeatedStaticMeshManager->UpdateRepeatedStaticMesh(handle, desc);
}
