// CDriveManager::Initialise(CSystemManager* system_manager) -- remember the owning system manager and report success
// Leaf: ?Initialise@CDriveManager@@QAE?AW4ESystemCode@@PAVCSystemManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E4AD0, 15 bytes: `mov eax,[esp+4] ; mov [ecx+4],eax ; mov eax,1 ; ret 4`.
// HP34 (2026-12-01, F562-2): onto engine/CDriveManager.h with the header-lane opt-in FABLE_RETAIL_CDRIVEMANAGER_INITIALISE; Ego_r.pdb +
//   FableWin.pdb ?Initialise@CDriveManager@@QAE?AW4ESystemCode@@PAVCSystemManager@@@Z, returning SYS_OK (1) of engine/CSystemManager.h's
//   ESystemCode. Identity (NF562, NF542-2): retail 0x009E4AD0 and Ego_r 0x00B36590 are byte-identical, and retail CSystemManager::Initialise
//   0x009A6610 calls it after Reset<CDriveManager> and before Uninitialise exactly where Ego_r 0x00AF46B0 calls CDriveManager::Initialise.
//   Was the stand-in self ?Initialise@CDriveManager_Methods@@QAEHPAVCSystemManager@@@Z (a row-local derived class returning int).
#define FABLE_RETAIL_CSYSTEMMANAGER
#include "engine/CSystemManager.h"
#define FABLE_RETAIL_CDRIVEMANAGER_INITIALISE
#include "engine/CDriveManager.h"

ESystemCode CDriveManager::Initialise(CSystemManager* system_manager)
{
    SystemManager = system_manager;
    return SYS_OK;
}
