// libvorbis::drft_init(drft_lookup* l, int n) -- smallft.c: record n, allocate the 3n-float trig cache and the 32-int split cache, then set them up through fdrffti
// Leaf: @drft_init@8
// Flags: /O2 /Oy /W3 /Gr
// Vendor-proof: libvorbis-1.0.1(lib/smallft.c) @drft_init@8 -- 53 bytes verified against Fable.exe 0x00C9BC50
// Shape (retry1): parked as an "LTCG eax-argument convention" gap; this is libvorbis 1.0.1 smallft.c's static fdrffti. Inside one
//   smallft.c TU (C, /Gr like the landed drft_clear) with the static drfti1 0x00C96800 and the caller drft_init 0x00C9BC50, VC7.1 /O2
//   gives the static retail's private convention itself (n in eax, wsave in edx, ifac in ecx).
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00C969D0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9BC50, 53 bytes, `__fastcall` (l in ecx, n in edx), calloc import [0x01440058] hoisted into
//   ebx, tail `jmp` to fdrffti 0x00C969B0 with n/wsave/ifac left in eax/edx/ecx. Callers 0x00C8F2D7 / 0x00C8F2E2.
// Callee: drfti1 @ 0x00C96800 (static, `__stdcall`-style `ret 0Ch`; landed as `_drfti1@12`).
// Label correction: the catalog's `_Cons_val<allocator<CCharString>,...>` is propagated; the parked FFT_InitFactorsUnlessTrivial_00c969b0
//   is libvorbis fdrffti (smallft.c: `if (n == 1) return; drfti1(n, wsave+n, ifac);`).
// Original libvorbis smallft.c; BSD-style terms in reference COPYING.
#include "../src/compiled/00/c9/libvorbis_dradf2_00c969d0.cpp"
