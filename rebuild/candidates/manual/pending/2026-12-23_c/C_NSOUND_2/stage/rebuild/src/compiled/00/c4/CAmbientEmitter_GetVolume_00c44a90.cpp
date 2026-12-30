// CAmbientEmitter::GetVolume() const -- the emitter's ramped volume parameter (+4) times its owner's (+0) +0x160 scale
// Leaf: ?GetVolume@CAmbientEmitter@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44A90, 21 bytes (thiscall, float in st0).
// Name (naming wave 20, chunk 687): descriptive (libpk, no PDB) -- CAmbientEvent::Trigger 0x00C61D10 calls it on the emitter for the volume it hands
//   to the voice parameters (compared with 0.0f); the landed CPKVoiceHandle::UpdateScaledParameter 0x00C61F60 and the emitter's own 0x00C44AB0
//   call it too. Was the propagated CMouseCursor::TurnToPointer (a __fastcall free stub). The getter of the volume is
//   CSoundAtmosChannel::GetGain 0x00C38510.
#define FABLE_RETAIL_CSOUNDATMOSCHANNEL_GETGAIN
#include "libpk/CSoundAtmos.h"                      // CSoundAtmosChannel

class CAmbientEmitterOwner { public: unsigned char _pad[0x160]; float m_scale; };   // +0x160 (descriptive)
class CAmbientEmitter { public:
    CAmbientEmitterOwner*  m_pOwner;              // +0x00
    CSoundAtmosChannel*    m_pVolume;             // +0x04
    float GetVolume() const;
};
float CAmbientEmitter::GetVolume() const
{
    float v = m_pVolume->GetGain();
    return v * m_pOwner->m_scale;
}
