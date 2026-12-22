// std::__adjust_heap(first, holeIndex, len, val, comp) over pair<ETCInterfaceType, CTCBase*>*
// Leaf: ??$__adjust_heap@PAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@HU12@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@std@@YIXPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@0@HHU10@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CBED0, 106 bytes (+ int3 padding), speed TU.
// Identity: its callers are the landed __make_heap 0x004CC740, sort_heap 0x004CD130 and __partial_sort 0x004CD370 of CVectorMap<ETCInterfaceType, CTCBase*>. Callee: __push_heap 0x004CB640.
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x0071FF00.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CTCBase;
typedef std::pair<ETCInterfaceType, CTCBase*> CInterfacePair;
typedef CKeyPairCompareLess<ETCInterfaceType, CTCBase*> CInterfacePairLess;
template void __fastcall std::__adjust_heap<CInterfacePair*, int, CInterfacePair, CInterfacePairLess>(CInterfacePair*, int, int, CInterfacePair, CInterfacePairLess);
