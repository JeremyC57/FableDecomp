// CEngineLandscapeMemoryManager::~CEngineLandscapeMemoryManager() -- free the delayed-disposal lists, destroy the three per-frame disposal list arrays (index, vertex, texture buffers) and fall through the inline CMovableResource / CFailedAllocationHandler base destructors
// Leaf: ??1CEngineLandscapeMemoryManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BD9ED0, 245 bytes, thiscall, plain `ret`.
// Identity (proven): it stores vtables 0x012A7CBC / 0x012A7CA8 (RTTI .?AVCEngineLandscapeMemoryManager@@, bases
//   CFailedAllocationHandler @0 and CMovableResource @4) and ends storing the bases' 0x0129B874 / 0x0129B860; Ego_r.pdb
//   `??1CEngineLandscapeMemoryManager@@UAE@XZ` follows FreeDisposalList in donor order as retail 0x00BD9ED0 follows the
//   callee 0x00BD9CE0; its only caller 0x00BDAF63 is the class's ??_G. The catalog's "ParticleSpriteGroup_Destroy" is
//   wrong (propagated).
// Callees: FreeDisposalList() @ 0x00BD9CE0 (catalog "TexturePool_Clear", Ego_r ?FreeDisposalList@...@@QAEXXZ),
//   free @ 0x00BFEA14 (STLport list nodes and sentinels).
// Layout (local model; the engine header flattens both bases into `__vftable` + pad and keeps the list arrays opaque):
//   VirtualMemPool +8, PhysicalMemPool +0xC, TextureDisposalList[3] +0x10, VertexBufferDisposalList[3] +0x1C,
//   IndexBufferDisposalList[3] +0x28 (STLport lists, one sentinel pointer each), CurrentDisposalListIndex +0x34,
//   InsideDefragment +0x38, PoolAllocationEnabled +0x39, AllocationCount +0x3C, EnableDelayedResourceDestruction +0x40.
// Shape: the body is the one call; the implicit member destruction runs each array backwards (counted `dec ebx` loop
//   of three) through STLport 4.6 ~_List_base (clear() inline: free each node, relink the sentinel to itself, then
//   deallocate the sentinel behind its null test); the base destructors are inline empty virtual ones (vtable stores).
extern "C" void __cdecl free(void* p);                     // 0x00BFEA14

#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_CTOR
#define FABLE_RETAIL_CFAILEDALLOCATIONHANDLER_DTOR_INLINE
#define FABLE_RETAIL_LANDSCAPE_LOAD_SCENE_PASS33
#include "engine/CEngineLandscapeMemoryManager.h"

CEngineLandscapeMemoryManager::~CEngineLandscapeMemoryManager()
{
    FreeDisposalList();
}
