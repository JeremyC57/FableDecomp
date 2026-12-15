// CSalOpenAL::GetError() -- alGetError: resolve the entry point on first use (through alGetProcAddress when the platform routes through it, else from the OpenAL module export table), then return the current AL error (which also clears it)
// Leaf: ?GetError@CSalOpenAL@@QAEHXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D960, 67 bytes, thiscall, plain ret. Six retail call sites: 0x00C4E1B0 (1), 0x00C57800 (4), 0x00C72C40 (1).
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL2DVoice.obj ?GetError@CSalOpenAL@@QAEHXZ (an SDK header inline emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (67 bytes both, 21 / 21 instructions, 0 structural differences,
//   1 layout-only difference). Told apart from its same-shape siblings by the string it pushes, "alGetError" 0x012B87E8, and the slot it caches into, +0xE0. No PDB set names it. Was the stand-in ?GetError@CAudioContext@@QAEJXZ on a row-local platform
//   model (NFB33 run buf).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 when m_bRouter (+0x104) is set, else kernel32 GetProcAddress
//   (IAT 0x0143FE44) on the module handle +4; then the resolved entry point (cdecl).
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_GETERROR_OUTOFLINE of NFB33 run buf turns B's inline GetError into a declaration for this row), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
// Owner port (advisor kit r16, RULINGS A4.2 / g52 HEAD_DUPLICATES): this row was the strong out-of-line definition (opt-in GETERROR_OUTOFLINE) of a
//   CSalOpenAL inline that 2 to 12 landed audio rows also emit pick-any, a link-level duplicate (R-LNK2005-HEADER). It now takes the
//   header's in-class body under the opt-ins those emitters use, and a scaffolding helper takes the member's address so this object
//   emits the same pick-any COMDAT as every includer (the nf86 / nf88 form). The bytes are the same.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS

#include "engine/CSalOpenALVoice.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's COMDAT; never called)
typedef int (CSalOpenAL::*GetErrorPtr)();
GetErrorPtr AddressOfGetError() { return &CSalOpenAL::GetError; }
}
