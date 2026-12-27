// CSoundManagerLH::GetMusicOffset() -- read the music stream offset
// Leaf: ?GetMusicOffset@CSoundManagerLH@@UAE_NAAM@Z
// Name (agentSND, 2026-11-10): vtable slot 49 (+0xC4); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was vfunc_49.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3E480, length 41 bytes (48 with padding).
// Vtable 0x0129D2C4 (CSoundManagerLH, rtti-vtables.tsv) slot 49.
// Shape: null test of +0x40 jumping to the shared `xor al,al ; ret 4` tail at the end, slot 5 (+0x14) on the
// object, slot 6 (+0x18) on its result with the argument, `cmp eax,2 ; jne` to the same tail, `mov al,1`:
// the nested `if (p) { if (... == 2) return true; } return false;` form with a bool result.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129D2C4, so virtual, with the parameters of the base class (engine/CASoundManager.h). The self was ?GetMusicOffset@CSoundManagerLH@@UAE_NJ@Z.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#include "engine/CSoundManagerLH.h"
#include "engine/LHA_CMusicSystem.h"

bool CSoundManagerLH::GetMusicOffset(float& offset)
{
    if (SoundSystem) {
        if (SoundSystem->GetMusicSystem()->GetEngineStatus(offset) == LHA::CMusicSystem::E_STATUS_PLAYING)
            return true;
    }
    return false;
}
