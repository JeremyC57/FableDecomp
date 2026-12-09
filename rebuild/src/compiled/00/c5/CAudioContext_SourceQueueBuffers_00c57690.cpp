// CSalOpenAL::SourceQueueBuffers(unsigned int source, unsigned int count, unsigned int* buffers) -- alSourceQueueBuffers: resolve the entry point on first use (through alGetProcAddress when the platform routes through it, else from the OpenAL module export table), then forward the arguments
// Leaf: ?SourceQueueBuffers@CSalOpenAL@@QAEXIIPAI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57690, 79 bytes, thiscall, ret 0Ch. One retail call site: 0x00C72C40.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?SourceQueueBuffers@CSalOpenAL@@QAEXIIPAI@Z (an SDK header inline emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (79 bytes both, 25 / 25 instructions, 0 structural differences,
//   1 layout-only difference). Told apart from its same-shape siblings by the string it pushes, "alSourceQueueBuffers" 0x012B8E94, and the slot it caches into, +0x8C. No PDB set names it. Was the stand-in ?SourceQueueBuffers@CAudioContext@@QAEXKJPBK@Z on a row-local platform
//   model (NFB33 run buf).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 when m_bRouter (+0x104) is set, else kernel32 GetProcAddress
//   (IAT 0x0143FE44) on the module handle +4; then the resolved entry point (cdecl).
// Model: engine/CSalOpenAL.h (B's header; B's FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31 declares the member; opt-in FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API of NFB33 run buf names the slot in the FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES layout branch), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#define FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
#include "engine/CSalOpenALVoice.h"

void CSalOpenAL::SourceQueueBuffers(unsigned int source, unsigned int count, unsigned int* buffers)
{
    if (!m_pSourceQueueBuffers)
        m_pSourceQueueBuffers = (void (__cdecl*)(unsigned int, unsigned int, unsigned int*))GetALProcAddress("alSourceQueueBuffers");
    m_pSourceQueueBuffers(source, count, buffers);
}
