// libvorbis::drft_forward(drft_lookup* l, float* data) -- smallft.c: forward real FFT of data in place (no-op for n == 1) through drftf1
// Leaf: @drft_forward@8
// Flags: /O2 /Oy /W3 /Gr
// Vendor-proof: libvorbis-1.0.1(lib/smallft.c) @drft_forward@8 -- 30 bytes verified against Fable.exe 0x00C9BC10
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00C969D0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9BC10, 30 bytes, `__fastcall` (l in ecx, data in edx). Sole caller 0x00C9F0FE (libvorbis).
// Name: libvorbis 1.0.1 smallft.c `drft_forward` -- (1) the body is drft_forward's exactly (n == 1 test, then
//   drftf1(n, data, trigcache, trigcache + n, splitcache)) and the whole upstream forward chain compiled in this TU
//   reproduces it; (2) its neighbours are the smallft.c tail in source order: 0x00C9BC30 drft_backward (same shape,
//   calls drftb1 0x00C9B9F0), 0x00C9BC50 drft_init and 0x00C9BC90 drft_clear (both landed as @drft_init@8 / drft_clear).
//   The catalog's DiscardAsyncData is a propagated label.
// Callees: drftf1 @ 0x00C98E80 (static, private convention: ch in eax, ifac in ecx, c in edi, n and wa pushed, `ret 8`);
//   it calls dradf2 0x00C969D0 (`ret 8`), dradf4 0x00C96D20 (`ret 10h`), dradfg 0x00C97600 (`ret 1Ch`).
// Lever (chunk 604): the parked retry1 TU had drftf1 as a same-TU static but dradf2/dradf4/dradfg extern, and VC7.1 gave
//   drftf1 c in esi / ifac in edx. With the real upstream bodies of dradf2, dradf4 and dradfg as same-TU
//   `static __declspec(noinline) __stdcall` functions (all four are callee-pop in retail), VC7.1 picks retail's private
//   convention for drftf1 itself (c in edi, ifac in ecx): RELOCATION_MATCH. drfti1 / fdrffti / drft_init stay as in the
//   landed rows (0x00C96800 / 0x00C969B0 / 0x00C9BC50).
// Original libvorbis smallft.c (libvorbis 1.0.1, lib/smallft.c, unmodified function bodies); BSD-style terms in reference COPYING.
#include "../src/compiled/00/c9/libvorbis_dradf2_00c969d0.cpp"
