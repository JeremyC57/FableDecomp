// CTBaseSingletonNoDefaultAlloc<CPlayerGui>::`dynamic atexit destructor for 'PClass'' -- the inline ~CCountedPointer on the static CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass at exit: release the counted object through its
//   info block (delete function, then operator delete of the block) on the last reference, then null both words
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01228B30, 57 bytes; registered with atexit by the dynamic initializer 0x0121A350.
// Identity (NF504, R502-7 (b)): the static at 0x013B8790 is ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (tracker PDB spelling at that address; name sets:
//   Ego_d carved); Ego_r.pdb `dynamic atexit destructor for 'CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass'' in player_gui.obj.
//   Was the stand-in ?Release_013b8790@@YAXXZ on a descriptive static.
// TU (Option S, owner 0x0121A350): the compiler emits this function as _$E2 from the static's definition in its initializer's
//   translation unit, included below with no code of its own.
#include "../src/compiled/01/21/staticinit_gCStatic01228b3001228b30_0121a350.cpp"
