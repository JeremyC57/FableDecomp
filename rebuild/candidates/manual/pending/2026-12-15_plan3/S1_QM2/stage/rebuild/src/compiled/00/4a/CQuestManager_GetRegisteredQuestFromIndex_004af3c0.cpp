// CQuestManager::GetRegisteredQuestFromIndex(long) const -- the registered quest name at index, or the shared empty name when out of range
// Leaf: ?GetRegisteredQuestFromIndex@CQuestManager@@QBEABVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AF3C0, oracle length 38 bytes.
// Retail bytes:  mov eax,[esp+4] ; test eax,eax ; jl E ; mov edx,[ecx+30h] ; sub edx,[ecx+2Ch] ; sar edx,2 ; cmp eax,edx ; jae E ; mov ecx,[ecx+2Ch] ; lea eax,[ecx+eax*4] ; ret 4 ; E: mov eax,offset CCharString::NullString ; ret 4
// Name: Ego_r.pdb + FableWin.pdb ?GetRegisteredQuestFromIndex@CQuestManager@@QBEABVCCharString@@J@Z (public const, returns a const
//   reference; the binders 0x00893570 / 0x00893690 / 0x00893730 / 0x008937D0 already spell it). The out-of-range result 0x013BD804 is
//   CCharString::NullString (?NullString@CCharString@@2V1@A, NF219).
// S1_QM2 (PLAN4 agent B, the CQuestManager header round): ported onto engine/CQuestManager.h (the typed RegisteredQuestNames +0x2C of the
//   SAVEGAMESTATE layout and the add-only opt-in FABLE_RETAIL_CQUESTMANAGER_GETREGISTEREDQUESTFROMINDEX). Was the stand-in
//   ?GetRegisteredQuestFromIndex@CQuestManager_Retail@@QAEPAVCCharString@@J@Z with a local retail-vector model and g_EmptyQuestName.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_NULLSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_GETREGISTEREDQUESTFROMINDEX
#include "fable_string.h"
#include "engine/CQuestManager.h"

const CCharString& CQuestManager::GetRegisteredQuestFromIndex(long index) const
{
    if (index >= 0 && (unsigned long)index < RegisteredQuestNames.size())
        return RegisteredQuestNames[index];
    return CCharString::NullString;
}
