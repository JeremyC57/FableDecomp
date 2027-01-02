// libvorbis::ov_raw_seek(OggVorbis_File* vf, ogg_int64_t pos) -- vorbisfile: seek to a raw (compressed) byte offset, then scan packets with a scratch stream state to re-derive the PCM cursor (pcm_offset), crossing into the next link only when needed; OV_EINVAL / OV_ENOSEEK / OV_EBADLINK on failure
// Leaf: @ov_raw_seek@12
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8AB70, 800 bytes, LTCG __fastcall (vf in ecx, pos on the stack, `ret 8`), /GS cookie
//   (__security_cookie 0x0139C8A8) for the 0x168-byte ogg_stream_state work_os local (it holds header[282]).
// Identity (two sources): (1) bound `@ov_raw_seek@12` already (the landed _open_seekable2 0x00C8C8C0 ends `return
//   ov_raw_seek(vf,0)` with a call here, and ov_pcm_seek_page 0x00C8AE90 tail-returns `ov_raw_seek(vf,result)` at 0x00C8B398);
//   (2) the body: -131 / -138 / -137 (OV_EINVAL / OV_ENOSEEK / OV_EBADLINK), pcm_offset=-1, reset_serialno + restart +
//   _seek_helper, ogg_stream_init/ogg_stream_reset on a local stream, the packetout / vorbis_packet_blocksize / eosflag scan,
//   two ogg_stream_pagein calls and ogg_page_eos, bittrack/samptrack = 0.0 -- vorbisfile.c ov_raw_seek verbatim, the next
//   function after ov_time_total 0x00C8AAF0 in file order. Catalog label "CreatureHitNotification_Process" is propagated junk.
// Library: libvorbis 1.0.1 ("Xiph.Org libVorbis I 20030909" @ 0x012BF240) lib/vorbisfile.c as statically linked into libpk
//   (libpk's private fork: no ov_callbacks, reads through PKCBufferedReader, sizeof(OggVorbis_File) 0x2C0). No PDB/RTTI: the
//   name is the Xiph API name. The body is the 1.0.1 vorbisfile.c text verbatim (gitlab.xiph.org xiph/vorbis tag v1.0.1).
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"
