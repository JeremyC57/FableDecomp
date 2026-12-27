// CSoundManagerLH::SetOutputConfigurationToHeadphones() -- tell the sound player whether the output is headphones
// Leaf: ?SetOutputConfigurationToHeadphones@CSoundManagerLH@@UAEX_N@Z
// Name (agentSND, 2026-11-10): vtable slot 7 (+0x1C); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was vfunc_7.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E350, 41 bytes, `ret 4`. Vtable 0x0129D2C4 (CSoundManagerLH, rtti-vtables.tsv) slot 7.
// Callees: the system's slot 6 (+0x18, GetPlayer), the player's slot 9 (+0x24) as a sibling-call `jmp` with `!disabled` stored over
// the argument slot. The player slot takes an int (BOOL): `xor ecx,ecx ; test bl,bl ; sete cl` (the bool argument parks in ebx so ecx
// can be zeroed first); a bool parameter gives the SetEnableAtmos 0x00A3E3E0 shape (`sete cl` without the xor).
// Layout: the sound system at +0x40 (as the landed CSoundManagerLH::SetEnableAtmos 0x00A3E3E0); the audio layer is not in Ego_r.pdb, so
// method and member names are descriptive.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129D2C4, so virtual, with the parameters of the base class (engine/CASoundManager.h). The self was ?SetOutputConfigurationToHeadphones@CSoundManagerLH@@QAEX_N@Z.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#define FABLE_RETAIL_LHA_CENGINE_INTERFACE
#include "engine/CSoundManagerLH.h"
#include "engine/LHA_CEngine.h"

void CSoundManagerLH::SetOutputConfigurationToHeadphones(bool headphones)
{
    if (SoundSystem)
        SoundSystem->GetEngine()->SetOutputConfig(headphones ? LHA::CEngine::E_OUTPUT_CONFIG_HEADPHONES : LHA::CEngine::E_OUTPUT_CONFIG_SPEAKERS);
}
