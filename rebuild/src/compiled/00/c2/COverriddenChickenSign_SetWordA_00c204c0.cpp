// CSoundPlayParameterOverride::SetPriority(unsigned short value) -- store the record's word A (+0x0a) through the embedded parameter record and mark it overridden (bit 0x10 of the set mask)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C204C0, 23 bytes (+9 int3), `__fastcall`, `ret 4`. Descriptive names: no PDB or
//   RTTI covers the libpk audio library; the manifest's "bind2nd<std::greater<long>,long>" is propagated.
// Identity: one of a run of nine identical-shape setters 0x00C203C0..0x00C204C0 (set-mask bits 1, 2, 4, 8, 0x10, 0x20,
//   0x80, 0x100, 0x200), each forwarding to one CSoundPlayParameters field setter of the record at +8 and OR-ing its bit into the
//   dword at +0. The only caller, the descriptor loader 0x00C27C10, calls this one when bit 0x10 of the descriptor's
//   byte +0x26 is set, passing the descriptor's word +0x44. CSoundPlayParameters is chunk 433/435's descriptive name for the
//   packed 0x14-byte sound-parameter record (word A at +0x0a).
// Callee: CSoundPlayParameters::SetPriority @ 0x00C1BBC0 (`mov ax,[esp+4] ; mov [ecx+0Ah],ax ; ret 4`).
// Shape: the forwarded call first (the argument re-pushed as a dword, the sub-object by `lea ecx,[esi+8]`), then the
//   read-modify-write `or dword ptr [esi],10h` with `this` kept in esi across the call.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c204c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetPriority@CSoundPlayParameterOverride@@QAEXI@Z
// Flags: /O2 /Oy /W3
// Descriptive: LHA option field at 00C27C10 and packed receiver at +8.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::SetPriority(unsigned int value)
{
    Params.SetPriority(value);
    WhichParams |= 0x10;
}
