// libvorbis::mdct_butterfly_32(DATA_TYPE* x) -- mdct.c: the 32-point MDCT butterfly stage -- rotates the eight (x[k], x[k+1]) / (x[k+16], x[k+17]) pairs of the block by the fixed pi/8 multiples (cPI1_8, cPI2_8, cPI3_8), adding the upper half into the lower, then finishes both 16-point halves through mdct_butterfly_16
// Vendor-proof: libvorbis-1.0.1(lib/mdct.c) @mdct_butterfly_32@4 -- 475 bytes verified against Fable.exe 0x00C9C000
// Leaf: _mdct_butterfly_32
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9C000, 475 bytes. libvorbis 1.0.1 lib/mdct.c `STIN void mdct_butterfly_32(DATA_TYPE *x)`,
//   kept out of line with a private register convention (x in eax, plain `ret`; the second half is a tail jump
//   `mov eax,edx; jmp mdct_butterfly_16`). Sole caller mdct_butterflies 0x00C9C400 (landed; the `for(j=0;j<points;j+=32)` loop).
//   Callee: mdct_butterfly_16 0x00C9BF30 (call at 0x00C9C1CF, tail jump at 0x00C9C1D6).
// Identity (two sources): (1) the body is mdct_butterfly_32 verbatim -- the x[30]/x[14] ... x[0]/x[16] pair order, the three
//   constants cPI2_8 0x012BF328 (.7071), cPI1_8 0x012BF324 (.9239) and cPI3_8 0x012BF320 (.3827) exactly where mdct.c uses them,
//   the two pure rotations (x[6]=r1; x[7]=r0 and the plain-swap pair) and the two mdct_butterfly_16 calls; (2) mdct.c file order:
//   mdct_init 0x00C9BCD0, mdct_butterfly_8 0x00C9BEB0, mdct_butterfly_16 0x00C9BF30, mdct_butterfly_32 0x00C9C000,
//   mdct_butterfly_first 0x00C9C1E0, mdct_butterfly_generic 0x00C9C2F0, mdct_butterflies 0x00C9C400 (all landed with these names).
//   The catalog name `mdct_butterfly_32` is already the Xiph one.
// Option S thin row (owner ruling 2026-11-24) of 0x00C9C620: both functions belong to libvorbis 1.0.1, lib/mdct.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c9/libvorbis_mdctbackward_00c9c620.cpp"
