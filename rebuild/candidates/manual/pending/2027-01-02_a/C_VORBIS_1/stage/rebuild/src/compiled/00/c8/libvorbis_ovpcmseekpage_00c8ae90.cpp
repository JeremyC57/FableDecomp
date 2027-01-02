// libvorbis::ov_pcm_seek_page(OggVorbis_File* vf, ogg_int64_t pos) -- vorbisfile: page-granular seek to the last granule-marked page at or before a PCM position (link search, then HB's interpolating bisection over the link's byte range), restarting or reinitialising the decoder for that link
// Leaf: @ov_pcm_seek_page@12
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8AE90, 1530 bytes, LTCG __fastcall (vf in ecx, pos on the stack, `ret 8`); no array
//   local, so no cookie even under /GS.
// Identity (two sources): (1) bound `@ov_pcm_seek_page@12` already (the landed ov_time_seek_page 0x00C8B880 ends in a call
//   here; ov_pcm_seek 0x00C8B490 calls it first; _ov_64_seek_lap's wrapper ov_pcm_seek_page_lap 0x00C8C710 passes its
//   address); (2) the body: CHUNKSIZE 8500 (0x2134), the 44100 (0xAC44) early-out, __allmul/__alldiv for the bisection guess
//   `(target-begintime)*(end-begin)/(endtime-begintime)-CHUNKSIZE`, OV_EOF -2, OV_EBADPACKET -136 (0xFFFFFF78), OV_EFAULT,
//   the packetpeek / _get_prev_page / ogg_page_continued loop that falls back to ov_raw_seek -- vorbisfile.c ov_pcm_seek_page
//   verbatim ("new search algorithm by HB (Nicholas Vinen)"). Catalog label "CreatureHitNotification_StateProcess" is junk.
// Library: libvorbis 1.0.1 ("Xiph.Org libVorbis I 20030909" @ 0x012BF240) lib/vorbisfile.c as statically linked into libpk
//   (libpk's private fork: no ov_callbacks, reads through PKCBufferedReader, sizeof(OggVorbis_File) 0x2C0). No PDB/RTTI: the
//   name is the Xiph API name. The body is the 1.0.1 vorbisfile.c text verbatim (gitlab.xiph.org xiph/vorbis tag v1.0.1).
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"
