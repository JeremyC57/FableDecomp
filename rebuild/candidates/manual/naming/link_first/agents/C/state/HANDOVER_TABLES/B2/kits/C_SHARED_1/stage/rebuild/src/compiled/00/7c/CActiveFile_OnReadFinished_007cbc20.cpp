// std::_List_base<std::pair<CIntelligentPointer<CThingObject>, bool> >::~_List_base() -- clear the list, then free the header node
// Leaf: ??1?$_List_base@U?$pair@V?$CIntelligentPointer@VCThingObject@@@@_N@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThingObject@@@@_N@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007CBC20, 25 bytes, thiscall.
// Identity: CTCHeroReceiveItems::Items (Ego_r.pdb, FableWin.pdb). 0x007CBC20 and 0x007CBC80 have the same bytes over one clear: the lower address is
//    ~_List_base, the higher ~list, as in the landed pairs.
// Callees: _List_base::clear 0x007CBB80, free 0x00BFEA14.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingObject;
typedef std::pair<CIntelligentPointer<CThingObject>, bool> CReceivedItem;
template std::_List_base<CReceivedItem, std::allocator<CReceivedItem> >::~_List_base();
