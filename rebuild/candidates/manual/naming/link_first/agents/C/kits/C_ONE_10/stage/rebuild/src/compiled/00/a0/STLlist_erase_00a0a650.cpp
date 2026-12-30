// std::list::erase(std::list<CMeshBankManager::CMeshDataBankInfo>::iterator position) -- list<CMeshDataBankInfo>: unlink one mesh-bank record, release its bank pointer and handle string, free the node and return the next position
// Leaf: ?erase@?$list@VCMeshDataBankInfo@CMeshBankManager@@V?$allocator@VCMeshDataBankInfo@CMeshBankManager@@@std@@@std@@QAE?AU?$_List_iterator@VCMeshDataBankInfo@CMeshBankManager@@U?$_Nonconst_traits@VCMeshDataBankInfo@CMeshBankManager@@@std@@@2@U32@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0A650, 97 bytes, `__fastcall` (the list in ecx, unused), hidden
//   iterator result + position on the stack, `ret 8`.
// Identity: the node's data (+8) is a 12-byte {CCharString +0; CCountedPointer +4} = Ego_r.pdb
//   CMeshBankManager::CMeshDataBankInfo {CCharString BankHandle; CCountedPointer<CMeshDataBank> MeshDataBank}, the
//   element of CMeshBankManager::MeshDataBanks; both callers (0x00A09E3A, 0x00A09E9F) sit in CMeshBankManager's
//   CloseGraphicBank / FlushUnusedBanks run (0x00A09DC0..), next to _Cons_val<allocator<CMeshDataBankInfo>, ...>.
//   The manifest's "list<CGraphicBankManager::CGraphicDataBankInfo>::erase" is propagated from 0x009F8920.
// Callees: operator delete @ 0x00BFE9BC (the count block), CCharString::~CCharString @ 0x0099EAE0, free @ 0x00BFEA14
//   (the node); the bank is deleted through the count block's DeleteFunc.
// Shape: the same STLport `list::erase` as 0x009F8920 over the smaller record (the data address formed once in esi).
extern "C" void __cdecl free(void* block);               // 0x00BFEA14 (import thunk)
void __cdecl operator delete(void* p);                   // 0x00BFE9BC

class CCharString {
public:
    void* PStringData;
    ~CCharString();                                      // 0x0099EAE0
};
#include "engine/CCountedPointer.h"

class CMeshDataBank;
class CMeshBankManager {
public:
    class CMeshDataBankInfo {                            // 12 bytes
    public:
        CCharString                    BankHandle;       // +0x00
        CCountedPointer<CMeshDataBank> MeshDataBank;     // +0x04
    };
};

#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
typedef CMeshBankManager::CMeshDataBankInfo TElem;
template std::list<TElem>::iterator std::list<TElem>::erase(std::list<TElem>::iterator);
