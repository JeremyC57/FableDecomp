// CSalOpenAL::BufferData(unsigned int buffer, int format, void* data, unsigned int size, unsigned int frequency) -- alBufferData: resolve the entry point on first use (through alGetProcAddress when the platform routes through it, else from the OpenAL module export table), then forward the arguments
// Leaf: ?BufferData@CSalOpenAL@@QAEXIHPAXII@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D910, 80 bytes, thiscall, ret 14h. Two retail call sites: 0x00C4DC40, 0x00C4E1B0.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALBuffer.obj ?BufferData@CSalOpenAL@@QAEXIHPAXII@Z (an SDK header inline emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (80 bytes both, 29 / 29 instructions, 0 structural differences,
//   1 layout-only difference). Told apart from its same-shape siblings by the string it pushes, "alBufferData" 0x012B87D8, and the slot it caches into, +0x38. No PDB set names it. Was the stand-in ?BufferData@CAudioContext@@QAEXKJPBXJJ@Z on a row-local platform
//   model (NFB33 run buf).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 when m_bRouter (+0x104) is set, else kernel32 GetProcAddress
//   (IAT 0x0143FE44) on the module handle +4; then the resolved entry point (cdecl).
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_BUFFERDATA_OUTOFLINE of NFB33 run buf turns B's inline BufferData into a declaration for this row), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_BUFFERDATA_OUTOFLINE
#include "engine/CSalOpenALVoice.h"

void CSalOpenAL::BufferData(unsigned int buffer, int format, void* data, unsigned int size, unsigned int frequency)
{
    if (!m_pBufferData)
        m_pBufferData = (void (__cdecl*)(unsigned int, int, void*, unsigned int, unsigned int))GetALProcAddress("alBufferData");
    m_pBufferData(buffer, format, data, size, frequency);
}
