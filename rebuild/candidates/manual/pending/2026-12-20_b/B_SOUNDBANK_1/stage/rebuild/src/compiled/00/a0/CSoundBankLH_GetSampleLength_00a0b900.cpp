// CSoundBankLH::GetSoundDuration(long sound) const -- length in seconds of a sound of this bank; 0 without a library system or for an unknown sound
// Leaf: ?GetSoundDuration@CSoundBankLH@@UBEMJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0B900, 116 bytes, thiscall. Slot 6 of the table 0x0129C9DC.
// Name: the record of CASoundBank in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (slot 6 there); CSoundBankLH itself is in no PDB, the override carries the name.
// Callees: LHA::CET(CBank*, ETypes, unsigned int) 0x00C08750, ~CET 0x00C08780, LHA::CSystem::GetEventTriggers (+0x20), CEventTriggers::GetDriver (+4),
//   CDriver::GetApproxDurationInSecs (+0x10).
#include "engine/LHA_CEventTriggers.h"
#include "engine/LHA_CCustomDrivers.h"
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#include "engine/CSoundBankLH.h"

float CSoundBankLH::GetSoundDuration(long sound) const
{
    CSoundManagerLH* manager = Manager;
    if (manager->SoundSystem) {
        LHA::CDriver* driver = manager->SoundSystem->GetEventTriggers()->GetDriver(LHA::CET(BackendBank, LHA::CET::E_TYPE_NUM_ID, sound), 0, 0);
        if (!driver)
            return 0.0f;
        return driver->GetApproxDurationInSecs();
    }
    return 0.0f;
}
