// std::list::erase(std::list<CGraphicBankManager::CGraphicDataBankInfo>::iterator position) -- list<CGraphicDataBankInfo>: unlink one graphic-bank record, release its bank pointer and handle string, free the node and return the next position
// Leaf: ?erase@?$list@VCGraphicDataBankInfo@CGraphicBankManager@@V?$allocator@VCGraphicDataBankInfo@CGraphicBankManager@@@std@@@std@@QAE?AU?$_List_iterator@VCGraphicDataBankInfo@CGraphicBankManager@@U?$_Nonconst_traits@VCGraphicDataBankInfo@CGraphicBankManager@@@std@@@2@U32@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F8920, 93 bytes, `__fastcall` (the list in ecx, unused), hidden
//   iterator result + position on the stack, `ret 8`.
// Identity: the manifest label agrees with the bytes: the node's data (+8) is Ego_r.pdb
//   CGraphicBankManager::CGraphicDataBankInfo {CGraphicDataBankInit Init (44 bytes, trivially destructible);
//   CCharString BankHandle +0x2c; CCountedPointer<CGraphicDataBank> GraphicDataBank +0x30}, the element of
//   CGraphicBankManager::GraphicDataBanks. Two callers, 0x009F830A and 0x009F836F.
// Callees: operator delete @ 0x00BFE9BC (the count block), CCharString::~CCharString @ 0x0099EAE0, free @ 0x00BFEA14
//   (the node); the bank is deleted through the count block's DeleteFunc.
// Shape: STLport 4.6 `list::erase`: unlink, `_Destroy(&n->_M_data)` (the implicit destructor inline: the counted
//   pointer releases -- count decremented, the block re-read, DeleteFunc(Data), delete -- and zeroes Data/Info, then
//   the string), the node freed without a null test, `iterator(next)` written through the hidden result pointer.
extern "C" void __cdecl free(void* block);               // 0x00BFEA14 (import thunk)
void __cdecl operator delete(void* p);                   // 0x00BFE9BC

class CCharString {
public:
    void* PStringData;
    ~CCharString();                                      // 0x0099EAE0
};
#include "engine/CCountedPointer.h"

class CGraphicDataBank;
class CGraphicDataBankInit {                             // 44 bytes, trivially destructible (fields not needed here)
public:
    unsigned long Fields[11];
};
class CGraphicBankManager {
public:
    class CGraphicDataBankInfo {                         // 56 bytes
    public:
        CGraphicDataBankInit              Init;          // +0x00
        CCharString                       BankHandle;    // +0x2c
        CCountedPointer<CGraphicDataBank> GraphicDataBank;   // +0x30
    };
};

#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
typedef CGraphicBankManager::CGraphicDataBankInfo TElem;
template std::list<TElem>::iterator std::list<TElem>::erase(std::list<TElem>::iterator);
