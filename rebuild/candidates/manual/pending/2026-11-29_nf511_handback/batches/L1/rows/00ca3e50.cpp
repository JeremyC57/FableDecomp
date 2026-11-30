// libvorbis::vorbis_coslook(float a) -- libvorbis lookup.c (compiled into lsp.c): table-interpolated cos(a) over 0..PI (COS_LOOKUP_SZ 128)
// Leaf: @vorbis_coslook@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA3E50, 71 bytes (+9 int3). libvorbis lib/lookup.c, #included by lsp.c under
//   FLOAT_LOOKUP (libpk's statically linked Xiph libvorbis, "Xiph.Org libVorbis I 20030909"); `__fastcall` with the float on
//   the stack (`ret 4`), called by vorbis_lsp_to_curve 0x00CA45A0 / 0x00CA4603.
// Callee: vorbis_ftoi 0x00CA3B10 (os.h, the inline-asm `fistp` rounding helper kept out of line; landed as
//   `extern "C" long __stdcall vorbis_ftoi(double)`, callee-pops its 8-byte double).
// Label: manifest "Math_InterpolateFloatTableLookup" is a descriptive placeholder; the real name is the libvorbis vorbis_coslook.
// TU (Option S, owner 0x00CA4570; NF511, F509-2 / R509-1 route a): libvorbis lsp.c #includes os.h and lookup.c (FLOAT_LOOKUP),
//   so vorbis_ftoi 0x00CA3B10, the lookup.c bodies 0x00CA3E50 / 0x00CA3EA0 / 0x00CA3EF0 / 0x00CA3F00 and vorbis_lsp_to_curve
//   0x00CA4570 are one retail translation unit. The owner row defines vorbis_coslook (extern "C" __fastcall, `__declspec(noinline)`, the HEAD text of this row),
//   in retail address order; this row is a thin member that includes the owner below with no code of its own.
#include "../src/compiled/00/ca/libvorbis_vorbislsptocurve_00ca4570.cpp"
