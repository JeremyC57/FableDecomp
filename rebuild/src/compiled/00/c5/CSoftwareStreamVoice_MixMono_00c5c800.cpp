// CSalSw2DVoice::ProcessReverbMixMono(const short*) -- mixes the samples into the reverb input through the platform mixer with the environment gain; a pending
//   gain update (m_bUpdateEnvironmentGain) is applied as a 128-step ramp from m_gainEnvironment to m_gainEnvironmentNew
// Leaf: ?ProcessReverbMixMono@CSalSw2DVoice@@AAEXPBF@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0xC5C800, 126 bytes. Only caller: ?MixReverbInput@CSalSw2DVoice 0x00C5CDC0.
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The first of the two calls in MixReverbInput 0x00C5CDC0, whose SDK
//   2.10 COMDAT (same instructions as retail) has the relocation ?ProcessReverbMixMono@CSalSw2DVoice@@AAEXPBF@Z at that call. The SDK body of the callee differs
//   structurally from retail's (the native fork mixes through its own mixer), so the name rests on the call position. No PDB set names
//   it. NFB27 run u2b: the self class is engine/CSalSw2DVoice.h (was the row-local CSoftwareStreamVoice); the callee spellings (the
//   stand-in CSoftwareMixer / CCodaSystem models) are unchanged.
// Earlier notes:
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5C800, length 124 bytes (+ int3 padding); `ret 4`.
// Callees: CSoftwareMixer::MixMonoRamped 0x00C6AC90 / MixMono 0x00C6AC60 on g_pCodaSystem->m_pMixer.
// Caller: the voice's slot-25 mix entry 0x00C5CDC0 (channels == 1, the block at the ring's read cursor).
// Label: the manifest's "CTCCarryable_OnCarryableKill" is propagated; GameCODA has no PDB/RTTI, names are
// descriptive (from the mixer kernels and the 0x80-sample block).
// Shape: the signed `/ 128` of the zero-extended words is `cdq ; and edx,7Fh ; add ; sar 7`; the 16-bit gain is
// pushed straight from `cx` (an `unsigned short` parameter) and the pending flag cleared between the pushes.
// The GameCODA software mixer (held at +0x17C of the CODA system object g_pCodaSystem, 0x0143BC2C): 16-bit block
// kernels with a Q15 gain, optionally ramped by `step` per sample (bodies 0x00C6AC60..0x00C6AD10).
// The software voice with its own second ring at +0x1F0 (vtable 0x012B5D70, 0x250 bytes; ctor 0x00C3F760 over the
// CSoftwareVoice constructor 0x00C5B1A0): only the gain fields these rows touch are modelled.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALSWBUFFER_INLINE_DTOR
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW2D_INITPLAY
#define FABLE_RETAIL_CSALSW2D_CREATE
#define FABLE_RETAIL_CSALSW2D_INITPARAMS
#define FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALSW2D_REVERBMIX
#include "engine/CSalSw2DVoice.h"
class CSoftwareMixer {
public:
    void MixMono(const short* src, unsigned short gain);                                        // 0x00C6AC60
    void MixMonoRamped(const short* src, unsigned short gain, short step);                      // 0x00C6AC90
    void Mix(const short* src, unsigned long channels, unsigned short gain);                    // 0x00C6ACC0
    void MixRamped(const short* src, unsigned long channels, unsigned short gain, short step);  // 0x00C6AD10
};
struct CCodaSystem {
    unsigned char   _pad[0x17c];
    CSoftwareMixer* m_pMixer;           // +0x17c
};
extern CCodaSystem* g_pCodaSystem;      // 0x0143BC2C

void CSalSw2DVoice::ProcessReverbMixMono(const short* src)
{
    if (m_bUpdateEnvironmentGain) {
        m_bUpdateEnvironmentGain = false;
        g_pCodaSystem->m_pMixer->MixMonoRamped(src, m_gainEnvironment, (m_gainEnvironmentNew - m_gainEnvironment) / 128);
        m_gainEnvironment = m_gainEnvironmentNew;
    } else
        g_pCodaSystem->m_pMixer->MixMono(src, m_gainEnvironment);
}
