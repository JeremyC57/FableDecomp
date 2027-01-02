// libvorbis::icount(unsigned int v) -- libvorbis res0.c: population count (number of set bits) of a residue cascade mask
// Vendor-proof: libvorbis-1.0.1(lib/res0.c) @icount@4 -- 20 bytes verified against Fable.exe 0x00C9FE80
// Leaf: @icount@4
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9FE80, 20 bytes (+12 int3). libvorbis lib/res0.c static helper (libpk's statically
//   linked Xiph libvorbis, "Xiph.Org libVorbis I 20030909"); v arrives in ecx, plain `ret` = the LTCG/`/Gr` `__fastcall`
//   shape of the library's register-argument functions (agent446: API functions are `extern "C" __fastcall`).
// Callers: res0_pack 0x00C9FF39 / res0_unpack 0x00CA0047 (the cascade popcount `acc+=icount(info->secondstages[j])`).
// Label: manifest "Util_PopCount" is a descriptive placeholder; the real name is the res0.c static `icount`.
// Option S thin row (owner ruling 2026-11-24) of 0x00C9FF80: both functions belong to libvorbis 1.0.1, lib/res0.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /Gr).
#include "../src/compiled/00/c9/global_res0unpack_00c9ff80.cpp"
