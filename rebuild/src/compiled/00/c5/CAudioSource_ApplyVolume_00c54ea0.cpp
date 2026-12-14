// CSalSw3DVoice::ProcessReverbMix(const short* psSamples) -- mixes the samples into the reverb input through the platform mixer with the
//   environment gain; a pending gain update (m_bUpdateEnvironmentGain) is applied as a 128-step ramp from m_gainEnvironment to
//   m_gainEnvironmentNew
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C54EA0, length 129 bytes (+ int3 padding); `ret 4`. Only caller: ?Mix@CSalSw3DVoice
//   0x00C54F30 (0x00C54FD2).
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The one call of ?Mix@CSalSw3DVoice between its two
//   CSalIIRFilter::Process calls: the SDK 2.10 SalSw3DVoice.obj Mix COMDAT has the relocation ?ProcessReverbMix@CSalSw3DVoice@@AAEXPBF@Z at
//   that call (after ?Process@CSalIIRFilter@@QAEXPAFPBF@Z, before ?Process@CSalIIRFilter@@QAEXPAF@Z), with the processed frame as its one
//   argument, as retail 0x00C54FC8..0x00C54FD2. The SDK body of the callee has the same length (129 bytes) but differs structurally (the
//   native fork mixes through its own mixer kernels), so the name rests on the call position; the 2D twin 0x00C5C800 is landed the same
//   way (?ProcessReverbMixMono@CSalSw2DVoice). No PDB set names it. Was the libpk-style stand-in ?ApplyVolume@CAudioSource@@QAEXPAX@Z
//   (NFB28 run mix3d).
// Members (engine/CSalSw3DVoice.h): m_gainEnvironment +0x23C, m_gainEnvironmentNew +0x23E, m_bUpdateEnvironmentGain +0x240.
// Callees (stand-in spellings unchanged, as the landed rows spell them): the master scaler's Ramp 0x00C6AC90 / Scale 0x00C6AC60 (thiscall
//   on g_pAudioMaster->m_pScaler, 0x0143BC2C +0x17C; the 2D twin spells them CSoftwareMixer::MixMonoRamped / MixMono: flag F-NFB28-3).
// Shape: the scaler is re-read for the ramp call after the flag store (the byte store may alias the global chain); the
// signed `/ 128` is `cdq ; and edx,7Fh ; add ; sar 7`; the 16-bit volume is loaded once into cx for both the difference
// and the push.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c54ea0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ProcessReverbMix@CSalSw3DVoice@@AAEXPBF@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALSW3D_REVERBMIX
#include "engine/CSalSw3DVoice.h"
#include "engine/CSalOpenALReverb.h"
#include "engine/CSalPlatform.h"

void CSalSw3DVoice::ProcessReverbMix(const short* psSamples)
{
    if (!g_pSal->GetReverb())
        return;
    if (m_bUpdateEnvironmentGain) {
        m_bUpdateEnvironmentGain = false;
        g_pSal->GetReverb()->MixSourceMonoFade(psSamples, m_gainEnvironment, (m_gainEnvironmentNew - m_gainEnvironment) / 128);
        m_gainEnvironment = m_gainEnvironmentNew;
    } else {
        g_pSal->GetReverb()->MixSourceMono(psSamples, m_gainEnvironment);
    }
}
