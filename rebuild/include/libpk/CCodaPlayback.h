#ifndef FABLE_LIBPK_CCODAPLAYBACK_H
#define FABLE_LIBPK_CCODAPLAYBACK_H
#include "engine/CodaSourceTypes.h"
class C3DVector;
struct CPanel;
struct CCodaPlayback {                          // vtable 0x012B4034 (landed rows 0x00C275E0 / 0x00C27670 / 0x00C27760 name it CCodaPlayback_<addr>)
    virtual void SetSourceProperty20(float value);                        // slot 0 (0x00C275E0, landed)
    virtual void SetVolume(CPanel* panel, float volume);                   // slot 1 (0x00C27620)
    unsigned char _pad04[8];
    CHANDLE       m_pSource;                    // +0x0C
    long          m_loopsLeft;                  // +0x10 -1 forever, 0 last pass
    unsigned long m_loopPoint;                  // +0x14 play position that ends one pass
    long          m_bArmed;                     // +0x18 position went back below the loop point
    unsigned char _pad1c[4];
    unsigned long m_length;                     // +0x20 source length (landed 0x00C27760)
    bool          m_bLooping;                   // +0x24
    bool          m_b3D;                        // +0x25
    bool          m_bStarted;                   // +0x26
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void SetSourcePropertyFC(float value);                        // slot 6 (0x00C27670, landed)
    virtual void SetPosition(const C3DVector& position);                   // slot 7 (0x00C27550)
};

#endif
