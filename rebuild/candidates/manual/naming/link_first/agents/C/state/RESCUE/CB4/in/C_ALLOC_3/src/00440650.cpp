// std::_List_base<NPlayerGui::CScreenMessage, std::allocator<NPlayerGui::CScreenMessage> >::~_List_base() -- STLport 4.6 _list.h: the out-of-line clear 0x0043FE40, then the sentinel node freed (free 0x00BFEA14)
// Leaf: ??1?$_List_base@VCScreenMessage@NPlayerGui@@V?$allocator@VCScreenMessage@NPlayerGui@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00440650, 25 bytes; unreferenced. The element type is the one of the callee _List_base<CScreenMessage>::clear 0x0043FE40.
//   The twin with the same bytes is 0x00440D40. Order (EXTRA_RULES "~list / ~_List_base twins"): lower = ~_List_base, higher = ~list, as 0x004B9A40 / 0x004BA4C0.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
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

template std::_List_base<NPlayerGui::CScreenMessage, std::allocator<NPlayerGui::CScreenMessage> >::~_List_base();
