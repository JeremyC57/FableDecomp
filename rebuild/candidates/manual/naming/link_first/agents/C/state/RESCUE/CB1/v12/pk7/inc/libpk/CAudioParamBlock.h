#ifndef FABLE_LIBPK_CAUDIOPARAMBLOCK_H
#define FABLE_LIBPK_CAUDIOPARAMBLOCK_H
#include "fable_compiler.h"
#include "libpk/CFader.h"
#include "engine/CString.h"

struct CSoundSystem;
// Descriptive libpk names used by the landed constructor and its GetPitch callers.
// The constructor at 00C0B200 installs the 9-slot table at 012B1E84. Slot 0 is SetSlot.
#ifdef FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
// Opt-in (kit C_PKTABLES_7, off by default; defines the whole class, with the class table 0x012B1E84). LHA::CSystem::GetMixer returns this object: it is the
// implementation of LHA::CMixer, whose nine virtual functions are the nine slots, in the order of the type records in FableWin.pdb and Ego_r.pdb.
// CAudioParamBlock itself is a descriptive name (libpk has no PDB and no RTTI).
#include "engine/LHA_CMixer.h"
struct CAudioParamBlock : public LHA::CMixer {
    CAudioParamBlock(CSoundSystem*);                                                        // 0x00C0B200
    ~CAudioParamBlock();                                                                    // 0x00C0A9A0
    virtual void SetGainSendFader(unsigned int fader, float gain, float time);              // slot 0: 0x00C0B380
    virtual float GetGainSendFader(unsigned int fader);                                     // slot 1: 0x00C0AF90
    virtual float GetInstantaneousGainSendFader(unsigned int fader);                        // slot 2: 0x00C0B060
    virtual unsigned int GetGainSendFaderCount();                                           // slot 3: 0x00C0AA10
    virtual void SetGainSendFaderName(unsigned int fader, const char* name);                // slot 4: 0x00C0AA40
    virtual void SetPitchSendFader(unsigned int fader, float pitch);                        // slot 5: 0x00C0AB60
    virtual float GetPitchSendFader(unsigned int fader);                                    // slot 6: 0x00C0AAD0
    virtual unsigned int GetPitchSendFaderCount();                                          // slot 7: 0x00C0AC00
    virtual void SetPitchSendFaderName(unsigned int fader, const char* name);               // slot 8: 0x00C0AC30
    void Update();                                                                          // 0x00C0AF20
    float GetGain(float value, unsigned short mask) const;                                  // 0x00C0B420
    float GetPitch(float value, unsigned short mask) const;                                 // 0x00C0B130
#else
struct CAudioParamBlock {
#ifdef FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
    CAudioParamBlock(CSoundSystem*);
    ~CAudioParamBlock();
#endif
    virtual void SetSlot(unsigned long slot, void* gain, void* pitch);
#ifdef FABLE_RETAIL_AUDIOPARAMBLOCK_GAIN_READERS
    // Opt-in (wfm4 AUDIO, rows 0x00C0AF90 / 0x00C0B060): slots 1 and 2 of the table at 012B1E84 (retail table read: slot 1 =
    // 0x00C0AF90, slot 2 = 0x00C0B060). Under the global libpk lock each returns the target (+4) / the current value (+0) of
    // gain m_gains[index] (wrapped once into [-pi, pi) for an angle gain), 0.0 for index >= 16. Descriptive names
    // (libpk has no PDB, RTTI or class strings); the index type is the slot siblings' `unsigned long` (SetSlot, 0x00C0AA40...).
    virtual float GetGainTarget(unsigned long index);   // slot 1, 0x00C0AF90
    virtual float GetGainValue(unsigned long index);    // slot 2, 0x00C0B060
#endif
#ifdef FABLE_RETAIL_AMBIENT_GAIN_PASS33
    float GetGain(float value, unsigned short mask) const; // 00C0B420
    float GetPitch(float value, unsigned short mask) const;
#else
    float GetPitch(float value, unsigned short mask) const;
#endif
#endif

    CRampedParam m_gains[16];
    float m_pitchFactors[8];
    CString m_gainNames[16];
    CString m_pitchNames[8];
    CSoundSystem* m_soundSystem;
};
FABLE_STATIC_ASSERT_AT(28, offsetof(CAudioParamBlock, m_gains) == 0x04);
FABLE_STATIC_ASSERT_AT(29, offsetof(CAudioParamBlock, m_pitchFactors) == 0x344);
FABLE_STATIC_ASSERT_AT(30, offsetof(CAudioParamBlock, m_gainNames) == 0x364);
FABLE_STATIC_ASSERT_AT(31, offsetof(CAudioParamBlock, m_pitchNames) == 0x3A4);
FABLE_STATIC_ASSERT_AT(32, offsetof(CAudioParamBlock, m_soundSystem) == 0x3C4);
#endif
