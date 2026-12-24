// libvorbis::dradbg(int ido, int ip, int l1, int idl1, float* cc, float* c1, float* c2, float* ch, float* ch2, float* wa) -- smallft.c (FFTPACK real FFT): backward (inverse) general-radix pass -- the FFTPACK mixed-radix inverse stage for any factor ip: unpacks the ip sub-transforms of cc with the running cosine / sine recurrence (tpi/ip), rotates by the twiddles wa and writes the result through c1 / c2 / ch / ch2
// Leaf: _dradbg@40
// Flags: /O2 /Oy /W3 /Gr
// Vendor-proof: libvorbis-1.0.1(lib/smallft.c) @dradbg@40 -- 6071 bytes verified against Fable.exe 0x00C9A230
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00C969D0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9A230, 6071 bytes. libvorbis 1.0.1 lib/smallft.c `dradbg` (a file static kept out of line with a private register convention: the first arguments in ecx / edx / eax, the rest pushed, callee-pop ret).
// Identity (two sources): (1) the arg = tpi/ip prologue, the `ido<l1` branch pair (L103 / L106), the ipph half loops and the final `c1[t4-1] = wa[idij-2]*ch[t4-1] - wa[idij-1]*ch[t4]` twiddle loop are dradbg's; (2) sole caller drftb1 0x00C9B9F0 (general-radix site, call at 0x00C9BA8E, 10 arguments); file order between dradb4 0x00C998B0 and drftb1; the catalog name "Audio_FFT_MixedRadixTransform" is a guess.
//   static as `static __declspec(noinline) __stdcall` inside `extern "C" {}`, so VC7.1 /O2 assigns retail's private conventions itself
//   (no /GL). Only `_dradbg@40` is this row.
// Original libvorbis smallft.c (libvorbis 1.0.1, unmodified function bodies); BSD-style terms in reference COPYING.
#include "../src/compiled/00/c9/libvorbis_dradf2_00c969d0.cpp"
