// CSoundEventManager::UpdateReverb() -- ticks the reverb fader and passes its level to the playbacks; new parameters go to the audio resources only once
//   the old reverb's tail is over, and then the fader fades in again
// Leaf: ?UpdateReverb@CSoundEventManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C12040, 82 bytes. One caller, CSoundEventManager::Update 0x00C12880 (0x00C12901).
// Evidence: `this` is the manager of 0x00C12880; +0x7D8 is its fader, and SetReverbParameters 0x00C11860 (LHA::CEngine slot 35) fills +0x82C, sets +0x828
//   and starts the fade out. The former name CV_BordelloScript::HeroWorksInBrothel was a propagated label.
// Descriptive name (libpk has no PDB or RTTI; three PDBs searched, type records included); basis in rebuild/oracles/descriptive_names.tsv.
// Shape: `&m_fader` is held in edi for all three fader calls, `this` in esi; the last statement is a tail jump.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
#define FABLE_RETAIL_CAUDIORESOURCES_SETREVERBPARAMETERS
#include "libpk/CSoundEventManager.h"
#include "libpk/CAudioResources.h"

void CSoundEventManager::UpdateReverb()
{
    m_fader.Update();
    UpdatePlaybackReverbLevels();
    if (ReverbParametersChanged && m_fader.IsTailOver()) {
        Resources->SetReverbParameters(ReverbParameters);
        ReverbParametersChanged = false;
        m_fader.FadeIn();
    }
}
