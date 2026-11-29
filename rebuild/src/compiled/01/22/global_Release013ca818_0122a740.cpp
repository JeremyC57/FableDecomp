// CTBaseSingleton<CFileInstaller>::`dynamic atexit destructor for 'PClass'' -- the inline ~CCountedPointer on the static CTBaseSingleton<CFileInstaller>::PClass at exit: release the counted object through its
//   info block (delete function, then operator delete of the block) on the last reference, then null both words
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122A740, 57 bytes; registered with atexit by the dynamic initializer 0x01224090.
// Identity (NF504, R502-7 (b)): the static at 0x013CA818 is ?PClass@?$CTBaseSingleton@VCFileInstaller@@@@0V?$CCountedPointer@VCFileInstaller@@@@A (tracker PDB spelling at that address; name sets:
//   Ego_d carved); Ego_r.pdb `dynamic atexit destructor for 'CTBaseSingleton<CFileInstaller>::PClass'' in lib_file_installer.obj.
//   Was the stand-in ?Release_013ca818@@YAXXZ on a descriptive static.
// TU (Option S, owner 0x01224090): the compiler emits this function as _$E2 from the static's definition in its initializer's
//   translation unit, included below with no code of its own.
#include "../src/compiled/01/22/staticinit_gCStatic0122a7400122a740_01224090.cpp"
