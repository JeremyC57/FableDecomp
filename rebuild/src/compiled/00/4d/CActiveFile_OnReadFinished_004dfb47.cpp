// std::_List_base<std::pair<CIntelligentPointer<CThing>, long>, std::allocator<std::pair<CIntelligentPointer<CThing>, long> > >::~_List_base() -- clear (out of line 0x004DD641), then free the sentinel node
// Leaf: ??1?$_List_base@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DFB47, 23 bytes, thiscall; size TU
// Identity: its only call is ~CTCDExplosiveTrail 0x004E4045 at +0x1C = Ego_r.pdb CTCDExplosiveTrail::ComponentTraps, list<pair<CIntelligentPointer<CThing>, long> >. A 5-byte jump to this address stands behind the list constructor: that jump is ~list, the body is ~_List_base (LISTDTOR).
// B_SH_SORT_SKELMORPH (2026-12-22): was a stand-in helper. Bytes unchanged.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
class CThing;
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
template std::_List_base<std::pair<CIntelligentPointer<CThing>, long>, std::allocator<std::pair<CIntelligentPointer<CThing>, long> > >::~_List_base();
