// CSalOpenAL::Listener3f(int param, float value1, float value2, float value3) -- alListener3f: set a three-float property of the listener: resolve and cache the OpenAL entry point on first use (through alGetProcAddress when the platform runs on the router, else GetProcAddress on the OpenAL module), then forward the four arguments
// Leaf: ?Listener3f@CSalOpenAL@@QAEXHMMM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C560F0, 84 bytes, thiscall, ret 10h. No retail call site and no absolute reference (raw scan):
//   this is the out-of-line copy of an SDK header inline that the callers expand.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?Listener3f@CSalOpenAL@@QAEXHMMM@Z (an SDK header inline emitted there as a
//   COMDAT): the same instruction sequence as retail over the row length (84 bytes both, 27 / 27 instructions, 0 structural
//   differences, 1 layout-only difference: m_bRouter +0x100 v +0x104). No other SDK member has this shape; the row pushes "alListener3f" 0x012B8C5C and caches into +0x98.
//   No PDB set names it. Was the stand-in ?Listener3f@CAudioContext@@QAEXJMMM@Z on a row-local platform model (NFB31 run lst3).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (was the stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here) and
//   kernel32 GetProcAddress (IAT 0x0143FE44), both through the header's private inline GetALProcAddress.
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_LISTENER_API of NFB31 run lst3 declares the member and names the entry-point
//   slot), reached through engine/CSalOpenALVoice.h (RN-NFB30-1: a direct include of engine/CSalOpenAL.h cannot be graded through a
//   header overlay).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#define FABLE_RETAIL_CSALOPENAL_LISTENER_API
#include "engine/CSalOpenALVoice.h"

void CSalOpenAL::Listener3f(int param, float value1, float value2, float value3)
{
    if (!m_pListener3f)
        m_pListener3f = (void (__cdecl*)(int, float, float, float))GetALProcAddress("alListener3f");
    m_pListener3f(param, value1, value2, value3);
}
