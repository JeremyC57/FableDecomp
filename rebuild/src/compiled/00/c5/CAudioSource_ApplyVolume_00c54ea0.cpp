// CSalSw3DVoice::ProcessReverbMix(const short* psSamples) -- mixes the samples into the reverb input through the platform mixer with the
//   environment gain; a pending gain update (m_bUpdateEnvironmentGain) is applied as a 128-step ramp from m_gainEnvironment to
//   m_gainEnvironmentNew
// Leaf: ?ProcessReverbMix@CSalSw3DVoice@@AAEXPBF@Z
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
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALSW3D_REVERBMIX
#include "engine/CSalSw3DVoice.h"
struct CVolumeScaler {                             // the master object's +0x17c member
    void Ramp(void* dest, unsigned short volume, long step);   // 0x00C6AC90
    void Scale(void* dest, unsigned short volume);             // 0x00C6AC60 (landed CSampleScaler_00c6ac60::Scale)
};

struct CAudioMaster {                              // the global master object 0x0143BC2C (0x1d8 bytes)
    unsigned char  _pad[0x17c];
    CVolumeScaler* m_pScaler;                      // +0x17c
};
extern CAudioMaster* g_pAudioMaster;               // 0x0143BC2C

void CSalSw3DVoice::ProcessReverbMix(const short* psSamples)
{
    if (!g_pAudioMaster->m_pScaler)
        return;
    if (m_bUpdateEnvironmentGain) {
        m_bUpdateEnvironmentGain = false;
        g_pAudioMaster->m_pScaler->Ramp((void*)psSamples, m_gainEnvironment, (m_gainEnvironmentNew - m_gainEnvironment) / 128);
        m_gainEnvironment = m_gainEnvironmentNew;
    } else {
        g_pAudioMaster->m_pScaler->Scale((void*)psSamples, m_gainEnvironment);
    }
}
