// CMeshBankManager::FlushUnusedBanks() -- erase the first bank that nobody else holds
// Leaf: ?FlushUnusedBanks@CMeshBankManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A09E70, length 55 bytes.
// Callees: 0x00A0A650 (the list's erase, thiscall on the list at +8 with the hidden result pointer and the iterator by value). Shape: a 4-byte frame slot for the result, the list in ecx, the sentinel in esi, the loop head aligned, `ret`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_DECL
#define FABLE_RETAIL_CMESHBANKMANAGER_CTOR_DTOR
#define FABLE_RETAIL_CMESHBANKMANAGER_CLOSEMESHBANK_ONE
#include "engine/CMeshBankManager.h"

void CMeshBankManager::FlushUnusedBanks()
{
    for (std::list<CMeshDataBankInfo>::iterator it = MeshDataBanks.begin(); it != MeshDataBanks.end(); ++it) {
        if (it->MeshDataBank.GetReferenceCount() == 1) {
            MeshDataBanks.erase(it);
            return;
        }
    }
}
