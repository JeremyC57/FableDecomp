// GFGetTopBit(unsigned long value) -- index of the highest set bit, floor(log2(value)): -1 for 0, 31 for values with the top bit set, else a branch-free five-step binary search over (value + 1)
// Leaf: ?GFGetTopBit@@YIKK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099FDB0, length 123 bytes. Callees: none.
// Name (agentNF3, 2026-11-10): FableWin.pdb ?GFGetTopBit@@YIKK@Z (FableWin 0x02C87570; __fastcall, unsigned long in and out), listed
//   next to ?GFGetNextPowerOfTwo@@YIKK@Z, whose body is `1 << GFGetTopBit(2 * value - 1)` (the expansion retail inlines twice into
//   CTexture::GetNextValidDimensions 0x009FA620, landed on engine/GFGetNextPowerOfTwo.h); second source: this body (the top-bit index,
//   -1 for 0). No Ego_r.pdb symbol at this body. Was landed as the descriptive free `long __fastcall HighestSetBit(unsigned long)`;
//   the manifest's CEngine::GetScratchZBufferD24S8 is a propagated name.
// This is the out-of-line definition retail keeps; engine/GFGetNextPowerOfTwo.h carries the same body as the inline copy its callers
//   expand, so this TU defines it instead of including that header.
// Shape: `test esi,esi ; jne` + `or eax,-1` (value 0), `cmp esi,80000000h ; jb` + `mov eax,1Fh`, then `inc esi` (the parameter
//   itself incremented) and four steps of `((1 << (r + k)) - n) >> 31 & k` added into edx (the first step's `0x10000 - n` is the
//   folded `1 << 16`); the last step adds into eax.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): retail emitted this header inline once, where used (pick-any COMDAT).
//   The row defined it strongly out of line, so every includer that emits the same inline (Codex pass 32 rows 0x009A01C0,
//   0x00A68690, landed 0x00A68370) gave LNK2005 in the /FORCE link. The row now includes the shared engine/GFGetNextPowerOfTwo.h body
//   (the same statements) and takes its address in an anonymous-namespace helper, so it emits the one pick-any COMDAT like every
//   includer (GOTCHAS nf86 / nf88; form of 0x008C7A70).
//   Was: a row-local strong definition of the same statements.
#include "engine/GFGetNextPowerOfTwo.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared GFGetTopBit so this object emits it out of line as a pick-any
// COMDAT (retail 0x0099FDB0 is that out-of-line copy). Internal to this TU; never called.
unsigned long (FABLE_FASTCALL* ReferenceGFGetTopBit())(unsigned long)
{
    return &GFGetTopBit;
}
}
