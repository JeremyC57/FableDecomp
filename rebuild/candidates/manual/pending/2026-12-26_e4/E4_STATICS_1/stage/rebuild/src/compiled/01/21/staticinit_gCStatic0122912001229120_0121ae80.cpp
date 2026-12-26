// `dynamic initializer for 'CAnimationEntry::RegisteredComponentsByType'' -- the static (0x013B8C28) has nothing to construct at run time; registers its exit destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121AE80, 12 bytes: `push 0x01229120 ; call _atexit ; pop ecx ; ret`.
// Name: Ego_r.pdb animation_set.obj and FableWin.pdb have `dynamic initializer for 'CAnimationEntry::RegisteredComponentsByType''; the landed exit destructor 0x01229120 names the same static (kit E4_STATICS_1; was g_CStatic_01229120_01229120).
// Shape: the variable is defined in the row of its exit destructor; the compiler writes both functions from that definition.
#include "../src/compiled/01/22/global_E2_01229120.cpp"
