// libvorbis::_vp_tonemask(vorbis_look_psy* p, float* logfft, float* logmask, float global_specmax, float local_specmax) -- libvorbis psy.c: build the tone mask: seed a total_octave_lines work vector (alloca) with NEGINF, floor the ATH at local_specmax + ath_adjatt (not below ath_maxatt) into logmask, then seed_loop and max_seeds
// Leaf: @_vp_tonemask@20
// Option S thin row (owner ruling 2026-11-24) of 0x00C92CA0: libvorbis 1.0.1, lib/psy.c, has seed_curve, seed_loop, seed_chase, max_seeds and _vp_tonemask one after the other, as Fable.exe does. That unit holds all five,
//   each equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c9/libvorbis_seedcurve_00c92ca0.cpp"
