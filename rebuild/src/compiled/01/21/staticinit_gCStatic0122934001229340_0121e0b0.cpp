// `dynamic initializer for 'DEFAULT_CAMERA_MODE_DEF'' -- the static (0x013BA8D8) has nothing to construct at run time; registers its exit destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121E0B0, 12 bytes: `push 0x01229340 ; call _atexit ; pop ecx ; ret`.
// Name: Ego_r.pdb game_camera_manager.obj and FableWin.pdb have `dynamic initializer for 'DEFAULT_CAMERA_MODE_DEF''; the landed exit destructor 0x01229340 names the same static (kit E4_STATICS_1; was g_CStatic_01229340_01229340).
// Shape: the variable is defined in the row of its exit destructor; the compiler writes both functions from that definition.
#include "../src/compiled/01/22/StaticDestruction_DestroyDEFAULTCAMERAMODEDEF_01229340.cpp"
