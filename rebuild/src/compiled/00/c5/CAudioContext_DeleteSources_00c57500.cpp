// CSalOpenAL::DeleteSources(unsigned int count, unsigned int* sources) -- alDeleteSources: delete source names: resolve and cache the OpenAL entry point on first use (through alGetProcAddress when the platform runs on the router, else GetProcAddress on the OpenAL module), then forward the two arguments
// Leaf: ?DeleteSources@CSalOpenAL@@QAEXIPAI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57500, 65 bytes, thiscall, ret 8. No retail call site and no absolute reference (raw scan):
//   this is the out-of-line copy of an SDK header inline that the callers expand.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?DeleteSources@CSalOpenAL@@QAEXIPAI@Z (an SDK header inline emitted there as a
//   COMDAT): the same instruction sequence as retail over the row length (65 bytes both, 23 / 23 instructions, 0 structural
//   differences, 1 layout-only difference: m_bRouter +0x100 v +0x104). The SDK members GenBuffers / DeleteBuffers / GenSources are the same shape; what tells this row from them is the string it pushes, "alDeleteSources" 0x012B8E48, and the slot it caches into, +0x48.
//   No PDB set names it. Was the stand-in ?DeleteSources@CAudioContext@@QAEXJPBK@Z on a row-local platform model (NFB31 run src3).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (was the stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here) and
//   kernel32 GetProcAddress (IAT 0x0143FE44), both through the header's private inline GetALProcAddress.
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS of NFB31 run src3 declares the member and names the entry-point
//   slot), reached through engine/CSalOpenALVoice.h (RN-NFB30-1: a direct include of engine/CSalOpenAL.h cannot be graded through a
//   header overlay).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS
#include "engine/CSalOpenALVoice.h"

void CSalOpenAL::DeleteSources(unsigned int count, unsigned int* sources)
{
    if (!m_pDeleteSources)
        m_pDeleteSources = (void (__cdecl*)(unsigned int, unsigned int*))GetALProcAddress("alDeleteSources");
    m_pDeleteSources(count, sources);
}
