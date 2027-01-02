// libvorbis::floor1_inverse2(vorbis_block* vb, vorbis_look_floor* in, void* memo, float* out) -- libvorbis floor1.c: render the decoded floor-1 curve into the residue vector (piecewise lines between the used posts through FLOOR1_fromdB_LOOKUP, then the last level to the end of the half block); with no curve (memo null) clear the half block and return 0
// Leaf: @floor1_inverse2@16
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA3420, 347 bytes, `__fastcall` (vb in ecx, look in edx, memo / out on the stack,
//   `ret 8`). libpk's statically linked Xiph libvorbis ("Xiph.Org libVorbis I 20030909", 1.0.1), lib/floor1.c, reached
//   only through floor1_exportbundle's inverse2 slot (no direct caller).
// Identity (proven): the 1.0.1 body verbatim against the binary: vb->vd (+0x40) ->vi (+4) ->codec_setup (+0x1C)
//   ->blocksizes[vb->W (+0x1C)] / 2; look->vi +0x510, look->posts +0x504, &look->forward_index[1] = look + 0x108,
//   info->mult +0x340, info->postlist +0x344; the `& 0x7fff` used-post test; FLOOR1_fromdB_LOOKUP at 0x013ABE28 (256
//   floats from 1.0649863e-07 to 1.0 at 0x013AC224); the memo-null arm is `rep stosd` over n dwords. Manifest label
//   "Geometry_ScaleVertexArray" is wrong.
// Option S thin row (owner ruling 2026-11-24) of 0x00CA1E80: both functions belong to libvorbis 1.0.1, lib/floor1.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /Gr).
#include "../src/compiled/00/ca/libvorbis_renderline_00ca1e80.cpp"
