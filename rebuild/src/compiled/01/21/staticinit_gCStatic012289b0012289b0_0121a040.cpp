// `dynamic initializer for 'GForcedStaticMapUpdateList'' -- the static (0x013B8678) has nothing to construct at run time; registers its exit destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121A040, 12 bytes: `push 0x012289b0 ; call _atexit ; pop ecx ; ret`.
// Name: Ego_r.pdb command_line.obj and FableWin.pdb have `dynamic initializer for 'GForcedStaticMapUpdateList''; the landed exit destructor 0x012289B0 names the same static (kit E4_STATICS_1; was g_CStatic_012289b0_012289b0).
// Shape: the variable is defined in the row of its exit destructor; the compiler writes both functions from that definition.
#include "../src/compiled/01/22/global_E2_012289b0.cpp"
