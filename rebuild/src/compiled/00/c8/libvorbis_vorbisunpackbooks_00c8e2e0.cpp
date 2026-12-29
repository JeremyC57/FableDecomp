// libvorbis::_vorbis_unpack_books(vorbis_info* vi, oggpack_buffer* opb) -- info.c: read the third (setup) header packet body -- books (each static codebook calloc'd and unpacked), the unused time-domain placeholders (type must be < VI_TIMEB), then the floors, residues and maps (type read as 16 bits, bounds-checked, then the backend's unpack), the modes (blockflag / windowtype / transformtype / mapping, range-checked) and the framing bit; OV_EFAULT without a codec setup, OV_EBADHEADER (after vorbis_info_clear) on any failure
// Vendor-proof: libvorbis-1.0.1(lib/info.c) @_vorbis_unpack_books@8 -- 663 bytes verified against Fable.exe 0x00C8E2E0
// Leaf: @_vorbis_unpack_books@8
// Flags: /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8E2E0, 663 bytes: libvorbis 1.0.1 lib/info.c `static int _vorbis_unpack_books(vorbis_info *vi,
//   oggpack_buffer *opb)` kept out of line with a private convention (vi in eax, opb pushed, callee-pop `ret 4`). Sole caller
//   vorbis_synthesis_headerin 0x00C8E580 (packtype 5 arm, landed libvorbis_vorbissynthesisheaderin_00c8e580.cpp, which already
//   carries this body as its same-TU static and binds `@_vorbis_unpack_books@8` here).
// Identity (two sources): (1) the body is info.c _vorbis_unpack_books verbatim -- oggpack_read(opb,8)+1 books each calloc'd (0x34 bytes =
//   sizeof(static_codebook)) and fed to vorbis_staticbook_unpack 0x00C95EE0, the 6/16-bit time loop against VI_TIMEB (1), the
//   floor/residue/map loops indexing _floor_P 0x013A3DC8 / _residue_P 0x013A3DD0 / _mapping_P 0x013A3DDC and calling slot 1 (unpack),
//   the mode loop (1/16/16/8 bits, VI_WINDOWB = 1, mapping < maps), the final 1-bit check and vorbis_info_clear 0x00C8DFB0 on
//   err_out; (2) info.c file order: _vorbis_unpack_info 0x00C8E120, _vorbis_unpack_comment 0x00C8E200, _vorbis_unpack_books
//   0x00C8E2E0, vorbis_synthesis_headerin 0x00C8E580 (its callees in order).
// TU: a file static of info.c, compiled with its caller 0x00C8E580, whose source is included below with no code of its own (Option S), so
//   vorbis_synthesis_headerin has one definition. Callees: oggpack_read 0x00C915A0, calloc [0x01440058], vorbis_staticbook_unpack
//   0x00C95EE0, vorbis_info_clear 0x00C8DFB0.
#include "../src/compiled/00/c8/libvorbis_vorbissynthesisheaderin_00c8e580.cpp"
