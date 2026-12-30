// CAudioParamBlock::Update() -- advance every ramped gain parameter whose ramp has not finished by one tick (1000 / the owner's tick rate) and, when any moved, mark the gain of the event manager as changed and update the music player, when there is one
// Leaf: ?Update@CAudioParamBlock@@QAEXXZ
// Naming (naming wave 21, DECISIONS_W20_RESOLVED): CAudioOwner -> CSoundSystem, the one class name for vtable 0x012B1E24 (the libpk sound system CreateSoundSystem_00c096e0 0x00C096E0 returns and the landed CSoundManagerLH ctor 0x00A3EF00 drives; descriptive, libpk has no PDB).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0AF20, 108 bytes (`ret`; the music player's update is a tail `jmp`). Descriptive
//   names (no PDB covers this library): the manifest's "NUISystem_CComponent_UpdateAnimation" is propagated. Callers:
//   the end of the landed block constructor 0x00C0B200 ("Finish") and CSoundSystem::Update 0x00C091F0.
// Callees: CRampedParam::Update(float) @ 0x00C0B7B0, CSoundEventManager::MarkGainChanged @ 0x00C11180 and CSoundPlayer::UpdateGain
//   @ 0x00C15B90 (the sound system has the event manager at +0x38, the music player at +0x60).
// Constants: 1000.0 @ 0x01252370.
// Shape: the sixteen-slot loop is strength-reduced (esi walks +0x1c of each slot: `fld [esi]` = duration,
//   `fld [esi-4]` = time: `time != duration` loads the right operand first; ebx counts down); the "any moved" flag lives in cl, so the float argument's slot is made by
//   `push ecx` and the flag rematerialised (`mov cl,1`) after the call.
#define FABLE_RETAIL_CSOUNDPLAYER_CLASS
#define FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_CHANGE_BITS
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#define FABLE_RETAIL_CRAMPEDPARAM_APPLYGAINTOFRAME
#include "libpk/CAudioParamBlock.h"
#include "libpk/CSoundSystemOwner.h"

void CAudioParamBlock::Update()
{
    bool changed = false;
    for (int i = 0; i < 16; ++i) {
        if (m_gains[i].m_time != m_gains[i].m_duration) {
            m_gains[i].Update(1000.0f / m_soundSystem->UpdateRate);
            changed = true;
        }
    }
    if (changed) {
        m_soundSystem->EventManager->MarkGainChanged();
        if (m_soundSystem->Player)
            m_soundSystem->Player->UpdateGain();
    }
}