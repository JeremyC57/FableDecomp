// NParticleEngine::CPSCUpdateNormal::GetParticleLifeSecs(float& lifeSecs) -- report the particle life: ParticleLifeSecs when UseParticleLifeSecs is set, else SystemLifeSecs when UseSystemLifeSecs is set, else zero; always returns true
// Retail: Fable.exe @ 0x00B0F8E0, 30 bytes (row padded to 64). Virtual slot 21 of NParticleEngine::CPSCUpdateNormal's
// vtable 0x0129FC1C; PDB name ?GetParticleLifeSecs@CPSCUpdateNormal@NParticleEngine@@UAE_NAAM@Z (FableWin.pdb).
// Layout (Ego_r.pdb CPSCUpdateNormal, 0xa8 bytes): the flag word at +0x0c holds FadeInEndInteger:10,
// FadeOutBeginInteger:10, UseParticleLifeSecs (bit 20 = 0x100000), UseRandomRotationAxis, UseRandomInitialRotation,
// UseAccelerationParam, StayWithEmitter, UseSystemLifeSecs (bit 25 = 0x2000000); SystemLifeSecs +0x18,
// ParticleLifeSecs +0x1c. No engine header exists for the class, so this is a local model of those members.
// Shape: ONE nested float ternary assigned through the reference. VC7.1 evaluates each arm on the x87 (`fld`) and
// tail-duplicates the join (`mov eax,[esp+4] ; fstp [eax] ; mov al,1 ; ret 4`) into every arm. Separate if/return
// arms copy the floats with integer moves instead. The fall-back is the retail 0.0f constant 0x0122DEDC (a global,
// so `fld [mem]`, never `fldz`).

// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared NParticleEngine::CPSCBase (its engine header under the landed
// define block below, copied from the landed includer 00/b1/NParticleEngineCPSCAttractor_DatabaseClone_00b18740.cpp). CPSCUpdateNormal stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#include "engine/CPSCBase.h"

namespace NParticleEngine {
class CPSCUpdateNormal : public NParticleEngine::CPSCBase  { public:
    unsigned long FadeInEndInteger : 10;    // +0x0c
    unsigned long FadeOutBeginInteger : 10;
    unsigned long UseParticleLifeSecs : 1;  // bit 20
    unsigned long UseRandomRotationAxis : 1;
    unsigned long UseRandomInitialRotation : 1;
    unsigned long UseAccelerationParam : 1;
    unsigned long StayWithEmitter : 1;
    unsigned long UseSystemLifeSecs : 1;    // bit 25
    unsigned long _flags26 : 6;
    unsigned char _pad10[0x08];             // +0x10 bool flags, DecalEmitterName
    float SystemLifeSecs;                   // +0x18
    float ParticleLifeSecs;                 // +0x1c
    bool GetParticleLifeSecs(float& lifeSecs);
};

bool CPSCUpdateNormal::GetParticleLifeSecs(float& lifeSecs)
{
    lifeSecs = UseParticleLifeSecs ? ParticleLifeSecs
             : (UseSystemLifeSecs ? SystemLifeSecs : 0.0f);
    return true;
}
}