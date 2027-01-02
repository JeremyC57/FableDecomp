// libvorbis::_ov_splice(float** pcm, float** lappcm, int n1, int n2, int ch1, int ch2, float* w1, float* w2) -- vorbisfile.c: cross-lap splice -- over the shorter of the two lap lengths (and its window), blend each shared channel of the new stream's lapping buffer pcm with the saved tail lappcm of the old one by the squared window (d*w^2 + s*(1-w^2)), and window the remaining channels of pcm up from zero
// Leaf: __ov_splice@32
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8BF90, 571 bytes. libvorbis vorbisfile.c `static void _ov_splice(...)` ("libVorbis I
//   20030909" CVS, the 1.0.1 text), kept out of line with a private register convention (n1 in ecx, w1 in edx, n2 in eax, the
//   other five arguments pushed, `ret 14h`). Callers: ov_crosslap 0x00C8C3E0 (landed; call at 0x00C8C552) and _ov_64_seek_lap
//   0x00C8C580 (call at 0x00C8C6B9).
// Identity (two sources): (1) the body is _ov_splice verbatim -- `if(n1>n2){n=n2;w=w2;}`, the `j<ch1 && j<ch2` splice loop with
//   `wd=w[i]*w[i]; ws=1.-wd; d[i]=d[i]*wd+s[i]*ws` (the double 1.0 at 0x01237F00, loops unrolled by four) and the `j<ch2`
//   window-from-zero loop `d[i]=d[i]*wd`; (2) vorbisfile.c file order: ov_read_float ... _ov_splice 0x00C8BF90, _ov_initset
//   0x00C8C1D0, _ov_initprime 0x00C8C200, _ov_getlap 0x00C8C240, ov_crosslap 0x00C8C3E0, _ov_64_seek_lap 0x00C8C580 (all landed
//   with these names). The catalog name `_ov_splice` is already the Xiph one.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"
