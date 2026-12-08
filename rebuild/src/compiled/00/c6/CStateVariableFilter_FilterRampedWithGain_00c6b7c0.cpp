// CSalSwFilter::ProcessEQFade(short* psData, unsigned int nSamples) -- the EQ form of the parameter fade: per sample t interpolates F, Q and G between m_Params and m_NewParams, runs the state-variable update and outputs trunc(in + G * high * Q) clamped to 16 bits
// Grade: RELOCATION_MATCH -- retail_asm through the shared helper libpk/FtoL.h (2026-11-05 asm migration, docs/pipeline/ASM_RULES.md); no inline asm in this row
// Leaf: ?ProcessEQFade@CSalSwFilter@@AAEXPAFI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6B7C0, 249 bytes, thiscall `ret 8`.
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib / CODAApiDbg.lib SalSwFilter.obj); one source (no Ego_r / FableWin / Ego_d entry),
//   so rebuild/oracles/descriptive_names.tsv carries it (basis: GameCODA SDK symbol). Supersedes the descriptive CStateVariableFilter::FilterRampedWithGain.
// Caller: ProcessEQ 0x00C6BA21 (SDK release ProcessEQ REL32 +0x52 -> ?ProcessEQFade@CSalSwFilter@@AAEXPAFI@Z). Private in the SDK header.
//   Global: g_SalCaps.SWMixer.nFrameStepSamples (0x0139C9F0).
// Retail-asm: 0x00C6B86D `fsub [0.5f] ; fstp [esp+14h] ; fstp st(0) ; fld [esp+14h] ; fistp dword [esp+8] ; test edx,edx ; jge ; inc edx` -- libpk's inline-assembly truncation helper (the high-pass local's slot is reused for the homed value), the helper of the landed retail_asm FilterRamped 0x00C6B8C0. VC7.1 C++ `(long)x` calls __ftol2 and /QIfist emits `fistp qword` into an 8-byte slot, /arch:SSE2 a cvttss2si: no C/C++ form gives the bare dword fistp, so it is the original's inline asm.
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
void CSalSwFilter::ProcessEQFade(short* samples, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i) {
        float t = (float)(m_nFadeSamples + i) / (float)g_SalCaps.SWMixer.nFrameStepSamples;
        float in = (float)samples[i];
        float s = 1.0f - t;
        float f = t * m_NewParams.fF + s * m_Params.fF;
        float damping = s * m_Params.fQ + t * m_NewParams.fQ;
        float high = (in - m_fZ1) - damping * m_fZ0;
        m_fZ0 = high * f + m_fZ0;
        m_fZ1 = m_fZ0 * f + m_fZ1;
        float gain = s * m_Params.fG + t * m_NewParams.fG;
        long out = FloatToLongTruncate(gain * high * damping + in);
        if (out > 0x7fff)
            out = 0x7fff;
        else if (out < -0x8000)
            out = -0x8000;
        samples[i] = (short)out;
    }
}
