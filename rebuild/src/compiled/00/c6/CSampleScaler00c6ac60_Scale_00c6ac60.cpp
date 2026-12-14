// CSalBaseReverb::Scale(void* dest, unsigned short volume) -- for a non-zero packed volume, marks the block as scaled and runs the MMX scaler over 16 samples of the source buffer into dest
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C6AC60, length 39 bytes.
// Callees: the MMX sample scaler @ 0x00C6AA10 (`__cdecl` (dest, count, source, packed 16-bit volume); manifest
// "Math_ScaleVectorByPackedValue"). Callers 0x00C54F18 / 0x00C5C875 pass the volume zero-extended from a word.
// Label: the manifest's "CTCCarryable::OnKill" is propagated and rejected; the class is named by address.
// Shape: `test ax,ax` on the 16-bit argument, the whole dword pushed; the flag store at +8 is scheduled
// between the argument pushes; `__cdecl` cleanup `add esp,10h`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c6ac60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?MixSourceMono@CSalBaseReverb@@QAEXPBFG@Z
// Descriptive: GameCODA 2.10 SalSwReverb.obj names the operation. The retail +17C platform receiver is CSalBaseReverb per GetReverb and the direct voice calls. (basis one-source:GameCODA; Codex pass 33 DESCRIPTIVE.tsv)
// Flags: /O2 /Oy /W3 /GS
#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
// Retail-asm: 0x00C6AA53 pmulhw in the constant-gain kernel.
// SalSwReverb.obj identifies the file-static kernel. Retail uses a /GS stack cookie.
#define FABLE_RETAIL_CODA_HOST_ALLOCATION_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOpenALReverb.h"
#include "libpk/MixKernelsSIMD.h"

#ifdef _MSC_VER
#define SAL_MIX_ALIGN16 __declspec(align(16))
#else
#define SAL_MIX_ALIGN16
#endif

static void FABLE_CDECL mmxMixUnaligned(const short* src, unsigned int count,
                                                        int* dst, unsigned short volume)
{
    SAL_MIX_ALIGN16 unsigned short gains[4];
    gains[0] = volume;
    gains[1] = volume;
    gains[2] = volume;
    gains[3] = volume;
    LIBPK_MMX_SCALE_ACCUMULATE16(count, src, dst, gains);
}

void CSalBaseReverb::MixSourceMono(const short* samples, unsigned short volume)
{
    if (volume) {
        m_bInputValid = true;
        mmxMixUnaligned(samples, 16, m_pMixBuffer, volume);
    }
}
