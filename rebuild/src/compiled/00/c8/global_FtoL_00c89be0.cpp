// vorbis_ftoi(double f) -- libvorbis os.h float-to-int rounding helper (current FPU rounding mode), the vorbisfile.c TU's file-static copy (__stdcall, ret 8)
// Leaf: _vorbis_ftoi@8
// Flags: /O2 /Oy /W3 /GS
// Retail-asm: 0x00C89BE1 `fld qword ptr [esp+8]` + 0x00C89BE5 `fistp dword ptr [esp]` (4-byte slot, no _ftol2 call): os.h vorbis_ftoi,
//   run here by the owner TU's VORBIS_FTOI (the shared libvorbis/vorbis_ftoi.h helper: byte-matching path + FABLE_PORTABLE twin). No asm in this row.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C89BE0, the vorbisfile.c TU's copy of os.h's static vorbis_ftoi, just before _get_data 0x00C89C10 (libvorbis 1.0.1 source; ov_read 0x00C8BB20 calls it).
// TU (Option S, owner 0x00C8BB20; NF506 F3 form, NF510 / R509-1): the owner row's translation unit defines this function as os.h does, a
//   file static (`static __declspec(noinline) __stdcall vorbis_ftoi` inside its extern "C" block, body through libvorbis/vorbis_ftoi.h),
//   and its ov_read calls bind it (reloc_bindings _vorbis_ftoi@8 -> 0x00C89BE0, witness 0x00C8BB20). Retail has the one copy in that TU,
//   so this row is a thin member that includes the owner below with no code of its own. The external `_vorbis_ftoi@8` stays lsp.c's
//   (0x00CA3B10, bound by the three lookup rows; R509-1).
// Name: libvorbis 1.0.1 lib/os.h `static __inline int vorbis_ftoi(double f)` (vendor source; no PDB set lists file statics), as the
//   landed lsp.c copy 0x00CA3B10. Was the made-up _FtoL@8 (Leaf: FtoL).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"
