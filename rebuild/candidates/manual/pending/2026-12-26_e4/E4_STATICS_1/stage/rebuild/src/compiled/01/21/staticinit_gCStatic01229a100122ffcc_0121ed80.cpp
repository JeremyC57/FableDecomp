// `dynamic initializer for 'CTCCreatureModeManager::CModeBase::BaseFilter'' -- the static (0x01382438) has nothing to construct at run time; registers its exit destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121ED80, 12 bytes: `push 0x01229a10 ; call _atexit ; pop ecx ; ret`.
// Name: Ego_r.pdb tc_creature_mode_manager.obj and FableWin.pdb have `dynamic initializer for 'CTCCreatureModeManager::CModeBase::BaseFilter''; the landed exit destructor 0x01229A10 names the same static (kit E4_STATICS_1; was g_CStatic_01229a10_0122ffcc).
// Shape: the variable is defined in the row of its exit destructor; the compiler writes both functions from that definition.
#include "../src/compiled/01/22/global_dynamicatexitdestructorforsNoGroupAnimFilter0138_01229a10.cpp"
