// CVectorMap<long, CIntelligentPointer<CThing> >::Sort() -- sorts the pairs by key and clears Dirty
// Leaf: ?Sort@?$CVectorMap@JV?$CIntelligentPointer@VCThing@@@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3F80, 25 bytes, thiscall.
// Name: FableWin.pdb and Ego_d.pdb. Its one callee is std::sort of these pairs 0x006A3F20; CTCCarrying::OnCreate 0x006A2540 and CTCBoastingPodium::OnCreate 0x00813B70 sort their maps with it.
// Callees: sort 0x006A3F20.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CBaseObject.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
class CThing;
template void CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess<long, CIntelligentPointer<CThing> > >::Sort();
