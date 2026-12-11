// std::__find<CThingGameObject**, CThingGameObject*> -- STLport 4.6 _algobase.c random-access find: four-way unrolled scan, then a switch
//   on the 0..3 remaining elements
// Leaf: ??$__find@PAPAVCThingGameObject@@PAV1@@std@@YIPAPAVCThingGameObject@@PAPAV1@0ABQAV1@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C8130, 112 bytes, __fastcall (/Gr): first in ecx, last in edx, the value by reference and the empty
//   tag on the stack (`ret 8`).
// Name: the spelling the caller CTCHitOnCollision::OnCollision (Codex pass 32 row 0x007C81F0) binds, STLport 4.6.2 _algobase.c __find
//   instantiated for a CThingGameObject* range (std:: template, no PDB spelling expected). Whether other 4-byte instantiations fold onto this
//   address is not proven. Was the stand-in ?Find_007c8130@@YIPAJPAJ0ABJUCIteratorTag@@@Z
//   (a hand-written Dinkumware-style long* model). C32X run s1: re-authored onto stlport/fable_algorithm.h
//   (FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH + _NOINLINE_BODY, the STLport body).
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CThingGameObject;

template CThingGameObject** FABLE_FASTCALL std::__find<CThingGameObject**, CThingGameObject*>(CThingGameObject**, CThingGameObject**,
    CThingGameObject* const&, const std::random_access_iterator_tag&);
