// libvorbis::dradf4(int ido, int l1, float* cc, float* ch, float* wa1, float* wa2, float* wa3) -- smallft.c (FFTPACK real FFT): forward radix-4 pass -- for each of the l1 sub-transforms, combines the four quarter-length inputs of cc into ch with the hsqt2 = sqrt(1/2) edge rotation, then rotates the inner pairs by the three twiddle tables wa1 / wa2 / wa3 and handles the even-ido edge elements
// Leaf: _dradf4@28
// Flags: /O2 /Oy /W3 /Gr
// Vendor-proof: libvorbis-1.0.1(lib/smallft.c) @dradf4@28 -- 2267 bytes verified against Fable.exe 0x00C96D20
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00C969D0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C96D20, 2267 bytes. libvorbis 1.0.1 lib/smallft.c `dradf4` (a file static kept out of line with a private register convention: the first arguments in ecx / edx / eax, the rest pushed, callee-pop ret).
// Identity (two sources): (1) the hsqt2 = .70710678118654752f product on the ch[3*t0...] edge pair and the three-twiddle inner loop (`cr2 = wa1[i-2]*cc[t3-1] + wa1[i-1]*cc[t3]` ...) are dradf4's; (2) sole caller drftf1 0x00C98E80 (ip==4 site, call at 0x00C98FB7); file order between dradf2 0x00C969D0 and dradfg 0x00C97600; the catalog name "FFT_Radix2Stage" is a guess (the radix-2 pass is dradf2).
//   static as `static __declspec(noinline) __stdcall` inside `extern "C" {}`, so VC7.1 /O2 assigns retail's private conventions itself
//   (no /GL). Only `_dradf4@28` is this row.
// Original libvorbis smallft.c (libvorbis 1.0.1, unmodified function bodies); BSD-style terms in reference COPYING.
#include "../src/compiled/00/c9/libvorbis_dradf2_00c969d0.cpp"
