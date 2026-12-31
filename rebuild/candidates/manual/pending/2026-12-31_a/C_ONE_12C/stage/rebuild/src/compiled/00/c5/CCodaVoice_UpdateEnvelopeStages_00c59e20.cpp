// CCodaVoice::UpdateEnvelopeStages(const SEnvelopeParams* env, bool recompute) -- advance the amplitude envelope one block through its delay / attack / hold / decay / sustain stages (flag bits 0x5E of +0x28): count the delay and hold down, ramp the level up linearly to 1.0 during the attack, decay it exponentially towards the sustain level, re-track the sustain level on request; reports whether the level changed
// Leaf: ?UpdateEnvelopeStages@CCodaVoice@@QAE_NPBUSEnvelopeParams@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C59E20, 405 bytes (the last 25 are the case-index tables: a dword table of six
//   targets at 0x00C59F8C and a byte table at 0x00C59FA4), thiscall, `ret 8`.
// Identity: the landed caller CSalSwBaseVoice::CalcLevelEnvelope 0x00C5A480 (its only caller, call 0x00C5A4ED) binds this address as
//   `?UpdateEnvelopeStages@CCodaVoice@@QAE_NPBUSEnvelopeParams@@_N@Z` for every stage but release (0x20) and done (0x40).
//   GameCODA (no PDB/RTTI): descriptive names, the voice model of the landed CCodaVoice rows.
// Callees: CalcLinearDelta 0x00C59D40, CalcExpDelta 0x00C59D80, TimeToFrames 0x00C59B00 (landed, __cdecl).
// Constants: 1.0f 0x0122DED8, 1/32768 0x0129EF88.
// Jump table (checked by hand against retail): stage & 0x5E indexes the byte table {0:0, 2:1, 4:2, 8:3, 0x10:4, others:5}
//   whose dword targets are 0x00C59E66 (delay), 0x00C59E92 (attack), 0x00C59EEA (hold), 0x00C59F10 (decay), 0x00C59F57
//   (sustain), 0x00C59F76 (no change); delay falls into attack and hold into decay once their counters run out.
#define FABLE_RETAIL_CSALBASEVOICE_CALCLINEARDELTA
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include "engine/CSalBaseVoice.h"
#include "engine/CodaSourceTypes.h"

struct SEnvelopeParams : _CLEVELENVELOPE {};             // the landed names of 0x00C59C20 0x00C59E20: the same record
class CCodaVoice : public CSalBaseVoice {
public:
    bool UpdateEnvelopeStages(const SEnvelopeParams* env, bool recompute);       // 0x00C59E20
};

bool CCodaVoice::UpdateEnvelopeStages(const SEnvelopeParams* env, bool recompute)
{
    bool changed = false;
    if (env == 0) {
        if (recompute) {
            m_fLevelEnvGain = 1.0f;
            return true;
        }
    } else {
        unsigned long stage = m_ffStatus & 0x5e;
        switch (stage) {
        case 0:                                         // delay
            if (m_nLevelEnvFrames-- > 0)
                break;
            m_fLevelEnvDelta = CalcLinearDelta(0.0f, 1.0f, env->fAttack);
            stage = 2;
        case 2:                                         // attack
            if (recompute)
                m_fLevelEnvDelta = CalcLinearDelta(0.0f, 1.0f, env->fAttack);
            m_fLevelEnvGain = m_fLevelEnvDelta + m_fLevelEnvGain;
            if (m_fLevelEnvGain >= 1.0f) {
                m_fLevelEnvGain = 1.0f;
                m_nLevelEnvFrames = TimeToFrames(env->fHold);
                stage = 4;
            }
            changed = true;
            break;
        case 4:                                         // hold
            if (m_nLevelEnvFrames-- > 0)
                break;
            m_fLevelEnvDelta = CalcExpDelta(1.0f, env->fDecay);
            stage = 8;
        case 8:                                         // decay
            if (recompute)
                m_fLevelEnvDelta = CalcExpDelta(1.0f, env->fDecay);
            if (env->fSustain + 3.0517578125e-05f > m_fLevelEnvGain) {
                m_fLevelEnvGain = env->fSustain;
                stage = 0x10;
            } else
                m_fLevelEnvGain = m_fLevelEnvDelta * m_fLevelEnvGain;
            changed = true;
            break;
        case 0x10:                                      // sustain
            if (recompute && m_fLevelEnvGain != env->fSustain) {
                m_fLevelEnvGain = env->fSustain;
                changed = true;
            }
            break;
        }
        m_ffStatus = (m_ffStatus & ~0x5e) | stage;
    }
    return changed;
}
