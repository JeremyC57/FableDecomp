// libvorbis::ov_pcm_seek(OggVorbis_File* vf, ogg_int64_t pos) -- vorbisfile: sample-exact seek: ov_pcm_seek_page, then skip (track-only) packets until the lapping window covers pos, then decode and discard samples up to pos
// Leaf: @ov_pcm_seek@12
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8B490, 736 bytes, LTCG __fastcall (vf in ecx, pos on the stack, `ret 8`).
// Identity (two sources): (1) bound `@ov_pcm_seek@12` already (the landed ov_time_seek 0x00C8B770 tail-calls it, and the
//   ov_pcm_seek_lap wrapper 0x00C8C6F0 passes its address to _ov_64_seek_lap); (2) the call sequence ov_pcm_seek_page,
//   _make_decode_ready, ogg_stream_packetpeek, vorbis_packet_blocksize, vorbis_info_blocksize(vf->vi,1),
//   vorbis_synthesis_trackonly, vorbis_synthesis_blockin, _get_next_page / ogg_page_serialno / _decode_clear, then the
//   pcmout / vorbis_synthesis_read / _fetch_and_process_packet(vf,NULL,1,1) / ov_pcm_total(vf,-1) discard loop --
//   vorbisfile.c ov_pcm_seek verbatim. Catalog label "Subsystem_LoadWorldMapAndNotifications" is junk.
// Library: libvorbis 1.0.1 ("Xiph.Org libVorbis I 20030909" @ 0x012BF240) lib/vorbisfile.c as statically linked into libpk
//   (libpk's private fork: no ov_callbacks, reads through PKCBufferedReader, sizeof(OggVorbis_File) 0x2C0). No PDB/RTTI: the
//   name is the Xiph API name. The body is the 1.0.1 vorbisfile.c text verbatim (gitlab.xiph.org xiph/vorbis tag v1.0.1).
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"
