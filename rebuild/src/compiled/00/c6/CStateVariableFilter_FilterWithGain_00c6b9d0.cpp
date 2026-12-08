// CSalSwFilter::ProcessEQ(short* psData, unsigned int nSamples) -- the EQ (peaking) form over a block of 16-bit samples in place: while the current parameters differ from the new ones the first samples run through ProcessEQFade until the fade reaches the frame step (then the new parameters are committed); the rest output in + G * Q * high, clamped to 16 bits
// Grade: RELOCATION_MATCH -- retail_asm through the shared helper libpk/FtoL.h (2026-11-05 asm migration, docs/pipeline/ASM_RULES.md); no inline asm in this row
// Leaf: ?ProcessEQ@CSalSwFilter@@QAEXPAFI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6B9D0, 269 bytes, `ret 8` (thiscall).
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib / CODAApiDbg.lib SalSwFilter.obj); one source (no Ego_r / FableWin / Ego_d entry),
//   so rebuild/oracles/descriptive_names.tsv carries it (basis: GameCODA SDK symbol). Supersedes the descriptive CStateVariableFilter::FilterWithGain.
// Callers: CSalSwBaseVoice::StereoFilter 0x00C5B020, CSalSwBaseVoice::Update 0x00C5BB01. Callee: ProcessEQFade 0x00C6B7C0
//   (SDK release ProcessEQ: REL32 at +0x52 = retail call 0x00C6BA21). Global: g_SalCaps.SWMixer.nFrameStepSamples (0x0139C9F0).
// Retail-asm: 0x00C6BAA7 `fistp dword ptr [esp+10h]` (after `fsub [0.5f] ; fstp [esp+14h] ; fld [esp+14h]`, then `test ; jge ; inc`) -- libpk's inline-assembly truncation helper FtoL (shared libpk/FtoL.h), as in the landed Filter 0x00C6BAE0. VC7.1 C++ `(long)x` calls __ftol2 and /QIfist emits `fistp qword` into an 8-byte slot, /arch:SSE2 a cvttss2si: no C/C++ form gives the bare dword fistp, so it is the original's inline assembly.
// Source: park50 research/00c5b7c0/filters (B's shared-header reconstruction), regraded by NFB1 2026-12-08.
#define FABLE_RETAIL_CSALSWFILTER_VOICE_PORT30
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwFilter.h"
#include "engine/CodaCaps.h"
#include "fable_compiler.h"
#include "libpk/FtoL.h"
// truncation toward zero on top of the rounding helper: round(x - 0.5) is floor(x), negatives step back up by one
// (retail: `fsub [0.5f] ; fstp [slot] ; fld [slot] ; fistp dword [tmp] ; test ; jge ; inc`)
FABLE_FORCEINLINE long FloatToLongTruncate(float value)
{
    long result = FtoL(value - 0.5f);
    if (result < 0)
        ++result;
    return result;
}
void CSalSwFilter::ProcessEQ(short* samples, unsigned int count)
{
    unsigned int i = 0;
    if (m_Params.fF != m_NewParams.fF || m_Params.fG != m_NewParams.fG || m_Params.fQ != m_NewParams.fQ) {
        unsigned int ramp = g_SalCaps.SWMixer.nFrameStepSamples - m_nFadeSamples;
        if (ramp > count)
            ramp = count;
        ProcessEQFade(samples, ramp);
        m_nFadeSamples += ramp;
        i = ramp;
        if (m_nFadeSamples == g_SalCaps.SWMixer.nFrameStepSamples) {
            m_Params = m_NewParams;
            m_nFadeSamples = 0;
        }
    }
    for (; i < count; ++i) {
        float in = (float)samples[i];
        float high = in - m_fZ1 - m_Params.fQ * m_fZ0;
        m_fZ0 += high * m_Params.fF;
        m_fZ1 += m_fZ0 * m_Params.fF;
        long out = FloatToLongTruncate(in + m_Params.fG * m_Params.fQ * high);
        if (out > 0x7fff)
            out = 0x7fff;
        else if (out < -0x8000)
            out = -0x8000;
        samples[i] = (short)out;
    }
}
