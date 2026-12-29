// CGraphicBankManager::~CGraphicBankManager() -- releases every bank entry's counted bank pointer, then destroys the entry list and the base class
// Leaf: ??1CGraphicBankManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F86C0, length 111 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: the count block's DeleteFunc (__fastcall, object in ecx), operator delete @ 0x00BFE9BC (the count block), the entry list's
//          _List_base::clear @ 0x009F89B0, free @ 0x00BFEA14 (the sentinel node), CBaseClassNonCopyable::~CBaseClassNonCopyable @
//          0x0099A300 (tail jump).
// Vtable: CGraphicBankManager 0x0129C7E4.
// Text: as in FableWin.pdb's build of this function: the iterator stands before the loop, and each entry's GraphicDataBank gets reset(0).
// Shape: the destructor body walks the STLport list (sentinel at +4) and releases each entry's counted pointer (Info zeroed before Data, as reset does);
//   the list member's destructor is the called clear plus a null-tested free of the sentinel; the base destructor is tail-jumped.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_CGRAPHICDATABANK_RELEASEDATA_SIZE_BODY   // the unused copies as at their homes 0x00419108 and 0x004194D1
#define FABLE_RETAIL_CCOUNTEDPOINTER_CGRAPHICDATABANK_RESET_SIZE_BODY
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // 0x00419036; CGraphicDataBank is not complete here
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE   // 0x009F89B0
#define FABLE_RETAIL_CGRAPHICBANKMANAGER_BANKINFO
#define FABLE_RETAIL_CGRAPHICBANKMANAGER_DTOR_DECL
#include "fable_string.h"
#include "engine/CGraphicBankManager.h"

CGraphicBankManager::~CGraphicBankManager()
{
    std::list<CGraphicDataBankInfo>::iterator it;
    for (it = GraphicDataBanks.begin(); it != GraphicDataBanks.end(); ++it) {
        CGraphicDataBankInfo& info = *it;
        info.GraphicDataBank.reset(0);
    }
}
