// std::vector<const CThingCreatureBase*>::~vector() -- the STLport vector destructor: free the storage when there is any.
// Leaf: ??1?$vector@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006CE220, 14 bytes; callee free 0x00BFEA14 (the __malloc_alloc deallocate).
// C32X k2 re-author (2026-12-12, T3 nf396 / nf391): the landed row was a descriptive `OnReadFinished(S*)` stand-in. The two direct
//   calls at the returns of CGroundNavigatorExternalInterface::IsMovementBlockedAt 0x006CDDF0 (+0x3E9, +0x405) destroy its local
//   vector<const CThingCreatureBase*> (the Codex row's RESOLVED.tsv binds both to ??1?$vector). ~_Vector_base has the same 14 bytes;
//   the call names the outermost destructor, ~vector, which inlines the base's.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CThingCreatureBase;
namespace std {
template vector<const CThingCreatureBase*>::~vector();
}
