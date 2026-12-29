#ifndef FABLE_LIBPK_CSOUNDPOSITION_H
#define FABLE_LIBPK_CSOUNDPOSITION_H
#include "engine/C3DVector.h"
// The 16-byte libpk position holds three coordinates and the head-relative flag.
// The retail constructor at 00C20390 initializes the fields and preserves padding.
struct CSoundPosition {
    C3DVector Position;
    bool Relative;
    CSoundPosition();
#ifdef FABLE_RETAIL_CSOUNDPOSITION_GETDISTANCE
    float GetDistance(const C3DVector& listener) const;                  // opt-in (row 0x00C34440): 0x00C20340
#endif
};
#ifdef FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#include "libpk/CFloatPair.h"
#endif
// The getter at 00C34600 copies the value from the holder at event offset 0x38.
#ifdef FABLE_RETAIL_SOUND_EVENT_LEVELS_PASS33
struct SVoiceLevels {                                       // 0x14 bytes
    float          Gain;
    float          VoiceGain;
    float          Pitch;
    float          VoicePitch;
    unsigned short GainSendFaders;
    unsigned short PitchSendFaders;
    SVoiceLevels() : Gain(1.0f), VoiceGain(1.0f), Pitch(1.0f), VoicePitch(1.0f), GainSendFaders(0), PitchSendFaders(0) {}
};
#endif
#ifdef FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
struct SPKPlaybackRequest;
struct SVoiceLevels;
#endif
struct CQuadHolder {
    CSoundPosition Value;
#ifdef FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
    CQuadHolder();
#ifdef FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
    void Set(const SPKPlaybackRequest*, const SVoiceLevels*);
#endif
    long m_mode;
#ifdef FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
    CFloatPair Distance, Fade;
#ifdef FABLE_RETAIL_CQUADHOLDER_FADE_AMOUNT
    float FadeAmount;                                                    // opt-in (row 0x00C34440): how much of the fade is applied (0x00C344B1 `fmul [esi+24h]`)
#else
    long Reserved24;
#endif
#else
    unsigned char reserved14[0x14];
#endif
#ifdef FABLE_RETAIL_SOUND_EVENT_LEVELS_PASS33
    float m_pan;
    SVoiceLevels Levels;
#else
    float m_pan, m_baseGain, m_userGain, m_basePitch, m_userPitch;
#ifdef FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
    unsigned short Flags, Reserved3e;
#else
    unsigned char reserved3c[4];
#endif
#endif
#elif defined(FABLE_RETAIL_EVENT_MIX_FIELDS)
    unsigned char reserved10[0x18];
    float m_pan, m_baseGain, m_userGain;
    unsigned char reserved34[0xc];
#endif
#ifdef FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
    int SetUserGain(float);
    int SetUserPitch(float);
    int Set2DPosition(float);
    int Set3DPosition(const CSoundPosition&);
#endif
    CSoundPosition GetValue() const;
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
    float GetGain(const struct CSoundEventManager*) const;
    float GetPitch(const struct CSoundEventManager*) const;
    float GetPan() const;
#endif
};
#ifdef FABLE_RETAIL_LISTENER_HOLDER_BODY_PASS23
inline CSoundPosition CQuadHolder::GetValue() const { return Value; }
#endif
#endif
