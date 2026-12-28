// std::find(EClothingSuitPart* first, EClothingSuitPart* last, const EClothingSuitPart& value) -- STLport 4.6 _algobase.h: forward to __find with the iterator category
// Leaf: ??$find@PAW4EClothingSuitPart@@W41@@std@@YIPAW4EClothingSuitPart@@PAW41@0ABW41@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BA7F9, __fastcall, `ret 4`; size-optimised unit.
// Identity: called by CTCInventoryClothing::AddClothingToThing 0x005B43A2 for its vector of kept parts; its one callee is __find 0x005BA30D for this pointer.
// Inline-budget: none. FABLE_RETAIL_STLP_FIND_NOINLINE_BODY_FORWARDER only brings STLport's two bodies into sight. Its __declspec(noinline) does nothing
//    here: VC7.1 calls __find by itself, and the object is the same without the keyword.
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY_FORWARDER
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#pragma optimize("s", on)
enum EClothingSuitPart;
template EClothingSuitPart* FABLE_FASTCALL std::find<EClothingSuitPart*, EClothingSuitPart>(EClothingSuitPart*, EClothingSuitPart*, const EClothingSuitPart&);
