// libvorbis::mdct_forward(mdct_lookup* init, float* in, float* out) -- mdct.c: forward MDCT (window + rotate + step 1 into an alloca'd n-float work buffer, butterflies, bit-reverse, then rotate and scale by init->scale into out)
// Vendor-proof: libvorbis-1.0.1(lib/mdct.c) @mdct_forward@12 -- 712 bytes verified against Fable.exe 0x00C9C870
// Leaf: @mdct_forward@12
// Option S thin row (owner ruling 2026-11-24) of 0x00C9C620: libvorbis 1.0.1, lib/mdct.c, has mdct_forward right after mdct_backward, as Fable.exe does. That unit holds both,
//   each equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c9/libvorbis_mdctbackward_00c9c620.cpp"
