// CSoundManagerLH::SetHeadroomBits() -- set the output headroom bits
// Leaf: ?SetHeadroomBits@CSoundManagerLH@@UAEXK@Z
// Name (agentSND, 2026-11-10): vtable slot 53 (+0xD4); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was vfunc_53.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E330, 23 bytes, `ret 4`. Vtable 0x0129D2C4 (CSoundManagerLH, rtti-vtables.tsv) slot 53.
// Callees: the system's slot 6 (+0x18, GetPlayer), the player's slot 0 as a sibling-call `jmp [edx]` (argument forwarded in place).
// Layout: the sound system at +0x40 (as the landed CSoundManagerLH::vfunc_2 0x00A3E3E0); the audio layer is not in Ego_r.pdb, so
// method and member names are descriptive.
// Shape: the member tested and re-used (`mov eax,[ecx+40h] ; test ; mov ecx,eax`); a named local keeps it in ecx.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129D2C4, so virtual, with the parameters of the base class (engine/CASoundManager.h). The self was ?SetHeadroomBits@CSoundManagerLH@@QAEXJ@Z.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#define FABLE_RETAIL_LHA_CENGINE_INTERFACE
#include "engine/CSoundManagerLH.h"
#include "engine/LHA_CEngine.h"

void CSoundManagerLH::SetHeadroomBits(unsigned long bits)
{
    if (SoundSystem)
        SoundSystem->GetEngine()->SetHeadroomBits(bits);
}
