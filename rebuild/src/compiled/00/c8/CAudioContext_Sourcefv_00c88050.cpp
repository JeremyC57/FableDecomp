// CSalOpenAL::SourceFv(unsigned int source, int param, float* values) -- alSourcefv: set a float-vector property of a source: resolve and cache the OpenAL entry point on first use (through alGetProcAddress when the platform runs on the router, else GetProcAddress on the OpenAL module), then forward the three arguments
// Leaf: ?SourceFv@CSalOpenAL@@QAEXIHPAM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C88050, 70 bytes, thiscall, ret 0Ch. No retail call site and no absolute reference (raw scan):
//   this is the out-of-line copy of an SDK header inline that the callers expand.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL3DVoice.obj ?SourceFv@CSalOpenAL@@QAEXIHPAM@Z (an SDK header inline emitted there as a
//   COMDAT): the same instruction sequence as retail over the row length (70 bytes both, 25 / 25 instructions, 0 structural
//   differences, 1 layout-only difference: m_bRouter +0x100 v +0x104). The SDK members SourceI / GetSourceI / SourceF are the same shape; what tells this row from them is the string it pushes, "alSourcefv" 0x012BF1B8, and the slot it caches into, +0x54.
//   No PDB set names it. Was the stand-in ?Sourcefv@CAudioContext@@QAEXKJPBM@Z on a row-local platform model (NFB31 run src3).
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

void CSalOpenAL::SourceFv(unsigned int source, int param, float* values)
{
    if (!m_pSourceFv)
        m_pSourceFv = (void (__cdecl*)(unsigned int, int, float*))GetALProcAddress("alSourcefv");
    m_pSourceFv(source, param, values);
}
