// libvorbis::drft_backward(drft_lookup* l, float* data) -- smallft.c (FFTPACK real FFT): inverse real FFT entry -- for n > 1 runs drftb1 over the data with the lookup's trigcache (twiddles at trigcache + n) and splitcache (factor list)
// Leaf: @drft_backward@8
// Flags: /O2 /Oy /W3 /Gr
// Vendor-proof: libvorbis-1.0.1(lib/smallft.c) @drft_backward@8 -- 29 bytes verified against Fable.exe 0x00C9BC30
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00C969D0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9BC30, 29 bytes. libvorbis 1.0.1 lib/smallft.c `drft_backward`.
// Identity (two sources): (1) the `if(l->n==1)return; drftb1(l->n,data,l->trigcache,l->trigcache+l->n,l->splitcache)` body is drft_backward's (public API, extern "C" __fastcall: l in ecx, data in edx); (2) follows the landed drft_forward 0x00C9BC10 (the forward twin, same 29-byte shape calling drftf1) and precedes drft_init 0x00C9BC50; it is the only caller of drftb1 0x00C9B9F0 (call at 0x00C9BC45) and mdct/psy code calls it as `@drft_backward@8`.
//   static as `static __declspec(noinline) __stdcall` inside `extern "C" {}`, so VC7.1 /O2 assigns retail's private conventions itself
//   (no /GL). Only `@drft_backward@8` is this row.
// Original libvorbis smallft.c (libvorbis 1.0.1, unmodified function bodies); BSD-style terms in reference COPYING.
#include "../src/compiled/00/c9/libvorbis_dradf2_00c969d0.cpp"
