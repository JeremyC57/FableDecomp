// std::_List_base<NPlayerGui::CScreenMessage>::clear() -- destroy and free every node, then link the header to itself
// Leaf: ?clear@?$_List_base@VCScreenMessage@NPlayerGui@@V?$allocator@VCScreenMessage@NPlayerGui@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043FE40, 56 bytes, thiscall.
// Identity: ~CPlayerGui 0x0043A570 calls it for ScreenMessages (+0x328, Ego_r.pdb and FableWin.pdb); the other two callers, 0x00440650 and 0x00440D40, are
//   ~_List_base and ~list of the same element.
// Callees: CWideString::~CWideString 0x0099B510 (CScreenMessage::Text), free 0x00BFEA14.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/NPlayerGui_CScreenMessage.h"
template void std::_List_base<NPlayerGui::CScreenMessage, std::allocator<NPlayerGui::CScreenMessage> >::clear();
