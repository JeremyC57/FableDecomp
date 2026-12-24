// libvorbis::drftb1(int n, float* c, float* ch, float* wa, int* ifac) -- smallft.c (FFTPACK real FFT): backward (inverse) driver -- walks the factor list ifac from the first factor up, ping-pongs between the data buffer c and the scratch buffer ch (na flag) and runs each stage through dradb4 (factor 4), dradb2 (factor 2), dradb3 (factor 3) or the general dradbg, then copies ch back into c when the result ended in the scratch buffer
// Leaf: _drftb1@20
// Flags: /O2 /Oy /W3 /Gr
// Vendor-proof: libvorbis-1.0.1(lib/smallft.c) @drftb1@20 -- 536 bytes verified against Fable.exe 0x00C9B9F0
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00C969D0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9B9F0, 536 bytes. libvorbis 1.0.1 lib/smallft.c `static void drftb1(...)`, kept out of
//   line with a private register convention (ifac in ecx, n/c/ch/wa split between registers and the stack, `ret 0Ch`). Sole
//   caller drft_backward 0x00C9BC30. Callees: dradbg 0x00C9A230 (call at 0x00C9BA8D), dradb3 0x00C99400 (0x00C9BAC5 /
//   0x00C9BAD8), dradb2 0x00C99060 (0x00C9BB07), dradb4 0x00C998B0 (0x00C9BB4A).
// Identity (two sources): (1) the body is drftb1 verbatim -- `nf=ifac[1]; na=0; l1=1; iw=1;` then per stage `ip=ifac[k1+2];
//   l2=ip*l1; ido=n/l2; idl1=ido*l1` (imul / idiv / imul), the ip==4 / 2 / 3 / general dispatch with the na ping-pong and
//   `iw+=(ip-1)*ido`, and the final `for(i=0;i<n;i++)c[i]=ch[i]` copy (unrolled by four); (2) the four callees are the
//   smallft.c backward passes in file order right before it (dradb2 0x00C99060, dradb3 0x00C99400, dradb4 0x00C998B0, dradbg
//   0x00C9A230), and drft_backward 0x00C9BC30 sits between the landed drft_forward 0x00C9BC10 and drft_init 0x00C9BC50.
//   The catalog name "Audio_TransformFFTCoefficients" is a descriptive guess.
//   `static __declspec(noinline) __stdcall` inside `extern "C" {}`, so VC7.1 /O2 assigns retail's private conventions itself
//   (no /GL); the backward half (dradb2/3/4/g, drftb1, drft_backward) is added in upstream order. Only `_drftb1@20` is this row.
// Original libvorbis smallft.c (libvorbis 1.0.1, unmodified function bodies); BSD-style terms in reference COPYING.
#include "../src/compiled/00/c9/libvorbis_dradf2_00c969d0.cpp"
