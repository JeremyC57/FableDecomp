// CSalSwFilter::ProcessLP(short* psData, unsigned int nSamples) -- low-pass a block of 16-bit samples in place: while the current parameters differ from the new ones the first samples run through ProcessLPFade until the fade reaches the frame step (then the new parameters are committed); the rest use the current f / Q
// Grade: RELOCATION_MATCH -- retail_asm through the shared helper libpk/FtoL.h (2026-11-05 asm migration, docs/pipeline/ASM_RULES.md); no inline asm in this row
// Leaf: ?ProcessLP@CSalSwFilter@@QAEXPAFI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6BAE0, 235 bytes (+ int3 padding), `ret 8`.
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib / CODAApiDbg.lib SalSwFilter.obj); one source (no Ego_r / FableWin / Ego_d entry),
//   so rebuild/oracles/descriptive_names.tsv carries it (basis: GameCODA SDK symbol). Supersedes the descriptive CStateVariableFilter::Filter.
// Callers: CSalSwBaseVoice::StereoFilter 0x00C5B003, CSalSwBaseVoice::Update 0x00C5BACD / 0x00C5BAE7. Callee: ProcessLPFade 0x00C6B8C0
//   (SDK release ProcessLP: REL32 at +0x43 = retail call 0x00C6BB22). Global: g_SalCaps.SWMixer.nFrameStepSamples (0x0139C9F0).
// Retail-asm: 0x00C6BB87 `fsub [0.5f] ; fstp [esp+14h] ; fld [esp+14h] ; fistp dword [esp+10h] ; test ; jge ; inc` -- libpk's inline-assembly truncation helper. VC7.1 C++ `(long)x` calls __ftol2 and /QIfist (RTM 3077 and QFE 4035, with /Op, /Og or /G5-/G7) emits `fistp qword` into an 8-byte slot, /arch:SSE2 a cvttss2si: no C/C++ form gives the bare dword fistp, so it is the original's inline asm.
// Helper (2026-11-05 asm migration): the bare `fld` / `fistp dword` block is libpk's FtoL in the shared libpk/FtoL.h (byte-matching
//   path + FABLE_PORTABLE twin); the row has no asm of its own. C++/intrinsic attempts: asm/w3 ATTEMPTS.tsv family FISTP.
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
void CSalSwFilter::ProcessLP(short* samples, unsigned int count)
{
    unsigned int i = 0;
    if (m_Params.fF != m_NewParams.fF || m_Params.fQ != m_NewParams.fQ) {
        unsigned int ramp = g_SalCaps.SWMixer.nFrameStepSamples - m_nFadeSamples;
        if (ramp > count)
            ramp = count;
        ProcessLPFade(samples, ramp);
        m_nFadeSamples += ramp;
        i = ramp;
        if (m_nFadeSamples == g_SalCaps.SWMixer.nFrameStepSamples) {
            m_Params = m_NewParams;
            m_nFadeSamples = 0;
        }
    }
    for (; i < count; ++i) {
        long in = samples[i];
        m_fZ0 = m_Params.fF * (((float)in - m_fZ1) - m_Params.fQ * m_fZ0) + m_fZ0;
        m_fZ1 = m_Params.fF * m_fZ0 + m_fZ1;
        long out = FloatToLongTruncate(m_fZ1);
        if (out > 0x7fff)
            out = 0x7fff;
        else if (out < -0x8000)
            out = -0x8000;
        samples[i] = (short)out;
    }
}
