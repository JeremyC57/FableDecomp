// CTBaseSingleton<CEngineManager>::`dynamic atexit destructor for 'PClass'' -- the inline ~CCountedPointer on the static CTBaseSingleton<CEngineManager>::PClass at exit: release the counted object through its
//   info block (delete function, then operator delete of the block) on the last reference, then null both words
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229190, 57 bytes; registered with atexit by the dynamic initializer 0x0121DF10.
// Identity (NF504, R502-7 (b)): the static at 0x013BA854 is ?PClass@?$CTBaseSingleton@VCEngineManager@@@@0V?$CCountedPointer@VCEngineManager@@@@A (tracker PDB spelling at that address; name sets:
//   Ego_d carved); Ego_r.pdb `dynamic atexit destructor for 'CTBaseSingleton<CEngineManager>::PClass'' in engine_manager.obj.
//   Was the stand-in ?Release_013ba854@@YAXXZ on a descriptive static.
// TU (Option S, owner 0x0121DF10): the compiler emits this function as _$E2 from the static's definition in its initializer's
//   translation unit, included below with no code of its own.
#include "../src/compiled/01/21/staticinit_gCStatic0122919001229190_0121df10.cpp"
