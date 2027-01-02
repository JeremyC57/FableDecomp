// libvorbis::max_seeds(vorbis_look_psy* p, float* seed, float* flr) -- libvorbis psy.c static: chase the tone seeds (seed_chase), then lower each floor bin to the minimum seed of its octave span (not above tone_abs_limit), finishing with the last seed
// Leaf: _max_seeds@12
// Option S thin row (owner ruling 2026-11-24) of 0x00C92CA0: libvorbis 1.0.1, lib/psy.c, has seed_curve, seed_loop, seed_chase, max_seeds and _vp_tonemask one after the other, as Fable.exe does. That unit holds all five,
//   each equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c9/libvorbis_seedcurve_00c92ca0.cpp"
