// libvorbis::seed_loop(vorbis_look_psy* p, const float*** curves, const float* f, const float* flr, float* seed, float specmax) -- seed the tone masking vector from each octave group's peak
// Leaf: _seed_loop@24
// Option S thin row (owner ruling 2026-11-24) of 0x00C92CA0: libvorbis 1.0.1, lib/psy.c, has seed_curve, seed_loop, seed_chase, max_seeds and _vp_tonemask one after the other, as Fable.exe does. That unit holds all five,
//   each equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c9/libvorbis_seedcurve_00c92ca0.cpp"
