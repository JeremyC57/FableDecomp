// libvorbis::dradb2(int ido, int l1, float* cc, float* ch, float* wa1) -- smallft.c (FFTPACK real FFT): backward (inverse) radix-2 pass -- for each of the l1 sub-transforms, rebuilds the two half-length outputs in ch from the packed sum / difference pairs of cc, applies the twiddle factors wa1 to the inner pairs and doubles the even-ido edge element (negating its imaginary part)
// Leaf: _dradb2@20
// Flags: /O2 /Oy /W3 /Gr
// Vendor-proof: libvorbis-1.0.1(lib/smallft.c) @dradb2@20 -- 917 bytes verified against Fable.exe 0x00C99060
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00C969D0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C99060, 917 bytes. libvorbis 1.0.1 lib/smallft.c `static void dradb2(...)`, kept out of line
//   with a private register convention (ido in edx, l1 in ecx, cc in eax, ch and wa1 pushed, `ret 8`). Sole caller drftb1
//   0x00C9B9F0 (call at 0x00C9BB07).
// Identity (two sources): (1) the body is dradb2 verbatim -- the first loop `ch[t1]=cc[t2]+cc[t3+t2]; ch[t1+t0]=cc[t2]-cc[t3+t2];
//   t2=(t1+=ido)<<1` (VC7.1 /O2 unrolls it by four), the `ido<2` / `ido==2` tests, the twiddle loop `wa1[i-2]*tr2-wa1[i-1]*ti2`
//   and the L105 edge loop `ch[t1]=cc[t2]+cc[t2]; ch[t1+t0]=-(cc[t2+1]+cc[t2+1])` (the `fadd st,st; fchs` pairs); (2) smallft.c
//   file order: drftf1 0x00C98E80, dradb2 0x00C99060, dradb3 0x00C99400, dradb4 0x00C998B0, dradbg 0x00C9A230, drftb1 0x00C9B9F0,
//   drft_forward 0x00C9BC10 (landed), drft_backward 0x00C9BC30. The catalog name "FFT_Radix4Stage" is a descriptive guess.
//   `static __declspec(noinline) __stdcall` inside `extern "C" {}`, so VC7.1 /O2 assigns retail's private conventions itself
//   (no /GL); the backward half (dradb2/3/4/g, drftb1, drft_backward) is added in upstream order. Only `_dradb2@20` is this row.
// Original libvorbis smallft.c (libvorbis 1.0.1, unmodified function bodies); BSD-style terms in reference COPYING.
#include "../src/compiled/00/c9/libvorbis_dradf2_00c969d0.cpp"
