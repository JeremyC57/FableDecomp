// libvorbis::vorbis_invsq2explook(int a) -- Xiph lookup.c: 2^(-a/2) from the INVSQ2EXP table (a from -32 to 32)
// Leaf: @vorbis_invsq2explook@4
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CA3EF0, 8 bytes, __fastcall (a in ecx), plain ret, float in st0.
// Identity: `fld dword [ecx*4+0x013AC570]`: the table starts at 0x013AC4F0 with 65536.0, 46340.95, 32768.0 ... and
//   holds 1.0 at 0x013AC570 = INVSQ2EXP_LOOKUP[a - INVSQ2EXP_LOOKUP_MIN] with MIN = -32 (the -(-32)*4 = 0x80 offset is
//   folded into the displacement); its caller 0x00CA46A4 is lsp.c's vorbis_lsp_to_curve (lsp.c includes lookup.c under
//   FLOAT_LOOKUP). Label correction: the catalog's "CMemoryAllocator::IsAllocatorFixedSize" is propagated.
// TU (Option S, owner 0x00CA4570; NF511, F509-2 / R509-1 route a): libvorbis lsp.c #includes os.h and lookup.c (FLOAT_LOOKUP),
//   so vorbis_ftoi 0x00CA3B10, the lookup.c bodies 0x00CA3E50 / 0x00CA3EA0 / 0x00CA3EF0 / 0x00CA3F00 and vorbis_lsp_to_curve
//   0x00CA4570 are one retail translation unit. The owner row defines vorbis_invsq2explook (extern "C" __fastcall, `__declspec(noinline)`, the HEAD text of this row),
//   in retail address order; this row is a thin member that includes the owner below with no code of its own.
#include "../src/compiled/00/ca/libvorbis_vorbislsptocurve_00ca4570.cpp"
