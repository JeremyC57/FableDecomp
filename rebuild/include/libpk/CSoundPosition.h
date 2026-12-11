#ifndef FABLE_LIBPK_CSOUNDPOSITION_H
#define FABLE_LIBPK_CSOUNDPOSITION_H
#include "engine/C3DVector.h"
// The 16-byte libpk position holds three coordinates and the head-relative flag.
// The retail constructor at 00C20390 initializes the fields and preserves padding.
struct CSoundPosition {
    C3DVector Position;
    bool Relative;
    CSoundPosition();
};
// The getter at 00C34600 copies the value from the holder at event offset 0x38.
struct CQuadHolder {
    CSoundPosition Value;
#ifdef FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
    CQuadHolder();
    long m_mode;
    unsigned char reserved14[0x14];
    float m_pan, m_baseGain, m_userGain, m_basePitch, m_userPitch;
    unsigned char reserved3c[4];
#elif defined(FABLE_RETAIL_EVENT_MIX_FIELDS)
    unsigned char reserved10[0x18];
    float m_pan, m_baseGain, m_userGain;
    unsigned char reserved34[0xc];
#endif
    CSoundPosition GetValue() const;
};
#ifdef FABLE_RETAIL_LISTENER_HOLDER_BODY_PASS23
inline CSoundPosition CQuadHolder::GetValue() const { return Value; }
#endif
#endif
