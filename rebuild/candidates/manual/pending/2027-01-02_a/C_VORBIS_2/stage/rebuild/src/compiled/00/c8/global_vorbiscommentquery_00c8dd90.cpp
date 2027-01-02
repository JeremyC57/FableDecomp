// vorbis_comment_query(vorbis_comment* vc, char* tag, int count) -- libvorbis info.c: the count-th comment value whose name matches tag (case-insensitive "TAG=" prefix), or NULL
// Vendor-proof: libvorbis-1.0.1(lib/info.c) @vorbis_comment_query@12 -- 185 bytes verified against Fable.exe 0x00C8DD90
// Leaf: @vorbis_comment_query@12
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8DD90, 185 bytes.
// Retail TU: libpk's statically linked Xiph libvorbis I 20030909 lib/info.c. tagcompare is the file's static; VC7.1 gives it a
//   private convention (s1 in ecx, s2 in eax, n on the stack, `ret 4`) when it is written inside
//   `extern "C" { static __declspec(noinline) __stdcall }` next to its real callers vorbis_comment_query (0x00C8DD90) and
//   vorbis_comment_query_count (0x00C8DE50), both LTCG-API `extern "C" __fastcall`. Parked earlier as "LTCG custom register
//   arguments"; the same-TU static lever (retry1, chunks 585/587/593) matches all three rows from this one TU.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8DD30: both functions belong to libvorbis 1.0.1, lib/info.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c8/global_tagcompare_00c8dd30.cpp"
