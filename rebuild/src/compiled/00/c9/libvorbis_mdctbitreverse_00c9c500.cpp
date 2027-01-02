// libvorbis::mdct_bitreverse(mdct_lookup* init, float* x) -- libvorbis 1.0.1 mdct.c mdct_bitreverse: the bit-reversal pass of the MDCT, pairing bit-reversed elements of the upper half, rotating by the trig table and writing the outputs from both ends of x
// Vendor-proof: libvorbis-1.0.1(lib/mdct.c) @mdct_bitreverse@8 -- 282 bytes verified against Fable.exe 0x00C9C500
// Leaf: _mdct_bitreverse
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9C500, 282 bytes. libvorbis 1.0.1 lib/mdct.c inside libpk's Xiph decoder
// ("Xiph.Org libVorbis I 20030909"); no PDB/RTTI, so the name is the libvorbis one. It follows the landed
// mdct_butterfly_generic 0x00C9C2F0 / mdct_butterflies 0x00C9C400 and mdct_clear 0x00C9C4C0 in source order.
// Callers: mdct_backward (call at 0x00C9C71E, right after its mdct_butterflies call) and mdct_forward (call at 0x00C9C9F9),
// both passing init in eax and x in edx: VC7.1's private register convention for a STIN (static) helper with a same-TU
// caller (chunk 585 rule). Identity: n>>1 offsets into x, the bitrev table (+0xC) read four at a time, T = trig + n, the
// HALVE (x * .5f, the float literal at 0x0122F59C) of the sums and differences, the w0[0..3] / w1[0..3] stores and
// `while (w0 < w1)`: mdct_bitreverse verbatim. The same-TU caller is the head of 1.0.1 mdct_backward's call sequence.
// Option S thin row (owner ruling 2026-11-24) of 0x00C9C620: both functions belong to libvorbis 1.0.1, lib/mdct.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c9/libvorbis_mdctbackward_00c9c620.cpp"
