// libvorbis::dradb3(int ido, int l1, float* cc, float* ch, float* wa1, float* wa2) -- smallft.c (FFTPACK real FFT): backward (inverse) radix-3 pass -- for each of the l1 sub-transforms, combines the three packed inputs of cc with taur = -1/2 and taui = sqrt(3)/2 into the three outputs of ch, then rotates the inner pairs by the twiddle factors wa1 and wa2
// Leaf: _dradb3@24
// Flags: /O2 /Oy /W3 /Gr
// Vendor-proof: libvorbis-1.0.1(lib/smallft.c) @dradb3@24 -- 1190 bytes verified against Fable.exe 0x00C99400
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00C969D0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C99400, 1190 bytes. libvorbis 1.0.1 lib/smallft.c `static void dradb3(...)`, kept out of
//   line with a private register convention (ido in edi, l1 in ecx, cc in edx, ch/wa1/wa2 pushed, `ret 10h`). Sole caller drftb1
//   0x00C9B9F0 (calls at 0x00C9BAC5 / 0x00C9BAD8).
// Identity (two sources): (1) the body is dradb3 verbatim -- `taur` (-.5f, 0x013A3DFC) and `taui` (.8660254f, 0x013A3E00) as
//   static float constants, the first loop `tr2=cc[t3-1]+cc[t3-1]; cr2=cc[t5]+(taur*tr2); ... ci3=taui*(cc[t3]+cc[t3])`
//   (VC7.1 /O2 unrolls it by four), the `ido==1` return, and the twiddle loop writing `ch[t9-1]=wa1[i-2]*dr2-wa1[i-1]*di2` /
//   `ch[t10-1]=wa2[i-2]*dr3-wa2[i-1]*di3`; (2) smallft.c file order: dradb2 0x00C99060, dradb3 0x00C99400, dradb4 0x00C998B0,
//   dradbg 0x00C9A230, drftb1 0x00C9B9F0. The catalog name "MDCT_Analysis" is a descriptive guess (this is the FFT, not the MDCT).
//   `static __declspec(noinline) __stdcall` inside `extern "C" {}`, so VC7.1 /O2 assigns retail's private conventions itself
//   (no /GL); the backward half (dradb2/3/4/g, drftb1, drft_backward) is added in upstream order. Only `_dradb3@24` is this row.
// Original libvorbis smallft.c (libvorbis 1.0.1, unmodified function bodies); BSD-style terms in reference COPYING.
#include "../src/compiled/00/c9/libvorbis_dradf2_00c969d0.cpp"
