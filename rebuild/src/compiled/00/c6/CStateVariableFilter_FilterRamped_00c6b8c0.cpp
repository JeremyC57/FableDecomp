// CSalSwFilter::ProcessLPFade(short* psData, unsigned int nSamples) -- low-pass nSamples 16-bit samples in place while the parameters fade: per sample t = (m_nFadeSamples + i) / frame step interpolates F and Q between m_Params and m_NewParams, then Z0 += F * (in - Z1 - Q * Z0), Z1 += F * Z0, output trunc(Z1) clamped to 16 bits
// Grade: RELOCATION_MATCH -- retail_asm through the shared helper libpk/FtoL.h (2026-11-05 asm migration, docs/pipeline/ASM_RULES.md); no inline asm in this row
// Leaf: ?ProcessLPFade@CSalSwFilter@@AAEXPAFI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6B8C0, 219 bytes (+ int3 padding), `ret 8`.
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib / CODAApiDbg.lib SalSwFilter.obj); one source (no Ego_r / FableWin / Ego_d entry),
//   so rebuild/oracles/descriptive_names.tsv carries it (basis: GameCODA SDK symbol). Supersedes the descriptive CStateVariableFilter::FilterRamped.
// Caller: ProcessLP 0x00C6BB22 (SDK release ProcessLP REL32 +0x43 -> ?ProcessLPFade@CSalSwFilter@@AAEXPAFI@Z). Private in the SDK header.
//   Global: g_SalCaps.SWMixer.nFrameStepSamples (0x0139C9F0).
// Retail-asm: 0x00C6B951 `fsub [0.5f] ; fstp [esp+14h] ; fld [esp+14h] ; fistp dword [esp+8] ; test edx,edx ; jge ; inc edx` -- libpk's inline-assembly truncation helper (the per-sample f local's slot is reused for the homed value). VC7.1 C++ `(long)x` calls __ftol2 and /QIfist (RTM 3077 and QFE 4035, with /Op, /Og or /G5-/G7) emits `fistp qword` into an 8-byte slot, /arch:SSE2 a cvttss2si: no C/C++ form gives the bare dword fistp, so it is the original's inline asm.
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
void CSalSwFilter::ProcessLPFade(short* samples, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i) {
        float t = (float)(m_nFadeSamples + i) / (float)g_SalCaps.SWMixer.nFrameStepSamples;
        long in = samples[i];
        float f = (1.0f - t) * m_Params.fF + t * m_NewParams.fF;
        float damping = (1.0f - t) * m_Params.fQ + t * m_NewParams.fQ;
        m_fZ0 = f * (((float)in - m_fZ1) - damping * m_fZ0) + m_fZ0;
        m_fZ1 = f * m_fZ0 + m_fZ1;
        long out = FloatToLongTruncate(m_fZ1);
        if (out > 0x7fff)
            out = 0x7fff;
        else if (out < -0x8000)
            out = -0x8000;
        samples[i] = (short)out;
    }
}
