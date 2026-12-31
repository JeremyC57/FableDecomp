// CSoundEmitterLH::RemoveInactiveSounds() -- when the sound system is up: erase every active sound whose player state is clear and whose progress has reached 1.0, then record whether any sound is left (+0x19)
// Leaf: ?RemoveInactiveSounds@CSoundEmitterLH@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AABCA0, 151 bytes (`ret`).
// Callees: the system's slot 6 (+0x18, GetPlayer), the player's slot 28 (+0x70: progress of a handle, state out),
// the list's out-of-line erase(iterator) @ 0x00AACBB0 (iterator by value in the argument area, result by hidden
// pointer), 1.0f @ 0x0122DED8.
// Model: engine/CSoundEmitterLH.h and engine/CSoundManagerLH.h; the sound system and its engine are LHA::CSystem and LHA::CEngine.
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#define FABLE_RETAIL_CSOUNDEMITTERLH_CLASS
#define FABLE_RETAIL_CSOUNDEMITTERLH_REMOVEINACTIVESOUNDS_ONE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_DECL
#include "engine/C3DVector.h"
#include "engine/CASoundManager.h"
#include "engine/CSoundManagerLH.h"
#include "engine/CSoundEmitterLH.h"

void CSoundEmitterLH::RemoveInactiveSounds()
{
    if (PManager->SoundSystem) {
        std::list<CCountedPointer<CActiveSound> >::iterator it = ActiveSounds.begin();
        while (it != ActiveSounds.end()) {
            CActiveSound* sound = it->Data;
            int state;
            float position = PManager->SoundSystem->GetEngine()->EventGetPosition(sound->SampleID, state);
            if (state == 0 && position >= 1.0f)
                it = ActiveSounds.erase(it);
            else
                ++it;
        }
        Playing = ActiveSounds.size() != 0;
    }
}
