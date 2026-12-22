// std::_List_base<CIntelligentPointer<CThingTrackNode>, std::allocator<CIntelligentPointer<CThingTrackNode> > >::~_List_base() -- clear (out of line 0x0065E535), then free the sentinel node
// Leaf: ??1?$_List_base@V?$CIntelligentPointer@VCThingTrackNode@@@@V?$allocator@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F22C, 23 bytes, thiscall; size TU
// Identity: its only call is ~CTCVillage 0x0065B598 for VillagePatrols +0x48 (Ego_r.pdb member type). A 5-byte jump to this address stands behind the list constructor: that jump is ~list, the body is ~_List_base (LISTDTOR).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
class CThingTrackNode;
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
template std::_List_base<CIntelligentPointer<CThingTrackNode>, std::allocator<CIntelligentPointer<CThingTrackNode> > >::~_List_base();
