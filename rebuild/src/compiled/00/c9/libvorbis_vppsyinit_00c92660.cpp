// libvorbis::_vp_psy_init(vorbis_look_psy* p, vorbis_info_psy* vi, vorbis_info_psy_global* gi, int n, long rate) -- psy.c: set up the psychoacoustic lookup for one blocksize: octave line geometry (shiftoc from the eighth-octave line count, firstoc / total_octave_lines), the per-bin ATH (+100 dB, interpolated across the 88-entry table), the bark window table (lo:hi bin pairs from the noise window widths), the octave index of every bin, the tone curves (setup_tone_curves) and the three interpolated noise-offset curves
// Leaf: @_vp_psy_init@20
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C92660, 1412 bytes, LTCG `extern "C" __fastcall` (p in ecx, vi in edx, gi / n / rate on the stack,
//   `ret 0Ch`). Callees: setup_tone_curves 0x00C91AB0 (psy.c static, curveatt_dB in ecx), malloc [0x01440158] cached in ebp
//   (_ogg_malloc), floor [0x01440100] (rint), __ftol2 0x00BFEA70; log / exp / atan are the x87 intrinsics (fyl2x, f2xm1, fpatan).
//   Data: ATH 0x0139DE60 (ATH[i] / ATH[i+1] at 0x0139DE60 / 0x0139DE64), doubles 2.0 0x01244480 (log(2.f)), .5 0x012316F0.
//   Callers: _vds_shared_init 0x00C8F200 (landed, per psy_param block: `_vp_psy_init(b->psy+i, ci->psy_param[i], &ci->psy_g_param,
//   ci->blocksizes[...]/2, vi->rate)`).
// Identity (two sources): (1) the body is psy.c _vp_psy_init verbatim -- memset(p,0,0x30), shiftoc = rint(log(lines*8)/log(2))-1,
//   the toOC(.25f*rate*.5/n) firstoc / maxoc pair, the ATH endpos interpolation, the toBARK lo/hi window walk packing (lo-1)<<16 |
//   (hi-1), the octave table, setup_tone_curves, and the P_NOISECURVES noiseoff interpolation by halfoc; (2) the landed
//   _vds_shared_init binds `@_vp_psy_init@20` here, and psy.c file order places it right after setup_tone_curves 0x00C91AB0 and before
//   _vp_psy_clear 0x00C92BF0 (landed). The catalog name "AudioSystem_ProcessSources" is a guess.
// Original libvorbis psy.c / psy.h / scales.h (libvorbis 1.0.1, unmodified function bodies); BSD-style terms in reference COPYING.
// Option S thin row (owner ruling 2026-11-24) of 0x00C91AB0: both functions belong to libvorbis 1.0.1, lib/psy.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /Gr).
#include "../src/compiled/00/c9/libvorbis_setuptonecurves_00c91ab0.cpp"
