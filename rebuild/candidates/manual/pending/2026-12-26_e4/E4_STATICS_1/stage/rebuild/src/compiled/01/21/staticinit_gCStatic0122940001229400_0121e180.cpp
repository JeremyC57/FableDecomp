// `dynamic initializer for 'CTBaseSingleton<CSkeletalMorphResourceManager>::PClass'' -- the static (0x013BAB10) has nothing to construct at run time; registers its exit destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121E180, 12 bytes: `push 0x01229400 ; call _atexit ; pop ecx ; ret`.
// Name: Ego_r.pdb skeletal_morph_resource_manager.obj and FableWin.pdb have `dynamic initializer for 'CTBaseSingleton<CSkeletalMorphResourceManager>::PClass''; the landed exit destructor 0x01229400 names the same static (kit E4_STATICS_1; was g_CStatic_01229400_01229400).
// Shape: the variable is defined in the row of its exit destructor; the compiler writes both functions from that definition.
#include "../src/compiled/01/22/CTBaseSingleton_dynamicatexitdestructorforPClass_01229400.cpp"
