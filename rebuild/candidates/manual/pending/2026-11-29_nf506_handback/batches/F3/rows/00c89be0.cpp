// vorbis_ftoi(double f) -- libvorbis os.h float-to-int rounding helper (current FPU rounding mode), the vorbisfile.c TU's file-static copy (__stdcall, ret 8)
// Leaf: _vorbis_ftoi@8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C89BE0, the vorbisfile.c TU's copy of os.h's static vorbis_ftoi, just before _get_data 0x00C89C10 (libvorbis 1.0.1 source; ov_read 0x00C8BB20 calls it).
// TU (Option S, owner 0x00C8BB20; NF506 witness-pass follow-up, R496-1 / R505-4 form): the owner row's translation unit already
//   defines this function (extern "C" __declspec(noinline) __stdcall vorbis_ftoi through libvorbis/vorbis_ftoi.h) and its ov_read
//   call binds it (reloc_bindings _vorbis_ftoi@8 -> 0x00C89BE0, witness 0x00C8BB20); a second definition under the same name in this
//   row's own TU would be a link duplicate, so this row is a thin member that includes the owner below with no code of its own.
// Name: libvorbis 1.0.1 lib/os.h `static __inline int vorbis_ftoi(double f)` (vendor source; no PDB set lists file statics), as the
//   landed lsp.c copy 0x00CA3B10. Was the made-up _FtoL@8 (Leaf: FtoL).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"
