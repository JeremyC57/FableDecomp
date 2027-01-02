// libvorbis::mdct_butterfly_16(DATA_TYPE* x) -- mdct.c: the 16-point MDCT butterfly stage -- four (x[k], x[k+1]) / (x[k+8], x[k+9]) pair rotations (two by cPI2_8 = sqrt(1/2), two plain), adding the upper half into the lower, then both 8-point halves through mdct_butterfly_8
// Vendor-proof: libvorbis-1.0.1(lib/mdct.c) @mdct_butterfly_16@4 -- 199 bytes verified against Fable.exe 0x00C9BF30
// Leaf: _mdct_butterfly_16
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9BF30, 199 bytes: libvorbis I 20030909 lib/mdct.c `STIN void mdct_butterfly_16(DATA_TYPE *x)` kept
//   out of line with x arriving in eax (a private LTCG convention); it calls mdct_butterfly_8 0x00C9BEB0 at 0x00C9BFEB and tail-jumps to it
//   for x+16 at 0x00C9BFF2. Callers: mdct_butterfly_32 0x00C9C000 (both tail sites, landed chunk 866).
// Identity (two sources): (1) the body is mdct.c's mdct_butterfly_16 verbatim -- pair 0 and pair 2 multiply by cPI2_8 (pool 0x012BF320 =
//   0.70710678f), pairs 1 and 3 are plain copies, then the two butterfly_8 calls; (2) the landed mdct_butterfly_8 TU (0x00C9BEB0) already
//   carries this function as its same-TU caller at this address, and landed mdct_butterfly_32 binds both of its tail calls here. The
//   manifest label `C3DBoundingBox::InitialiseFromSphere` at this address is a propagated error (libpk has no C3DBoundingBox).
// Option S thin row (owner ruling 2026-11-24) of 0x00C9C620: both functions belong to libvorbis 1.0.1, lib/mdct.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c9/libvorbis_mdctbackward_00c9c620.cpp"
