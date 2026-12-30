// CThing::GetTC<CTCVillageMember>(CTCVillageMember** ptc) -- the village-member component of the thing: the presence test, then the sorted component map
// Leaf: ??$GetTC@VCTCVillageMember@@@CThing@@QAE_NPAPAVCTCVillageMember@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00660DD8, 75 bytes; no caller is left in Fable.exe's callers table (every call was expanded).
// Callees: std::bitset<274>::test 0x00410DE0, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (the non-const one).
// Name: FableWin.pdb and Ego_d.pdb ??$GetTC@VCTCVillageMember@@@CThing@@QAE_NPAPAVCTCVillageMember@@@Z; 0x23 is TCI_VILLAGE_MEMBER.
// Shape: the shared template of engine/CThing.h (FABLE_RETAIL_CTHING_GETTC_EXPANDED) in a unit compiled for size.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CThing.h"
#include "engine/CTCVillageMember.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // the instance is written at the end of the file, in the mode that holds there
#endif
template bool CThing::GetTC<CTCVillageMember>(CTCVillageMember**);
