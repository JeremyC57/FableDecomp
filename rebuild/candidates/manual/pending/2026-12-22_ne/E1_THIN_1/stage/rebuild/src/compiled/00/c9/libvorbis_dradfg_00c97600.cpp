// libvorbis::dradfg(int ido, int ip, int l1, int idl1, float* cc, float* c1, float* c2, float* ch, float* ch2, float* wa) -- smallft.c (FFTPACK real FFT): forward general-radix pass -- the FFTPACK mixed-radix stage for any factor ip (3, 5, ...): rotates by the twiddles wa, accumulates the ip sub-transforms with the running cosine / sine pair (ar1 / ai1 from the tpi/ip angle) and packs the result into cc
// Leaf: _dradfg@40
// Flags: /O2 /Oy /W3 /Gr
// Vendor-proof: libvorbis-1.0.1(lib/smallft.c) @dradfg@40 -- 6263 bytes verified against Fable.exe 0x00C97600
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00C969D0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C97600, 6263 bytes. libvorbis 1.0.1 lib/smallft.c `dradfg` (a file static kept out of line with a private register convention: the first arguments in ecx / edx / eax, the rest pushed, callee-pop ret).
// Identity (two sources): (1) the arg = tpi/ip, dcp = cos(arg), dsp = sin(arg) prologue, the `ido==1` goto L119 structure and the ar1h / ai1 recurrence (`ar1h = dcp*ar1 - dsp*ai1`) are dradfg's; (2) both drftf1 0x00C98E80 general-radix sites (na==0 at 0x00C98F2B, else at 0x00C98F49, 10 arguments: ido, ip, l1, idl1, cc, c1, c2, ch, ch2, wa); file order between dradf4 0x00C96D20 and drftf1; the catalog name "FFT_2D_Radix2" is a guess.
//   static as `static __declspec(noinline) __stdcall` inside `extern "C" {}`, so VC7.1 /O2 assigns retail's private conventions itself
//   (no /GL). Only `_dradfg@40` is this row.
// Original libvorbis smallft.c (libvorbis 1.0.1, unmodified function bodies); BSD-style terms in reference COPYING.
#include "../src/compiled/00/c9/libvorbis_dradf2_00c969d0.cpp"
