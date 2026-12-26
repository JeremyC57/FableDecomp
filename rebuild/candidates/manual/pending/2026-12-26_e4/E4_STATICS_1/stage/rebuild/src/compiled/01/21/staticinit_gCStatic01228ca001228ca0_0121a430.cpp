// `dynamic initializer for 'CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass'' -- the static (0x013B89FC) has nothing to construct at run time; registers its exit destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121A430, 12 bytes: `push 0x01228ca0 ; call _atexit ; pop ecx ; ret`.
// Name: Ego_r.pdb quest_manager.obj and FableWin.pdb have `dynamic initializer for 'CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass''; the landed exit destructor 0x01228CA0 names the same static (kit E4_STATICS_1; was g_CStatic_01228ca0_01228ca0).
// Shape: the variable is defined in the row of its exit destructor; the compiler writes both functions from that definition.
#include "../src/compiled/01/22/global_dynamicatexitdestructorforCTBaseSingletonNoDefaultAllocCQuestManagerPClass_01228ca0.cpp"
