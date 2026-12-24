// libvorbis::dradb4(int ido, int l1, float* cc, float* ch, float* wa1, float* wa2, float* wa3) -- smallft.c (FFTPACK real FFT): backward (inverse) radix-4 pass -- for each of the l1 sub-transforms, rebuilds the four quarter-length outputs in ch from the packed inputs of cc (with the sqrt2 = 1.414213562373095f edge rotation), then rotates the inner pairs by the twiddle tables wa1 / wa2 / wa3
// Leaf: _dradb4@28
// Flags: /O2 /Oy /W3 /Gr
// Vendor-proof: libvorbis-1.0.1(lib/smallft.c) @dradb4@28 -- 2418 bytes verified against Fable.exe 0x00C998B0
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00C969D0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C998B0, 2418 bytes. libvorbis 1.0.1 lib/smallft.c `dradb4` (a file static kept out of line with a private register convention: the first arguments in ecx / edx / eax, the rest pushed, callee-pop ret).
// Identity (two sources): (1) the sqrt2 edge product and the `tr1 = cc[t5-1] - cc[t6-1]; tr2 = cc[t5-1] + cc[t6-1]` quarter butterflies with three twiddles are dradb4's; (2) sole caller drftb1 0x00C9B9F0 (ip==4 site, call at 0x00C9BB4B); file order between dradb3 0x00C99400 and dradbg 0x00C9A230; the catalog name "FFT_MixedRadixDecomposition" is a guess (the mixed-radix pass is dradbg).
//   static as `static __declspec(noinline) __stdcall` inside `extern "C" {}`, so VC7.1 /O2 assigns retail's private conventions itself
//   (no /GL). Only `_dradb4@28` is this row.
// Original libvorbis smallft.c (libvorbis 1.0.1, unmodified function bodies); BSD-style terms in reference COPYING.
#include "../src/compiled/00/c9/libvorbis_dradf2_00c969d0.cpp"
