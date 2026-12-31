// _global::Copy_PairLongCountedPointer_00828cd0(const SPairLongCountedPointer* first, const SPairLongCountedPointer* last, SPairLongCountedPointer* result, const random_access_iterator_tag&, int*) -- assign [first, last) of (key, counted emitter pointer) pairs onto result, return the advanced result
// Leaf: ??$__copy@PAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@PAU12@H@std@@YIPAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00828CD0, length 145 bytes (`ret 0Ch`).
// Identity: `__copy<std::pair<long, CCountedPointer<...> >*>` -- 12-byte {long, CCountedPointer} elements as the catalog says
//   (`_Move` is the Dinkumware spelling). Callers: CWorldMap region-graph load 0x00828710, the landed buffer-owner destructor
//   0x00828F10, CEngineWaterRenderer::DestroyWaterGenerator 0x00829160 and a heap helper.
// Shape: SGI `__copy(first, last, result, random_access_iterator_tag, Distance*)` (the counted form), `__fastcall`: first in
//   ecx, last in edx, result + the tag reference + the distance pointer on the stack (`ret 0Ch`); the signed count is
//   (last - first) / sizeof(T) (reciprocal multiply), counted down; an empty range returns the untouched result.
//   The CCountedPointer assignment is inlined: both source words read first (the object word spilled to a frame slot),
//   release the old block at zero (destroy function at +4 with the object in ecx, then operator delete 0x00BFE9BC),
//   adopt both words, add a reference.
//   The count is kept in the dead `result` argument slot, result in ebp, the count-block word addressed by esi.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CRegionConnectionNode;
typedef std::pair<long, CCountedPointer<CRegionConnectionNode> > CRegionConnection;
template CRegionConnection* __fastcall std::__copy<CRegionConnection*, CRegionConnection*, int>(CRegionConnection*, CRegionConnection*, CRegionConnection*, const std::random_access_iterator_tag&, int*);
