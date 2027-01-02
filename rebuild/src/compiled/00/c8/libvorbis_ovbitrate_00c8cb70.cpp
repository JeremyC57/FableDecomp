// libvorbis::ov_bitrate(OggVorbis_File* vf, int i) -- vorbisfile.c: average bitrate of logical bitstream i -- OV_EINVAL before the file is open or past the last link; an unseekable file answers for link 0; i < 0 sums the byte lengths of every link and divides by the total playing time; a seekable link divides its own byte length by its time (rint = floor(x + .5)); an unseekable link reports the nominal bitrate, else the mean of upper and lower (or upper alone), else OV_FALSE
// Leaf: @ov_bitrate@8
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8CB70, 382 bytes, `__fastcall` (vf in ecx, i in edx), plain `ret`, returns long.
//   Callees: __allmul 0x00BFEB50 (the ogg_int64_t `*8`), ov_time_total 0x00C8AAF0 (`@ov_time_total@8`, landed), floor through
//   the IAT [0x01440100] (os.h rint), __ftol2 0x00BFEA70 (the long conversion, tail-jumped after each epilogue). Constants:
//   float .5 0x0122F59C (the float `br + .5f`), double .5 0x012316F0 (the double expression `+ .5f`).
// Identity (two sources): (1) the body is libvorbis 1.0.1 vorbisfile.c ov_bitrate -- OV_EINVAL (-131) on ready_state +0x58 <
//   OPENED and on i >= links +0x34, the `!seekable && i!=0 -> ov_bitrate(vf,0)` tail recursion VC7.1 turns into the
//   `xor esi,esi; jmp` loop, the i < 0 sum `bits += (offsets[i+1]-dataoffsets[i])*8` kept in a 64-bit frame slot and converted
//   through `fild qword` into the FLOAT `br` (hence the dword .5), the seekable link's double expression (qword .5), and the
//   nominal / (upper+lower)/2 / upper / OV_FALSE chain on vi[i] (0x20-byte vorbis_info); (2) vorbisfile.c file order:
//   ov_bitrate is the one ov_* entry between ov_test_callbacks 0x00C8CB20 and the landed ov_bitrate_instant 0x00C8A960 /
//   ov_raw_total 0x00C8AA00 / ov_time_total 0x00C8AAF0 family (the libpk LTCG link reordered vorbisfile.c's functions).
//   The catalog name "Audio_GetSamplePosition" is a descriptive guess.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"
