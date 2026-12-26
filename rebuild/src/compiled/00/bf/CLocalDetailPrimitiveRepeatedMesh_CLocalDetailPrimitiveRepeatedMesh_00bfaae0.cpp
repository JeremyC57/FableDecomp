// CLocalDetailPrimitiveRepeatedMesh::~CLocalDetailPrimitiveRepeatedMesh() -- free five landscape blocks and release the primitive handle
// Leaf: ??1CLocalDetailPrimitiveRepeatedMesh@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BFAAE0, 177 bytes. Name: Ego_r.pdb and FableWin.pdb; called by the slot-0 function 0x00BFBC50 of the class table 0x012A82AC.
// Callees: CEngineLandscapeMemoryManager::FreeVirtual 0x00BD9B90 and FreeVirtualAligned 0x00BD9CA0, through NEngineInternal::GPLandscapeRenderer (0x01436EA8)
//   -> MemoryManager (+0x6B0 in Fable.exe, +0xF58 in Ego_r.pdb).
// Layout (Ego_r.pdb, as in 0x00BFAA80): SubSections +0x44, ObjectMatricies +0x48, ObjectOffsets +0x4C, WindDelayArray +0x50, LandscapeNormalArray +0x54,
//   PrimitiveHandle +0x58; all classes come from the shared headers.
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_FREEVIRTUALALIGNED
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEBASE_TABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_PASS22_REPEATED_MESH_CLIP_SIMD
#define FABLE_RETAIL_REPEATED_MESH_LOAD_PASS30
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_DELETE
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CLocalDetailPrimitiveRepeatedMesh.h"
#include "engine/CEngineLandscapeRenderer.h"

inline void __fastcall CLocalDetailPrimitiveRepeatedMesh::operator delete(void* block, CMovableResource* owner) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }

CLocalDetailPrimitiveRepeatedMesh::~CLocalDetailPrimitiveRepeatedMesh()
{
    CEngineLandscapeMemoryManager* manager = NEngineInternal::GPLandscapeRenderer->MemoryManager;
    manager->FreeVirtual(WindDelayArray);
    manager->FreeVirtualAligned(LandscapeNormalArray);
    manager->FreeVirtualAligned(SubSections);
    manager->FreeVirtual(ObjectMatricies);
    manager->FreeVirtualAligned(ObjectOffsets);
}
