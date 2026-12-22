// std::__push_heap(first, holeIndex, topIndex, val, comp) over pair<ETCInterfaceType, CTCBase*>*
// Leaf: ??$__push_heap@PAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@HU12@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@std@@YIXPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@0@HHU10@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CB640, 79 bytes, `__fastcall`, `ret 10h` (val and the empty comparator on the stack), speed TU. No callees.
// Identity: the only caller is __adjust_heap 0x004CBED0 of the same instance (CVectorMap<ETCInterfaceType, CTCBase*>).
// Form: explicit instantiation of the shared stlport/fable_containers.h template.
#define FABLE_RETAIL_STLP_INTROSORT_LOOP                        // defines the convention macro of the heap members
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CTCBase;
typedef std::pair<ETCInterfaceType, CTCBase*> CInterfacePair;
typedef CKeyPairCompareLess<ETCInterfaceType, CTCBase*> CInterfacePairLess;
template void __fastcall std::__push_heap<CInterfacePair*, int, CInterfacePair, CInterfacePairLess>(CInterfacePair*, int, int, CInterfacePair, CInterfacePairLess);
