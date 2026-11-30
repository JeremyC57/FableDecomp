// libvorbis::vorbis_fromdBlook(float a) -- libvorbis lookup.c (compiled into lsp.c): table lookup of 10^(a/20) over -140dB..0dB (1.f above 0dB, 0.f below the table)
// Leaf: @vorbis_fromdBlook@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA3F00, 81 bytes (+15 int3). libvorbis lib/lookup.c, #included by lsp.c under
//   FLOAT_LOOKUP (libpk's statically linked Xiph libvorbis, "Xiph.Org libVorbis I 20030909"); `__fastcall` with the float on
//   the stack (`ret 4`), called by vorbis_lsp_to_curve 0x00CA46C7.
// Callee: vorbis_ftoi 0x00CA3B10 (os.h inline-asm rounding helper; landed as `extern "C" long __stdcall vorbis_ftoi(double)`).
// Label: manifest "Math_InterpolatePowerLookup" is a descriptive placeholder; the real name is the libvorbis vorbis_fromdBlook.
// TU (Option S, owner 0x00CA4570; NF511, F509-2 / R509-1 route a): libvorbis lsp.c #includes os.h and lookup.c (FLOAT_LOOKUP),
//   so vorbis_ftoi 0x00CA3B10, the lookup.c bodies 0x00CA3E50 / 0x00CA3EA0 / 0x00CA3EF0 / 0x00CA3F00 and vorbis_lsp_to_curve
//   0x00CA4570 are one retail translation unit. The owner row defines vorbis_fromdBlook (extern "C" __fastcall, `__declspec(noinline)`, the HEAD text of this row),
//   in retail address order; this row is a thin member that includes the owner below with no code of its own.
#include "../src/compiled/00/ca/libvorbis_vorbislsptocurve_00ca4570.cpp"
