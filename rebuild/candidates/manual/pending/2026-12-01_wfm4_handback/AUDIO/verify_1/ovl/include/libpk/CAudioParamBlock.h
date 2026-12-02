#ifndef FABLE_LIBPK_CAUDIOPARAMBLOCK_H
#define FABLE_LIBPK_CAUDIOPARAMBLOCK_H
#include "fable_compiler.h"
#include "libpk/CFader.h"
#include "engine/CString.h"

struct CSoundSystem;
// Descriptive libpk names used by the landed constructor and its GetPitch callers.
// The constructor at 00C0B200 installs the 9-slot table at 012B1E84. Slot 0 is SetSlot.
struct CAudioParamBlock {
    virtual void SetSlot(unsigned long slot, void* gain, void* pitch);
#ifdef FABLE_RETAIL_AUDIOPARAMBLOCK_GAIN_READERS
    // Opt-in (wfm4 AUDIO, rows 0x00C0AF90 / 0x00C0B060): slots 1 and 2 of the table at 012B1E84 (retail table read: slot 1 =
    // 0x00C0AF90, slot 2 = 0x00C0B060). Under the global libpk lock each returns the target (+4) / the current value (+0) of
    // gain m_gains[index] (wrapped once into [-pi, pi) for an angle gain), 0.0 for index >= 16. Descriptive names
    // (libpk has no PDB, RTTI or class strings); the index type is the slot siblings' `unsigned long` (SetSlot, 0x00C0AA40...).
    virtual float GetGainTarget(unsigned long index);   // slot 1, 0x00C0AF90
    virtual float GetGainValue(unsigned long index);    // slot 2, 0x00C0B060
#endif
    float GetPitch(float value, unsigned short mask) const;

    CRampedParam m_gains[16];
    float m_pitchFactors[8];
    CString m_gainNames[16];
    CString m_pitchNames[8];
    CSoundSystem* m_soundSystem;
};
FABLE_STATIC_ASSERT(offsetof(CAudioParamBlock, m_gains) == 0x04);
FABLE_STATIC_ASSERT(offsetof(CAudioParamBlock, m_pitchFactors) == 0x344);
FABLE_STATIC_ASSERT(offsetof(CAudioParamBlock, m_gainNames) == 0x364);
FABLE_STATIC_ASSERT(offsetof(CAudioParamBlock, m_pitchNames) == 0x3A4);
FABLE_STATIC_ASSERT(offsetof(CAudioParamBlock, m_soundSystem) == 0x3C4);
#endif
