// _global::Copy_PairPSCTypeComponentInstance_00af6ed0(const PairPSCTypeComponentInstance* first, const PairPSCTypeComponentInstance* last, PairPSCTypeComponentInstance* result, const random_access_iterator_tag&, int*) -- assign [first, last) of (component type, component instance) pairs onto result, return the advanced result
// Leaf: ??$__copy@PAU?$pair@W4EPSCType@NParticleEngine@@VCComponentInstance@2@@std@@PAU12@H@std@@YIPAU?$pair@W4EPSCType@NParticleEngine@@VCComponentInstance@2@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF6ED0, length 181 bytes (`ret 0Ch`).
// Identity: `__copy<std::pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance>*>` -- the catalog element is right
//   (Ego_r.pdb, 0x18 bytes; the word at +4 is CComponentInstance's vtable and is not copied); same model as the landed
//   __copy_backward TU neighbour 0x00AF6E10.
// Shape: SGI `__copy(first, last, result, random_access_iterator_tag, Distance*)` (the counted form), `__fastcall`: first in
//   ecx, last in edx, result + the tag reference + the distance pointer on the stack (`ret 0Ch`); the signed count is
//   (last - first) / sizeof(T) (reciprocal multiply), counted down; an empty range returns the untouched result.
//   The CCountedPointer assignment is inlined: both source words read first (the object word spilled to a frame slot),
//   release the old block at zero (destroy function at +4 with the object in ecx, then operator delete 0x00BFE9BC),
//   adopt both words, add a reference.
//   Result rides in ecx and is re-read from its argument slot after the operator delete call.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CComponentInstance.h"
#include "engine/CPSCBase.h"
#include "stlport/fable_containers.h"
typedef std::pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance> KeyedComponent;
template KeyedComponent* __fastcall std::__copy<KeyedComponent*, KeyedComponent*, int>(KeyedComponent*, KeyedComponent*, KeyedComponent*, const std::random_access_iterator_tag&, int*);
