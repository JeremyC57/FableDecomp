// CSoundManagerLH::SendLibCommand(const CCharString& command) -- hand a console command to the audio library's debug system, when it exists
// Leaf: ?SendLibCommand@CSoundManagerLH@@UAEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3EAE0, 50 bytes, `ret 4`; the command call is a tail jump. Vtable 0x0129D2C4 slot 43.
// Callees: LHA::CSystem::GetDebugSystem, LHA::CDebugSystem::SendCommand on the string's characters (the empty string 0x0129AAF4 for no data).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "fable_string.h"
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::SendLibCommand(const CCharString& command)
{
    if (SoundSystem) {
        LHA::CDebugSystem* debug = SoundSystem->GetDebugSystem();
        if (debug)
            debug->SendCommand(command.GetAsCharArray());
    }
}
