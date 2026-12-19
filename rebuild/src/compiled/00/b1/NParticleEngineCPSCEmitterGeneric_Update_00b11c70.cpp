// NParticleEngine::CPSCEmitterGeneric::Update(CParticleSystem& system, const CParticleUpdateParameters<unsigned long, unsigned long>& params, bool& alive) -- per-frame emitter step: start delay, initial burst, rate-based particle generation and the finished test
// Leaf: ?Update@CPSCEmitterGeneric@NParticleEngine@@UAEXAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AA_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B11C70, 1603 bytes, thiscall, `ret 0Ch`; the CPSCBase::Update slot. FableWin.pdb + Ego_r.pdb name it
//   (Ego_d carved 0x00AD2D60).
// Body: the same fourteen quantised field decodes as the landed sibling GenerateParticle 0x00B10B10 (same order, same RoundToDecimals /
//   GetUnitFloat helpers); retail runs every one of them (each keeps its `fistp`, the asm helper cannot be dropped) but only the timeline,
//   start-time and particles-per-second values are read afterwards, so the unused ones lose their final divide. Then: first call arms
//   LifeTimer = -round(tickRate * startTime); a negative timer counts up (only while timer / rate + start < timeline when
//   UseEmitterTimelineSecs) and keeps the system alive; FinishedGenerating returns; else alive, a parent emitter with particle creation
//   disabled returns; the emitter-position descriptor is fetched (GetUpdateParamDesc, result ignored); tick 0 makes the burst
//   GFRandom(2 * rand) + start - rand and finishes an emitter with pps < DELTA_NOTIONAL_ZERO; then one GenerateParticle per
//   tickRate / pps step while NextGenerateTime < 1, the remainder carried; the timer step again; CalcIsFinishedGeneratingParticles sets
//   FinishedGenerating.
// Shape: the timer step as one `!UseEmitterTimelineSecs || t < timeline` condition (VC7.1 duplicates the increment into both paths, a
//   memory `inc` after the compare and a register one after `fstp st(0)`, 0x00B1214A / 0x00B1215B; two nested ifs CSE the timer load and
//   spill it for the fild); the random seed fetched into a local before the GFRandom call (retail calls GetRandomSeed before it loads the
//   +0x30 word once into edi, 0x00B121B5).
// Callees: GetTickRate 0x00AEA9F0, GetOneOverTickRate 0x00AEAA00, GetRandomSeed 0x00AEAAD0, GFRandom 0x004CDAE0,
//   CParticleUpdateParameters<unsigned long, unsigned long>::GetUpdateParamDesc 0x00B15B50, GenerateParticle 0x00B10B10,
//   CalcIsFinishedGeneratingParticles 0x00B10220; inline CParticleSystem::GetParentEmitter and CParticleEmitter::IsParticleCreationDisabled
//   (FableWin.pdb, bit 6 of the emitter's +0x40 word). Global DELTA_NOTIONAL_ZERO 0x0129BA3C (1e-4f).
// Descriptive names (no original found): GetUnitFloat, RoundToDecimals (row-local helpers, the landed siblings' names).
// Retail-asm: 0x00B11CB5 `fld dword ptr [esp+0Ch]` + 0x00B11CB9 `fistp dword ptr [esp+8]` (and every other decode, plus the start-delay
//   rounding at 0x00B12108) -- the engine's inline-assembly float-to-long helper GFFloatToLongNear (engine/GFFloatToLongNear.h); VC7.1 C++
//   `(long)x` calls __ftol2 and /QIfist emits `fistp qword`. Same helper as GenerateParticle / GetRandomRadius; this row carries no asm.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_ISPARTICLECREATIONDISABLED
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_GETUPDATEPARAMDESC
#define FABLE_RETAIL_CPSCEMITTERGENERIC_GENERATEPARTICLE
#define FABLE_RETAIL_CPSCEMITTERGENERIC_UPDATE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"
#include "engine/CParticleUpdateParameters.h"
#include "engine/CParticleSystem.h"
#include "engine/CPSCEmitterGeneric.h"
#include "engine/GFFloatToLongNear.h"
unsigned long FABLE_FASTCALL GFRandom(unsigned long range, unsigned long* seed);   // 0x004CDAE0 ?GFRandom@@YIKKPAK@Z
extern const float DELTA_NOTIONAL_ZERO;                                           // 0x0129BA3C ?DELTA_NOTIONAL_ZERO@@3MB
static FABLE_FORCEINLINE float RoundToDecimals(float value, long decimals)
{
    float scale = 1.0f;
    for (long i = decimals; i; --i)
        scale *= 10.0f;
    float scaled = value * scale;
    return (GFFloatToLongNear(scaled) / scale);
}
namespace NParticleEngine {
long FABLE_FASTCALL GetTickRate();                                           // 0x00AEA9F0 ?GetTickRate@NParticleEngine@@YIJXZ
float FABLE_FASTCALL GetOneOverTickRate();                                   // 0x00AEAA00 ?GetOneOverTickRate@NParticleEngine@@YIMXZ
unsigned long& FABLE_FASTCALL GetRandomSeed();                               // 0x00AEAAD0 ?GetRandomSeed@NParticleEngine@@YIAAKXZ
static FABLE_FORCEINLINE float GetUnitFloat(const unsigned long& value, float oneOverMax) { return (float)value * oneOverMax; }

void CPSCEmitterGeneric::Update(CParticleSystem& system, const CParticleUpdateParameters<unsigned long, unsigned long>& params, bool& alive)
{
    float emitterTimelineSecsUnit = GetUnitFloat(EmitterTimelineSecs, 1.0f / 32767.0f);
    float emitterTimelineSecs = RoundToDecimals(emitterTimelineSecsUnit * 300.0f, 2);
    float emitterSizeUnit = GetUnitFloat(EmitterSize, 1.0f / 1023.0f);
    float emitterSize = RoundToDecimals(emitterSizeUnit * 10.0f, 2);
    float radialBiasUnit = GetUnitFloat(RadialBias, 1.0f / 1023.0f);
    float radialBias = RoundToDecimals(radialBiasUnit * 10.0f - 5.0f, 2);
    float emitterLifeSecsUnit = GetUnitFloat(EmitterLifeSecs, 1.0f / 32767.0f);
    float emitterLifeSecs = RoundToDecimals(emitterLifeSecsUnit * 300.0f, 2);
    float emitterStartTimeUnit = GetUnitFloat(EmitterStartTime, 1.0f / 32767.0f);
    float emitterStartTime = RoundToDecimals(emitterStartTimeUnit * 300.0f, 2);
    float particlesPerSecondUnit = GetUnitFloat(ParticlesPerSecond, 1.0f / 16383.0f);
    float particlesPerSecond = RoundToDecimals(particlesPerSecondUnit * 100.0f, 2);
    float minSpeedUnit = GetUnitFloat(MinSpeed, 1.0f / 1023.0f);
    float minSpeed = RoundToDecimals(minSpeedUnit * 10.0f, 2);
    float maxSpeedUnit = GetUnitFloat(MaxSpeed, 1.0f / 1023.0f);
    float maxSpeed = RoundToDecimals(maxSpeedUnit * 10.0f, 2);
    float customZUnit = GetUnitFloat(CustomDirectionZ, 1.0f / 255.0f);
    float customZ = RoundToDecimals(customZUnit * 2.0f - 1.0f, 2);
    float customYUnit = GetUnitFloat(CustomDirectionY, 1.0f / 255.0f);
    float customY = RoundToDecimals(customYUnit * 2.0f - 1.0f, 2);
    float customXUnit = GetUnitFloat(CustomDirectionX, 1.0f / 255.0f);
    float customX = RoundToDecimals(customXUnit * 2.0f - 1.0f, 2);
    float scalingZUnit = GetUnitFloat(NonUniformScalingZ, 1.0f / 2047.0f);
    float scalingZ = RoundToDecimals(scalingZUnit * 20.0f - 10.0f, 2);
    float scalingYUnit = GetUnitFloat(NonUniformScalingY, 1.0f / 2047.0f);
    float scalingY = RoundToDecimals(scalingYUnit * 20.0f - 10.0f, 2);
    float scalingXUnit = GetUnitFloat(NonUniformScalingX, 1.0f / 2047.0f);
    float scalingX = RoundToDecimals(scalingXUnit * 20.0f - 10.0f, 2);
    if (!StartedTimer) {
        LifeTimer = -GFFloatToLongNear(GetTickRate() * emitterStartTime);
        StartedTimer = 1;
    }
    if (LifeTimer < 0) {
        float oneOverTickRate = GetOneOverTickRate();
        if (!UseEmitterTimelineSecs || LifeTimer * oneOverTickRate + emitterStartTime < emitterTimelineSecs)
            ++LifeTimer;
        alive = true;
        return;
    }
    if (FinishedGenerating)
        return;
    alive = true;
    if (system.GetParentEmitter().IsParticleCreationDisabled())
        return;
    params.GetUpdateParamDesc(EmitterPosParamDesc, EmitterPosParam);
    if (LifeTimer == 0) {
        unsigned long* seed = &GetRandomSeed();
        long count = GFRandom(NoParticlesToStartRand * 2, seed) + NoParticlesToStart - NoParticlesToStartRand;
        for (long i = 0; i < count; ++i)
            GenerateParticle(system, params, 0.0f);
        if (particlesPerSecond < DELTA_NOTIONAL_ZERO) {
            FinishedGenerating = 1;
            return;
        }
    }
    float step = GetTickRate() / particlesPerSecond;
    while (NextGenerateTime < 1.0f) {
        GenerateParticle(system, params, NextGenerateTime);
        NextGenerateTime += step;
    }
    NextGenerateTime -= 1.0f;
    float oneOverTickRate = GetOneOverTickRate();
    if (!UseEmitterTimelineSecs || LifeTimer * oneOverTickRate + emitterStartTime < emitterTimelineSecs)
        ++LifeTimer;
    if (CalcIsFinishedGeneratingParticles())
        FinishedGenerating = 1;
}
}
