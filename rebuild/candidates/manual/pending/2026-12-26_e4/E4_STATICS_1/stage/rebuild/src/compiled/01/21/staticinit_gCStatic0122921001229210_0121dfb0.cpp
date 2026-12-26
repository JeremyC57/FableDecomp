// `dynamic initializer for 'CPhysicalPrimitiveInit::RegisteredPrimitives'' -- the static (0x013BA888) has nothing to construct at run time; registers its exit destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121DFB0, 12 bytes: `push 0x01229210 ; call _atexit ; pop ecx ; ret`.
// Name: Ego_r.pdb tc_hit_locations_def.obj and FableWin.pdb have `dynamic initializer for 'CPhysicalPrimitiveInit::RegisteredPrimitives''; the landed exit destructor 0x01229210 names the same static (kit E4_STATICS_1; was g_CStatic_01229210_01229210).
// Shape: the variable is defined in the row of its exit destructor; the compiler writes both functions from that definition.
#include "../src/compiled/01/22/global_E2_01229210.cpp"
