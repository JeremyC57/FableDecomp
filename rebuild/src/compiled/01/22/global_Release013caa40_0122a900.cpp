// CTBaseSingleton<CConsole>::`dynamic atexit destructor for 'PClass'' -- the inline ~CCountedPointer on the static CTBaseSingleton<CConsole>::PClass at exit: release the counted object through its
//   info block (delete function, then operator delete of the block) on the last reference, then null both words
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122A900, 57 bytes; registered with atexit by the dynamic initializer 0x012241C0.
// Identity (NF504, R502-7 (b)): the static at 0x013CAA40 is ?PClass@?$CTBaseSingleton@VCConsole@@@@0V?$CCountedPointer@VCConsole@@@@A (tracker PDB spelling at that address; name sets:
//   Ego_d carved); Ego_r.pdb `dynamic atexit destructor for 'CTBaseSingleton<CConsole>::PClass'' in lib_console2.obj.
//   Was the stand-in ?Release_013caa40@@YAXXZ on a descriptive static.
// TU (Option S, owner 0x012241C0): the compiler emits this function as _$E2 from the static's definition in its initializer's
//   translation unit, included below with no code of its own.
#include "../src/compiled/01/22/staticinit_gCStatic0122a9000122a900_012241c0.cpp"
