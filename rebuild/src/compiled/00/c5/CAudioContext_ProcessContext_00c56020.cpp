// CSalOpenAL::ProcessEnd() -- slot 11 of the OpenAL platform: resume the context after the update pass (alcProcessContext, resolved from the module export table on first use), clear the suspended flag and the pending update flags
// Leaf: ?ProcessEnd@CSalOpenAL@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56020, 60 bytes, thiscall, plain `ret`. No call site; its one absolute reference is slot 11 of
//   vftable 0x012B8C18.
// Name: slot position, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?ProcessEnd@CSalOpenAL@@UAEXXZ is slot 11 of the SDK
//   ??_7CSalOpenAL@@6B@ and has this body less one instruction (53 bytes, 17 instructions; retail 60 bytes, 18: this fork also clears the
//   suspended flag +0x1B0, i.e. it expands the private Resume()). Not the SDK instruction sequence: basis slot-position, body differs.
//   No PDB set names it. Was the stand-in ?ProcessContext@CAudioContext@@QAEXXZ on a row-local model (NFB32 run vs1).
// Callees: kernel32 GetProcAddress (IAT 0x0143FE44, "alcProcessContext" 0x012B87A4) on the module handle +4, then the resolved entry
//   point (cdecl) with the context +0x100.
// Model: engine/CSalOpenAL.h (B's header; the private inline Resume() is B's; opt-in FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS of NFB32 run
//   vs1 declares the virtual), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#include "engine/CSalOpenALVoice.h"

void CSalOpenAL::ProcessEnd()
{
    Resume();
    m_ffUpdate = 0;
}
