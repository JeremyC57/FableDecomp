// CSoundBankLH::IsCriteriaRegistered(const CCharString& criteria) const -- whether the open bank has a sound under this text
// Leaf: ?IsCriteriaRegistered@CSoundBankLH@@UBE_NABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0BA40, 114 bytes, thiscall. Slot 9 of the table 0x0129C9DC.
// Name: the record of CASoundBank in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (slot 9 there); CSoundBankLH itself is in no PDB, the override carries the name.
// Callees: LHA::CET(CBank*, const char*) 0x00C08720, ~CET 0x00C08780, LHA::CSystem::GetEventTriggers (+0x20), CEventTriggers::GetDriver (+4).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/LHA_CEventTriggers.h"
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#include "engine/CSoundBankLH.h"

bool CSoundBankLH::IsCriteriaRegistered(const CCharString& criteria) const
{
    CSoundManagerLH* manager = Manager;
    if (manager->SoundSystem && BackendBank) {
        LHA::CDriver* driver = manager->SoundSystem->GetEventTriggers()->GetDriver(LHA::CET(BackendBank, criteria.GetAsCharArray()), 0, 0);
        bool registered = driver != 0;
        return registered;
    }
    return false;
}
