// std::_List_base<NPlayerGui::CScreenMessage, std::allocator<NPlayerGui::CScreenMessage> >::clear() -- STLport 4.6 _list.h: destroy and free every node, then link the sentinel node to itself
// Leaf: ?clear@?$_List_base@VCScreenMessage@NPlayerGui@@V?$allocator@VCScreenMessage@NPlayerGui@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043FE40, 56 bytes. Callers: 0x0043A5EE in CPlayerGui::~CPlayerGui 0x0043A570 (member ScreenMessages, +0x328), and the two
//   list destructors 0x00440650 and 0x00440D40. The element type is the one of the member in Ego_r.pdb. The element destructor is ~CWideString 0x0099B510.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "stlport/fable_containers.h"

namespace NPlayerGui {
class CScreenMessage {                      // Ego_r.pdb members, 0x10 bytes; the text is the only one with a destructor
public:
    CWideString Text;                       // +0x00
    long        FramesToShowFor;            // +0x04
    long        NumberOfCharactersShowing;  // +0x08
    long        LinesInText;                // +0x0C
};
}

template void std::_List_base<NPlayerGui::CScreenMessage, std::allocator<NPlayerGui::CScreenMessage> >::clear();
