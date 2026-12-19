// Behaviour test for 0x00B10220 NParticleEngine::CPSCEmitterGeneric::CalcIsFinishedGeneratingParticles (model of the row's logic, a
// file-local EmitterModel with the row's offsets: LifeTimer +0x28, UseEmitterLifeSecs bit 23 of +0x30, EmitterLifeSecs +0x40).
#include "fable_compiler.h"
#include <cstdio>
struct EmitterModel { unsigned char _pad00[0x28]; long m_particlesGenerated; unsigned char _pad2c[4]; unsigned long m_flags; unsigned char _pad34[0xc]; unsigned long m_packedLifetime; bool CalcIsFinishedGeneratingParticles() const; };
static long g_clock = 0;
namespace NParticleEngine { long __fastcall GetTickRate() { return g_clock; } }
#include "engine/GFFloatToLongNear.h"
static FABLE_FORCEINLINE float RoundToDecimals(float value, long decimals)
{
    float scale = 1.0f; long i = decimals;
    do scale *= 10.0f; while (--i);
    float scaled = value * scale;
    return GFFloatToLongNear(scaled) / scale;
}
bool EmitterModel::CalcIsFinishedGeneratingParticles() const
{
    float elapsed = (float)NParticleEngine::GetTickRate();
    if (m_flags & 0x800000)
    {
        float unpacked = (float)(m_packedLifetime & 0x7fff) * (1.0f / 32767.0f);
        float lifetime = RoundToDecimals(unpacked * 300.0f, 2);
        if ((float)m_particlesGenerated > lifetime * elapsed)
            return true;
    }
    return false;
}
int main()
{
    EmitterModel e = {}; e.m_flags = 0; e.m_particlesGenerated = 1000; e.m_packedLifetime = 0x7fff; g_clock = 1;
    bool ok = !e.CalcIsFinishedGeneratingParticles();                 // not lifetime-limited
    e.m_flags = 0x800000; ok = ok && e.CalcIsFinishedGeneratingParticles();   // 1000 > 300*1
    g_clock = 4; ok = ok && !e.CalcIsFinishedGeneratingParticles();            // 1000 > 1200 is false
    e.m_packedLifetime = 0x7fff / 2; g_clock = 7; ok = ok && !e.CalcIsFinishedGeneratingParticles();  // lifetime 149.99 (2 decimals) * 7 = 1049.93 > 1000 -> false
    ok = ok && !(e.m_particlesGenerated > 149.99f * 7);
    std::printf(ok ? "00b10220_TEST PASS\n" : "00b10220_TEST FAIL\n"); return ok ? 0 : 1;
}