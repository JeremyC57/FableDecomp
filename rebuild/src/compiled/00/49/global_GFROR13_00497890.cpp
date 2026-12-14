// GFROR13(unsigned long) -- rotate-right-by-13 hash step (__fastcall)
// Leaf: ?GFROR13@@YIJK@Z
// Retail-asm: 0x00497891 `mov [esp],ecx` + 0x00497894 `ror dword ptr [esp],0Dh` rotates the fastcall argument's stack home in memory; VC7.1 C++ (_lrotr or (v>>13)|(v<<19)) rotates in a register (`mov eax,ecx; ror eax,0Dh`), so the original was `inline-asm ror value, 13` on the parameter.
// Helper (2026-11-05 asm migration): the retail inline-asm block is the shared engine/GFROR13.h (byte-matching path + FABLE_PORTABLE twin);
//   the row has no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family ROR.
// Coordinator fix (pass 33 rows kit g14, route R-LNK2005-HEADER, 2026-12-14): a user that sees GFROR13's inline definition calls an
//   out-of-line copy, emitted as a pick-any COMDAT. This row defined it strongly, so Codex pass 33 row 0x009397E0 (which needs the inline
//   definition: declared only, it grades DIFFER(575v571)) gave LNK2005 in the real link. The definition now lives in the shared
//   engine/GFROR13Inline.h (0x009397E0's text: the same GF_ROR13 statement and return as this row's), and this row emits the one pick-any
//   COMDAT through an anonymous-namespace helper that takes its own address (GOTCHAS nf86 / nf88; EXTRA_RULES 2026-12-08 B12A 1).
//   Was: the same body as a strong out-of-line definition (5 lines).
#include "engine/GFROR13Inline.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x00497890 is that out-of-line copy). Internal to this TU; never called.
typedef long (__fastcall *OwnerFn)(unsigned long);
OwnerFn ReferenceOwner() { return &GFROR13; }
}
