// CSalOpenAL::GetSourceI(unsigned int source, int param, int* value) -- alGetSourcei on a source: resolve and cache the OpenAL entry point on first use (through alGetProcAddress when the platform runs on the router, else GetProcAddress on the OpenAL module), then forward the three arguments
// Leaf: ?GetSourceI@CSalOpenAL@@QAEXIHPAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C575A0, 70 bytes, thiscall, ret 0Ch. No retail call site (raw E8 / E9 scan): the callers
//   expand the SDK header inline (0x00C57D80, 0x00C72800, 0x00C73050); this is the out-of-line copy the compiler also emitted.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?GetSourceI@CSalOpenAL@@QAEXIHPAH@Z (an SDK header inline
//   emitted there as a COMDAT): the same instruction sequence as retail over the row length (70 bytes both, 25 / 25 instructions,
//   0 structural differences, 1 layout-only difference: m_bRouter +0x100 v +0x104). The SDK siblings SourceI / SourceF / SourceFv are
//   the same shape; what tells this row from them is the string it pushes, "alGetSourcei" 0x012B8E64, and the slot it caches into,
//   +0x68. No PDB set names it. Was the stand-in ?GetSourcei@CAudioContext@@QAEXKJPAJ@Z on a row-local platform model (NFB31 run ool3).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (was the stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here) and
//   kernel32 GetProcAddress (IAT 0x0143FE44), both through the header's private inline GetALProcAddress.
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES of NFB30 run play names the entry-point slot,
//   FABLE_RETAIL_CSALOPENAL_SOURCE_OUTOFLINE of NFB31 run ool3 turns the header inline into a declaration for this row), reached through
//   engine/CSalOpenALVoice.h (RN-NFB30-1: the SDK emits this inline from SalOpenALVoice.obj, and a direct include of engine/CSalOpenAL.h
//   cannot be graded through a header overlay).
// Owner port (advisor kit r16, RULINGS A4.2 / g52 HEAD_DUPLICATES): this row was the strong out-of-line definition (opt-in SOURCE_OUTOFLINE) of a
//   CSalOpenAL inline that 2 to 12 landed audio rows also emit pick-any, a link-level duplicate (R-LNK2005-HEADER). It now takes the
//   header's in-class body under the opt-ins those emitters use, and a scaffolding helper takes the member's address so this object
//   emits the same pick-any COMDAT as every includer (the nf86 / nf88 form). The bytes are the same.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#include "engine/CSalOpenALVoice.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's COMDAT; never called)
typedef void (CSalOpenAL::*GetSourceIPtr)(unsigned int,int,int*);
GetSourceIPtr AddressOfGetSourceI() { return &CSalOpenAL::GetSourceI; }
}
