// CSoundManagerLH::IsOutputConfigurationSetToHeadphones() -- true when the sound player reports the headphone output configuration
// Leaf: ?IsOutputConfigurationSetToHeadphones@CSoundManagerLH@@UAE_NXZ
// Name (agentSND, 2026-11-10): vtable slot 8 (+0x20); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was vfunc_8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E380, 30 bytes. Vtable 0x0129D2C4 (CSoundManagerLH, rtti-vtables.tsv) slot 8.
// Callees: the system's slot 6 (+0x18, GetPlayer), the player's slot 10 (+0x28).
// Shape: `== 0` on the long result is `neg ; sbb ; inc`; no system is the separate `xor al,al` exit.
// Layout: the sound system at +0x40 (as the landed CSoundManagerLH::SetEnableAtmos 0x00A3E3E0); the audio layer is not in Ego_r.pdb, so
// method and member names are descriptive.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129D2C4, so virtual, with the parameters of the base class (engine/CASoundManager.h). The self was ?IsOutputConfigurationSetToHeadphones@CSoundManagerLH@@QAE_NXZ.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#define FABLE_RETAIL_LHA_CENGINE_INTERFACE
#include "engine/CSoundManagerLH.h"
#include "engine/LHA_CEngine.h"

bool CSoundManagerLH::IsOutputConfigurationSetToHeadphones()
{
    if (SoundSystem)
        return SoundSystem->GetEngine()->GetOutputConfig() == LHA::CEngine::E_OUTPUT_CONFIG_HEADPHONES;
    return false;
}
