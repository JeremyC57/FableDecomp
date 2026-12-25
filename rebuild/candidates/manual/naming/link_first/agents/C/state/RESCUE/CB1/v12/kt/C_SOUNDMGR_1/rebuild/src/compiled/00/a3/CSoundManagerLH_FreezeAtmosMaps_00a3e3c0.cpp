// CSoundManagerLH::FreezeAtmosMaps() -- freeze or unfreeze the atmos maps
// Leaf: ?FreezeAtmosMaps@CSoundManagerLH@@UAEX_N@Z
// Name (agentSND, 2026-11-10): vtable slot 50 (+0xC8); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was vfunc_50.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E3C0, 24 bytes, `ret 4`. Vtable 0x0129D2C4 (CSoundManagerLH, rtti-vtables.tsv) slot 50.
// Callees: the system's slot 3 (+0x0c, GetOutput, as in the landed vfunc_2 0x00A3E3E0), the output's slot 2 (+0x08) as a sibling-call `jmp`.
// Layout: the sound system at +0x40 (as the landed CSoundManagerLH::vfunc_2 0x00A3E3E0); the audio layer is not in Ego_r.pdb, so
// method and member names are descriptive.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129D2C4, so virtual, with the parameters of the base class (engine/CASoundManager.h). The self was ?FreezeAtmosMaps@CSoundManagerLH@@QAEXJ@Z.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#include "engine/CSoundManagerLH.h"
#include "engine/LHA_CAtmosSystem.h"

void CSoundManagerLH::FreezeAtmosMaps(bool freeze)
{
    if (SoundSystem)
        SoundSystem->GetAtmosSystem()->FreezeMaps(freeze);
}
