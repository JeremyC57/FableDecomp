// std::vector<const CThingCreatureBase*>::vector(const allocator_type&) -- the STLport vector constructor: start, finish and end
//   of storage zeroed, returns this.
// Leaf: ??0?$vector@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@QAE@ABV?$allocator@PBVCThingCreatureBase@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006CE210, 15 bytes.
// C32X k2 re-author (2026-12-12, T3 nf396): the landed row was an anonymous `T::Init(int)` stand-in. The only callers are the
//   inline vector construction in CGroundNavigatorExternalInterface::IsMovementBlockedAt 0x006CDDF0 (+0x162, the Codex row's
//   RESOLVED.tsv binds it to this ctor; its sibling calls are reserve 0x006CE230 and ~vector 0x006CE220). _Vector_base's ctor has the
//   same 15 bytes under VC7.1; the vector spelling is the one the caller's call site names (the outermost constructor called).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CThingCreatureBase;
namespace std {
template vector<const CThingCreatureBase*>::vector(const allocator<const CThingCreatureBase*>&);
}
