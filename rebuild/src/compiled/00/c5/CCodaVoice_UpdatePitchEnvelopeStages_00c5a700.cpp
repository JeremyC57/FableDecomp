// CSalSwBaseVoice::CalcMultiFuncEnvelope(const _CMULTIFUNCENVELOPE* env, bool recompute) -- advance the pitch envelope one block through its delay / attack / hold / decay / sustain / release stages (flag bits 0x7E20 of +0x28): octave ramps of the two pitch scales up to 2^depth, a hold, a decay to the sustain fraction and the release back to 1.0; reports whether a scale changed
// Leaf: ?CalcMultiFuncEnvelope@CSalSwBaseVoice@@AAE_NPBU_CMULTIFUNCENVELOPE@@_N@Z
// Name: GameCODA SDK 2.10 CODAApi.lib; engine/CSalSwBaseVoice.h declares the class.
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5A700, 715 bytes, thiscall `ret 8` (a compare-tree switch over 0, 0x20, 0x200, 0x400,
//   0x800, 0x1000).
// Identity (it was CCodaVoice::UpdatePitchEnvelopeStages): the pitch-envelope twin of the landed CCodaVoice::UpdateEnvelopeStages
//   0x00C59E20 (same null / recompute head, same stage-switch-and-write-back shape) over the pitch envelope +0x74..+0x84 the
//   landed voice model names; the landed CalcPitchDelta 0x00C59DE0 names this body's call sites as "the pitch-envelope update
//   of the software voice". Only caller: the software voice block update 0x00C5ACB0 (call at 0x00C5AE81). The descriptor is
//   the envelope description plus two octave depths (+0x18, +0x1C). The catalog's "CAudioSource_UpdateScaleTransform" is
//   propagated.
// Callees: CalcPitchDelta 0x00C59DE0, TimeToFrames 0x00C59B00 (landed, __cdecl), _CIpow 0x00BFEB40 (pow(2.0, x)).
// Shape: delay falls into attack and hold into decay once their counters run out; an expiring attack or decay sets
//   `recompute = true` and falls into the next case, which VC7.1 threads straight into that case's body (retail
//   `mov ebx,400h ; jmp`); the release stage ends in the done bit 0x4000.
extern "C" double __cdecl pow(double x, double y);
#pragma intrinsic(pow)
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include "engine/CSalSwBaseVoice.h"
#include "engine/CodaSourceTypes.h"

bool CSalSwBaseVoice::CalcMultiFuncEnvelope(const _CMULTIFUNCENVELOPE* env, bool recompute)
{
    bool changed = false;
    if (env == 0) {
        if (recompute) {
            m_fMultiEnvPitch = 1.0f;
            m_fMultiEnvCutoff = 1.0f;
            return true;
        }
    } else {
        unsigned long stage = m_ffStatus & 0x7e20;
        switch (stage) {
        case 0x20:                                      // release
            changed = true;
            if (m_nMultiEnvFrames-- > 0) {
                if (env->fPitchScale != 0.0f)
                    m_fMultiEnvPitch = m_fMultiEnvPitchDelta * m_fMultiEnvPitch;
                if (env->fFilterCutOff != 0.0f)
                    m_fMultiEnvCutoff = m_fMultiEnvCutoffDelta * m_fMultiEnvCutoff;
            } else {
                m_fMultiEnvPitch = 1.0f;
                m_fMultiEnvCutoff = 1.0f;
                stage = 0x4000;
            }
            break;
        case 0:                                         // delay
            if (m_nMultiEnvFrames-- > 0)
                break;
            m_fMultiEnvPitchDelta = CalcPitchDelta(0.0f, env->fPitchScale, env->fAttack);
            m_fMultiEnvCutoffDelta = CalcPitchDelta(0.0f, env->fFilterCutOff, env->fAttack);
            m_nMultiEnvFrames = TimeToFrames(env->fAttack);
            stage = 0x200;
        case 0x200:                                     // attack
            changed = true;
            if (m_nMultiEnvFrames-- > 0) {
                if (env->fPitchScale != 0.0f)
                    m_fMultiEnvPitch = m_fMultiEnvPitchDelta * m_fMultiEnvPitch;
                if (env->fFilterCutOff != 0.0f)
                    m_fMultiEnvCutoff = m_fMultiEnvCutoffDelta * m_fMultiEnvCutoff;
                break;
            }
            stage = 0x400;
            recompute = true;
        case 0x400:                                     // hold
            if (recompute) {
                m_fMultiEnvPitch = (float)pow(2.0, env->fPitchScale);
                m_fMultiEnvCutoff = (float)pow(2.0, env->fFilterCutOff);
                m_nMultiEnvFrames = TimeToFrames(env->fHold);
                changed = true;
            }
            if (m_nMultiEnvFrames-- > 0)
                break;
            m_fMultiEnvPitchDelta = CalcPitchDelta(env->fPitchScale, 0.0f, env->fDecay);
            m_fMultiEnvCutoffDelta = CalcPitchDelta(env->fFilterCutOff, 0.0f, env->fDecay);
            m_nMultiEnvFrames = TimeToFrames((1.0f - env->fSustain) * env->fDecay);
            stage = 0x800;
        case 0x800:                                     // decay
            changed = true;
            if (m_nMultiEnvFrames-- > 0) {
                if (env->fPitchScale != 0.0f)
                    m_fMultiEnvPitch = m_fMultiEnvPitchDelta * m_fMultiEnvPitch;
                if (env->fFilterCutOff != 0.0f)
                    m_fMultiEnvCutoff = m_fMultiEnvCutoffDelta * m_fMultiEnvCutoff;
                break;
            }
            stage = 0x1000;
            recompute = true;
        case 0x1000:                                    // sustain
            if (recompute) {
                m_fMultiEnvPitch = (float)pow(2.0, env->fPitchScale * env->fSustain);
                m_fMultiEnvCutoff = (float)pow(2.0, env->fFilterCutOff * env->fSustain);
                changed = true;
            }
            break;
        }
        m_ffStatus = (m_ffStatus & ~0x7e20) | stage;
    }
    return changed;
}
