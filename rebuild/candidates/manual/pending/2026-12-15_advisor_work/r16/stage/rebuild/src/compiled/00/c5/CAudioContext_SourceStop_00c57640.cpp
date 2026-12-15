// CSalOpenAL::SourceStop(unsigned int source) -- alSourceStop on a source: resolve the entry point on first use (through alGetProcAddress when the platform routes through it, else from the OpenAL module export table), then forward the source name
// Leaf: ?SourceStop@CSalOpenAL@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57640, 75 bytes, thiscall, ret 4. One retail call site: 0x00C579E8 in 0x00C579C0 (the
//   OpenAL streaming buffer's ReleaseBuffer), ported in the same run.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?SourceStop@CSalOpenAL@@QAEXI@Z (an SDK header inline emitted
//   there as a COMDAT): the same instruction sequence as retail over the row length (75 bytes both, 27 / 27 instructions, 0 structural
//   differences, 1 layout-only difference, the slot displacement). SourcePlay / SourcePause / SourceRewind share the shape; this row is
//   told apart by the string it pushes, "alSourceStop" 0x012B8E84, and the slot it caches into, +0x7C. No PDB set names it. Was the
//   stand-in ?SourceStop@CAudioContext@@QAEXK@Z on a row-local platform model (NFB32 run stop).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 when m_bRouter (+0x104) is set, else kernel32 GetProcAddress
//   (IAT 0x0143FE44) on the module handle +4; then the resolved entry point (cdecl).
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_SOURCE_STOP of NFB32 run stop declares the member and names the
//   slot), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
// Owner port (advisor kit r16, RULINGS A4.2 / g52 HEAD_DUPLICATES): this row was the strong out-of-line definition (opt-in SOURCE_STOP (declaration)) of a
//   CSalOpenAL inline that 2 to 12 landed audio rows also emit pick-any, a link-level duplicate (R-LNK2005-HEADER). It now takes the
//   header's in-class body under the opt-ins those emitters use, and a scaffolding helper takes the member's address so this object
//   emits the same pick-any COMDAT as every includer (the nf86 / nf88 form). The bytes are the same.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#define FABLE_RETAIL_CSALOPENAL_SOURCE_STOP
#define FABLE_RETAIL_CSALOPENAL_SOURCESTOP_INLINE
#include "engine/CSalOpenALVoice.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's COMDAT; never called)
typedef void (CSalOpenAL::*SourceStopPtr)(unsigned int);
SourceStopPtr AddressOfSourceStop() { return &CSalOpenAL::SourceStop; }
}
