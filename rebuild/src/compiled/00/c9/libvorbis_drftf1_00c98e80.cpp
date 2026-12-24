// libvorbis::drftf1(int n, float* c, float* ch, float* wa, int* ifac) -- smallft.c (FFTPACK real FFT): forward driver -- walks the factor list ifac from the last factor down, ping-pongs between the data buffer c and the scratch buffer ch (na flag) and runs each stage through dradf4 (factor 4), dradf2 (factor 2) or the general dradfg, then copies ch back into c when the result ended in the scratch buffer
// Leaf: _drftf1@20
// Flags: /O2 /Oy /W3 /Gr
// Vendor-proof: libvorbis-1.0.1(lib/smallft.c) @drftf1@20 -- 470 bytes verified against Fable.exe 0x00C98E80
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00C969D0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C98E80, 470 bytes. libvorbis 1.0.1 lib/smallft.c `static void drftf1(...)`, kept out of
//   line with a private register convention (ch in eax, ifac in ecx, c in edi, n and wa pushed, `ret 8`). Sole caller
//   drft_forward 0x00C9BC10 (landed). Callees: dradfg 0x00C97600 (calls at 0x00C98F2A / 0x00C98F48), dradf2 0x00C969D0
//   (0x00C98F6F / 0x00C98F7A), dradf4 0x00C96D20 (0x00C98FB6).
// Identity (two sources): (1) the body is drftf1 verbatim -- `nf=ifac[1]; na=1; l2=n; iw=n;` then per stage `kh=nf-k1;
//   ip=ifac[kh+1]; l1=l2/ip; ido=n/l2` (the two idiv), the ip==4 / ip==2 / general dispatch with the na ping-pong, and the
//   final `for(i=0;i<n;i++)c[i]=ch[i]` copy (unrolled by four); (2) the three callees are the smallft.c forward passes
//   named by the landed drft_forward row 0x00C9BC10. The catalog name "FFT_2D_DispatchByRadix" is a descriptive guess.
//   `static __declspec(noinline) __stdcall` inside `extern "C" {}`, so VC7.1 /O2 assigns retail's private conventions itself
//   (no /GL); the backward half (dradb2/3/4/g, drftb1, drft_backward) is added in upstream order. Only `_drftf1@20` is this row.
// Original libvorbis smallft.c (libvorbis 1.0.1, unmodified function bodies); BSD-style terms in reference COPYING.
#include "../src/compiled/00/c9/libvorbis_dradf2_00c969d0.cpp"
