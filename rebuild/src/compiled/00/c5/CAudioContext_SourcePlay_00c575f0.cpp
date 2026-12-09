// CSalOpenAL::SourcePlay(unsigned int source) -- alSourcePlay on a source: resolve and cache the OpenAL entry point on first use (through alGetProcAddress when the platform runs on the router, else GetProcAddress on the OpenAL module), then forward the source id
// Leaf: ?SourcePlay@CSalOpenAL@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C575F0, 75 bytes, thiscall, ret 4. Retail call sites: 0x00C57E61 (the OpenAL streaming
//   buffer's UnlockChunk 0x00C57D80), 0x00C728AA (?SetPlayCursor@CSalOpenALVoice 0x00C72800) and 0x00C73283 (?Update@CSalOpenALVoice
//   0x00C73050), all on the global platform object ?g_OpenAL@@3VCSalOpenAL@@A 0x0143BDB0.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?SourcePlay@CSalOpenAL@@QAEXI@Z (an inline of the SDK
//   header, emitted there as a COMDAT): the same instruction sequence as retail (75 bytes both, 27 / 27 instructions, 0 structural
//   differences, 1 layout-only difference: m_bRouter +0x100 v +0x104; compared over the catalog length), and the SDK bodies of
//   CSalOpenALVoice::SetPlayCursor and Update relocate to it at the sites where retail calls this row. No PDB set names it. Was the
//   stand-in ?SourcePlay@CAudioContext@@QAEXK@Z on a row-local platform model (NFB30 run play).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (B's spelling, already bound; was the stand-in
//   ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here) and kernel32 GetProcAddress (IAT 0x0143FE44), both through the header's private
//   inline GetALProcAddress. String "alSourcePlay" 0x012B8E74.
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE of NFB30 run pause declares the member and
//   names the entry-point slot m_pSourcePlay +0x6C), reached through engine/CSalOpenALVoice.h (the SDK emits this inline from
//   SalOpenALVoice.obj; and engine/CSalOpenAL.h includes "CodaEnvironment.h" by same-directory lookup, which a direct include of an
//   overlay copy cannot resolve).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#include "engine/CSalOpenALVoice.h"

void CSalOpenAL::SourcePlay(unsigned int source)
{
    if (!m_pSourcePlay)
        m_pSourcePlay = (void (__cdecl*)(unsigned int))GetALProcAddress("alSourcePlay");
    m_pSourcePlay(source);
}
