// vorbis_ftoi(double f) -- libvorbis float-to-int rounding helper (os.h), current FPU rounding mode
// Leaf: _vorbis_ftoi@8
// Retail-asm: 0x00CA3B11 `fld qword ptr [esp+8]` + 0x00CA3B15 `fistp dword ptr [esp]` into a `push ecx` slot (run here by the owner TU's VORBIS_FTOI, the shared libvorbis/vorbis_ftoi.h helper): the libvorbis os.h MSVC branch of vorbis_ftoi is exactly this inline asm block; VC7.1 C++ `(long)f` calls _ftol2 and /QIfist emits `fistp qword` with an 8-byte slot, so the bare dword fistp is the original's inline asm.
// Retail 0x00CA3B10, 15 bytes, `ret 8` (__stdcall). Callers 0x00CA3E6D / 0x00CA3EC3 / 0x00CA3F16 (the lookup.c interpolators, same TU).
// TU (Option S, owner 0x00CA4570; NF511, F509-2 / R509-1 route a): libvorbis lsp.c #includes os.h and lookup.c (FLOAT_LOOKUP),
//   so vorbis_ftoi 0x00CA3B10, the lookup.c bodies 0x00CA3E50 / 0x00CA3EA0 / 0x00CA3EF0 / 0x00CA3F00 and vorbis_lsp_to_curve
//   0x00CA4570 are one retail translation unit. The owner row defines it as os.h does (external `_vorbis_ftoi@8`, extern "C" __stdcall, body through VORBIS_FTOI as
//   this row's HEAD text),
//   in retail address order; this row is a thin member that includes the owner below with no code of its own.
// Name: libvorbis 1.0.1 lib/os.h vorbis_ftoi (vendor source), as the vorbisfile copy 0x00C89BE0. Was Leaf `vorbis_ftoi` (short form).
#include "../src/compiled/00/ca/libvorbis_vorbislsptocurve_00ca4570.cpp"
