// CSalOpenAL::SourcePause(unsigned int source) -- alSourcePause on a source: resolve and cache the OpenAL entry point on first use (through alGetProcAddress when the platform runs on the router, else GetProcAddress on the OpenAL module), then forward the source id
// Leaf: ?SourcePause@CSalOpenAL@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C72560, 75 bytes, thiscall, ret 4. Its only retail call site is 0x00C727D5 in
//   ?Stop@CSalOpenALVoice@@UAE_N_J@Z 0x00C727B0, on the global platform object ?g_OpenAL@@3VCSalOpenAL@@A 0x0143BDB0.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?SourcePause@CSalOpenAL@@QAEXI@Z (an inline of the SDK
//   header, emitted there as a COMDAT): the same instruction sequence as retail (75 bytes both, 27 / 27 instructions, 0 structural
//   differences, 1 layout-only difference: m_bRouter +0x100 v +0x104; compared over the catalog length), and the SDK body of
//   CSalOpenALVoice::Stop relocates to it at the site where retail calls this row. No PDB set names it. Was the stand-in
//   ?SourcePause@CAudioContext@@QAEXK@Z on a row-local platform model (NFB30 run pause).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (B's spelling, already bound; was the stand-in
//   ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here) and kernel32 GetProcAddress (IAT 0x0143FE44), both through the header's private
//   inline GetALProcAddress. String "alSourcePause" 0x012BEE20.
// Model: engine/CSalOpenAL.h (B's header; new add-only opt-in FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE declares the member and names
//   the entry-point slot m_pSourcePause +0x74; m_hModule +0x04, m_bRouter +0x104 are B's), reached through engine/CSalOpenALVoice.h:
//   the SDK emits this inline from SalOpenALVoice.obj, and retail's copy sits among the voice's functions (0x00C724F0 GetBufferID ..
//   0x00C72600 the voice constructor), so the voice TU is its natural home. (It also keeps the row gradable under a header overlay:
//   engine/CSalOpenAL.h includes "CodaEnvironment.h" by same-directory lookup, which a direct include of an overlay copy cannot resolve.)
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#include "engine/CSalOpenALVoice.h"

void CSalOpenAL::SourcePause(unsigned int source)
{
    if (!m_pSourcePause)
        m_pSourcePause = (void (__cdecl*)(unsigned int))GetALProcAddress("alSourcePause");
    m_pSourcePause(source);
}
