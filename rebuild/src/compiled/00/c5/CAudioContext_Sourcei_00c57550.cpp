// CSalOpenAL::SourceI(unsigned int source, int param, int value) -- alSourcei: resolve the entry point on first use (through alGetProcAddress when the platform routes through it, else from the OpenAL module export table), then forward the arguments
// Leaf: ?SourceI@CSalOpenAL@@QAEXIHH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57550, 70 bytes, thiscall, ret 0Ch. Two retail call sites: 0x00C57800 and B's unmatched 0x00C72D00 (no landed row).
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?SourceI@CSalOpenAL@@QAEXIHH@Z (an SDK header inline emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (70 bytes both, 25 / 25 instructions, 0 structural differences,
//   1 layout-only difference). Told apart from its same-shape siblings by the string it pushes, "alSourcei" 0x012B8E58, and the slot it caches into, +0x5C. No PDB set names it. Was the stand-in ?Sourcei@CAudioContext@@QAEXKJJ@Z on a row-local platform
//   model (NFB33 run buf).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 when m_bRouter (+0x104) is set, else kernel32 GetProcAddress
//   (IAT 0x0143FE44) on the module handle +4; then the resolved entry point (cdecl).
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_SOURCEI_OUTOFLINE of NFB33 run buf turns B's inline SourceI into a declaration for this row), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
// Owner port (advisor kit r16, RULINGS A4.2 / g52 HEAD_DUPLICATES): this row was the strong out-of-line definition (opt-in SOURCEI_OUTOFLINE) of a
//   CSalOpenAL inline that 2 to 12 landed audio rows also emit pick-any, a link-level duplicate (R-LNK2005-HEADER). It now takes the
//   header's in-class body under the opt-ins those emitters use, and a scaffolding helper takes the member's address so this object
//   emits the same pick-any COMDAT as every includer (the nf86 / nf88 form). The bytes are the same.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS

#include "engine/CSalOpenALVoice.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's COMDAT; never called)
typedef void (CSalOpenAL::*SourceIPtr)(unsigned int,int,int);
SourceIPtr AddressOfSourceI() { return &CSalOpenAL::SourceI; }
}
