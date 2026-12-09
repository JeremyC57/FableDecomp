// CSalOpenAL::SourceUnqueueBuffers(unsigned int source, unsigned int count, unsigned int* buffers) -- alSourceUnqueueBuffers on a source: resolve and cache the OpenAL entry point on first use (through alGetProcAddress when the platform runs on the router, else GetProcAddress on the OpenAL module), then forward the three arguments
// Leaf: ?SourceUnqueueBuffers@CSalOpenAL@@QAEXIIPAI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C576E0, 79 bytes, thiscall, ret 0Ch. No retail call site (raw E8 / E9 scan): the caller
//   0x00C73050 (?Update@CSalOpenALVoice) expands the SDK header inline; this is the out-of-line copy the compiler also emitted.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?SourceUnqueueBuffers@CSalOpenAL@@QAEXIIPAI@Z (an SDK
//   header inline emitted there as a COMDAT): the same instruction sequence as retail over the row length (79 bytes both, 25 / 25
//   instructions, 0 structural differences, 1 layout-only difference: m_bRouter +0x100 v +0x104). The SDK member SourceQueueBuffers is
//   the same shape; what tells this row from it is the string it pushes, "alSourceUnqueueBuffers" 0x012B8EAC, and the slot it caches
//   into, +0x90. No PDB set names it. Was the stand-in ?SourceUnqueueBuffers@CAudioContext@@QAEXKJPAK@Z on a row-local platform model
//   (NFB31 run ool3); the NF217 / NF218 shape notes of that row (named `void* proc`, pick-any emission through an address helper) are
//   void: the header spelling is the one the caller 0x00C73050 expands since NFB30 run play.
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (was the stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here) and
//   kernel32 GetProcAddress (IAT 0x0143FE44), both through the header's private inline GetALProcAddress.
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES of NFB30 run play names the entry-point slot,
//   FABLE_RETAIL_CSALOPENAL_SOURCE_OUTOFLINE of NFB31 run ool3 turns the header inline into a declaration for this row), reached through
//   engine/CSalOpenALVoice.h (RN-NFB30-1: the SDK emits this inline from SalOpenALVoice.obj, and a direct include of engine/CSalOpenAL.h
//   cannot be graded through a header overlay).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#define FABLE_RETAIL_CSALOPENAL_SOURCE_OUTOFLINE
#include "engine/CSalOpenALVoice.h"

void CSalOpenAL::SourceUnqueueBuffers(unsigned int source, unsigned int count, unsigned int* buffers)
{
    if (!m_pSourceUnqueueBuffers)
        m_pSourceUnqueueBuffers = (void (__cdecl*)(unsigned int, unsigned int, unsigned int*))GetALProcAddress("alSourceUnqueueBuffers");
    m_pSourceUnqueueBuffers(source, count, buffers);
}
