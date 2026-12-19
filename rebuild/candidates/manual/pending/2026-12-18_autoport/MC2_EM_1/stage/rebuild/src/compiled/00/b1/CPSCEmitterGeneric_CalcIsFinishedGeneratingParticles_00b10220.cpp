// NParticleEngine::CPSCEmitterGeneric::CalcIsFinishedGeneratingParticles() const -- a lifetime-limited emitter is finished once its emitted count reaches rate x elapsed: the 15-bit packed lifetime (0..300 s, rounded to 2 decimals) times the elapsed global time compared with the particles generated so far
// Leaf: ?CalcIsFinishedGeneratingParticles@CPSCEmitterGeneric@NParticleEngine@@ABE_NXZ
// Names (MC2 respell, bytes unchanged): FableWin.pdb / Ego_r.pdb spell this the private const member of NParticleEngine::CPSCEmitterGeneric
//   (`ABE`; was the file-local `?CalcIsFinishedGeneratingParticles@CPSCEmitterGeneric@@QBE_NXZ`, which the caller Update 0x00B11C70 cannot
//   bind); the model is now engine/CPSCEmitterGeneric.h (LifeTimer +0x28, UseEmitterLifeSecs bit 23 of +0x30, EmitterLifeSecs +0x40).
// Retail-asm: 0x00B10286 `fld dword ptr [esp+4] ; fistp dword ptr [esp+8]` -- the engine's inline-assembly ROUND helper (the scaled value is stored to the helper's by-value copy and reloaded for a bare dword fistp; VC7.1 C++ `(long)x` calls __ftol2 and /QIfist emits `fistp qword` without the reload); the asm block also makes VC spill the elapsed time to [esp+10h] across it.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongNear.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B10220, length 148 bytes (padded to 160).
// Callees: the global particle clock getter @ 0x00AEA9F0 (returns the long @ 0x01399504; manifest "GFGetPreMainMemoryUsed").
// Globals: 4294967296.0f @ 0x0122DCB4 (unsigned fix-up), 1/32767 @ 0x0129C81C, 300.0f @ 0x01238808, 10.0f @ 0x01237F0C, 1.0f @ 0x0122DED8.
// Shape: `unpacked` and the x300 scale are separate statements (VC7.1 folds adjacent constant multiplies); the power-of-ten loop is a do-while; the comparison is written particles > lifetime*elapsed (test ah,41h ; jne).
// Shape: the packed field is decoded by an inline quantiser: unsigned-to-float, scale, then rounded to two decimals with
// an inline power-of-ten loop and an inline float-to-int helper -- retail's helper is a bare dword `fistp` after a
// float store/reload (inline asm in the original): lane gap.
#define FABLE_RETAIL_CPSCEMITTERGENERIC_GENERATEPARTICLE
#define FABLE_RETAIL_CPSCEMITTERGENERIC_UPDATE
#include "fable_compiler.h"
#include "engine/CPSCEmitterGeneric.h"
// the engine's inline-assembly float-to-long helper, expanded in place (the by-value parameter is homed in a dead slot)
#include "engine/GFFloatToLongNear.h"

static FABLE_FORCEINLINE float RoundToDecimals(float value, long decimals)
{
    float scale = 1.0f;
    long i = decimals;
    do
        scale *= 10.0f;
    while (--i);
    float scaled = value * scale;
    return GFFloatToLongNear(scaled) / scale;
}

namespace NParticleEngine {
long FABLE_FASTCALL GetTickRate();   // 0x00AEA9F0, FableWin.pdb ?GetTickRate@NParticleEngine@@YIJXZ

bool CPSCEmitterGeneric::CalcIsFinishedGeneratingParticles() const
{
    float elapsed = (float)GetTickRate();
    if (UseEmitterLifeSecs)
    {
        float unpacked = (float)EmitterLifeSecs * (1.0f / 32767.0f);   // separate statements: VC7.1 would fold the two constants
        float lifetime = RoundToDecimals(unpacked * 300.0f, 2);
        if ((float)LifeTimer > lifetime * elapsed)
            return true;
    }
    return false;
}
}
