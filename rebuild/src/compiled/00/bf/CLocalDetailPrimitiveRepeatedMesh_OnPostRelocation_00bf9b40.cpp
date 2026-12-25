// CLocalDetailPrimitiveRepeatedMesh::OnPostRelocation() -- after this mesh moved, re-register it as the owner of its five landscape-memory blocks through the engine's landscape memory manager (0x01436EA8 -> +0x6b0): +0x50 and +0x48 with 0x00BD9AB0, +0x54, +0x44 and +0x4c with 0x00BD9AE0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF9B40, length 78 bytes.
// Leaf: ?OnPostRelocation@CLocalDetailPrimitiveRepeatedMesh@@UAEXXZ
// Callees: 0x00BD9AB0 and 0x00BD9AE0 (manager members, `ret 8`; both empty in retail). The chunk label (vfunc_7) is the vtable slot (0x012A82AC slot 7); the body mirrors CLocalDetailPrimitiveMeshZSpriteBatch::OnPostRelocation @ 0x00BF9B90. Shape: the manager in edi, `this` in esi, `ret`.
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETVIRTUALBLOCKMOVABLERESOURCE
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETALIGNEDVIRTUALBLOCKMOVABLERESOURCE
#include "engine/CEngineLandscapeMemoryManager.h"
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_PASS22_REPEATED_MESH_CLIP_SIMD
#define FABLE_RETAIL_REPEATED_MESH_LOAD_PASS30
#include "engine/CLocalDetailPrimitiveRepeatedMesh.h"

void CLocalDetailPrimitiveRepeatedMesh::OnPostRelocation()
{
    CEngineLandscapeMemoryManager* manager = NEngineInternal::GPLandscapeRenderer->MemoryManager;
    manager->SetVirtualBlockMovableResource(WindDelayArray, this);
    manager->SetAlignedVirtualBlockMovableResource(LandscapeNormalArray, this);
    manager->SetAlignedVirtualBlockMovableResource(SubSections, this);
    manager->SetVirtualBlockMovableResource(ObjectMatricies, this);
    manager->SetAlignedVirtualBlockMovableResource(ObjectOffsets, this);
}