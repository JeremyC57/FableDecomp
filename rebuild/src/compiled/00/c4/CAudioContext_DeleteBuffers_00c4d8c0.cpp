// CSalOpenAL::DeleteBuffers(unsigned int count, unsigned int* buffers) -- alDeleteBuffers: resolve the entry point on first use (through alGetProcAddress when the platform routes through it, else from the OpenAL module export table), then forward the arguments
// Leaf: ?DeleteBuffers@CSalOpenAL@@QAEXIPAI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D8C0, 65 bytes, thiscall, ret 8. One retail call site: 0x00C4DC40.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALBuffer.obj ?DeleteBuffers@CSalOpenAL@@QAEXIPAI@Z (an SDK header inline emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (65 bytes both, 23 / 23 instructions, 0 structural differences,
//   1 layout-only difference). Told apart from its same-shape siblings by the string it pushes, "alDeleteBuffers" 0x012B87C8, and the slot it caches into, +0x30. No PDB set names it. Was the stand-in ?DeleteBuffers@CAudioContext@@QAEXJPBK@Z on a row-local platform
//   model (NFB33 run buf).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 when m_bRouter (+0x104) is set, else kernel32 GetProcAddress
//   (IAT 0x0143FE44) on the module handle +4; then the resolved entry point (cdecl).
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_DELETEBUFFERS_OUTOFLINE of NFB33 run buf turns B's inline DeleteBuffers into a declaration for this row), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_DELETEBUFFERS_OUTOFLINE
#include "engine/CSalOpenALVoice.h"

void CSalOpenAL::DeleteBuffers(unsigned int count, unsigned int* buffers)
{
    if (!m_pDeleteBuffers)
        m_pDeleteBuffers = (void (__cdecl*)(unsigned int, unsigned int*))GetALProcAddress("alDeleteBuffers");
    m_pDeleteBuffers(count, buffers);
}
