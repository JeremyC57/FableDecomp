// CSalOpenAL::SourceRewind(unsigned int source) -- alSourceRewind on a source: resolve and cache the OpenAL entry point on first use (through alGetProcAddress when the platform runs on the router, else GetProcAddress on the OpenAL module), then forward the source id
// Leaf: ?SourceRewind@CSalOpenAL@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C725B0, 69 bytes, thiscall, ret 4. No retail call site (raw E8 / E9 scan): the caller
//   0x00C72800 (?SetPlayCursor@CSalOpenALVoice) expands the SDK header inline; this is the out-of-line copy the compiler also emitted.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?SourceRewind@CSalOpenAL@@QAEXI@Z (an SDK header inline
//   emitted there as a COMDAT): the same instruction sequence as retail over the row length (69 bytes both, 21 / 21 instructions,
//   0 structural differences, 1 layout-only difference: m_bRouter +0x100 v +0x104). The SDK members DistanceModel and GetString are
//   the same shape; what tells this row from them is the string it pushes, "alSourceRewind" 0x012BEE30, and the slot it caches into, +0x84.
//   No PDB set names it. Was the stand-in ?SourceRewind@CAudioContext@@QAEXK@Z on a row-local platform model (NFB31 run ool3).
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

void CSalOpenAL::SourceRewind(unsigned int source)
{
    if (!m_pSourceRewind)
        m_pSourceRewind = (void (__cdecl*)(unsigned int))GetALProcAddress("alSourceRewind");
    m_pSourceRewind(source);
}
