// libvorbis::ov_read_float(OggVorbis_File* vf, float*** pcm_channels, int length, int* bitstream) -- vorbisfile.c: hand the caller the decoder's own float PCM channel pointers: OV_EINVAL before the file is open; loop pulling decoded samples (vorbis_synthesis_pcmout) and fetching packets (_fetch_and_process_packet: 0 at end of stream, errors passed through) until some are available, then clamp to `length`, consume them (vorbis_synthesis_read), advance pcm_offset, report the current link and return the sample count
// Leaf: @ov_read_float@16
// Retail-asm: 0x00C89BE1 `fld qword ptr [esp+8]` + 0x00C89BE5 `fistp dword ptr [esp]` -- os.h vorbis_ftoi; this vorbisfile.c TU (shared with ov_read 0x00C8BB20) defines its body through VORBIS_FTOI; VC7.1 C++ `(long)f` calls _ftol2 and /QIfist emits `fistp qword`, so the bare dword fistp is the original's inline asm.
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8BEE0, 172 bytes, LTCG `extern "C" __fastcall` (vf in ecx, pcm_channels in edx, length and
//   bitstream on the stack, `ret 8`). Callees: vorbis_synthesis_pcmout 0x00C908E0, _fetch_and_process_packet 0x00C8A540 (vf in eax),
//   vorbis_synthesis_read 0x00C90930. Uncatalogued start inside the 1132-byte extent of ov_read 0x00C8BB20 (see that row); no game
//   caller (libpk reads 16-bit PCM through ov_read).
// Identity (two sources): (1) the body is Xiph libvorbis 1.0.1 lib/vorbisfile.c ov_read_float verbatim (INITSET test, pcmout, the
//   pcm_channels / length / bitstream handling, OV_EOF -> 0); (2) vorbisfile.c file order: ov_read 0x00C8BB20, ov_read_float
//   0x00C8BEE0, _ov_splice 0x00C8BF90 (landed).
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"
