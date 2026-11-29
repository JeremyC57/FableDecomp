// CTBaseSingletonNoDefaultAlloc<CDriveManager>::`dynamic atexit destructor for 'PClass'' -- the inline ~CCountedPointer on the static CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass at exit: release the counted object through its
//   info block (delete function, then operator delete of the block) on the last reference, then null both words
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122A830, 57 bytes; registered with atexit by the dynamic initializer 0x01224160.
// Identity (NF504, R502-7 (b)): the static at 0x013CAA28 is ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@0V?$CCountedPointer@VCDriveManager@@@@A (tracker PDB spelling at that address; name sets:
//   Ego_d carved); Ego_r.pdb `dynamic atexit destructor for 'CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass'' in lib_drive_manager.obj.
//   Was the stand-in ?Release_013caa28@@YAXXZ on a descriptive static.
// TU (Option S, owner 0x01224160): the compiler emits this function as _$E2 from the static's definition in its initializer's
//   translation unit, included below with no code of its own.
#include "../src/compiled/01/22/staticinit_gCStatic0122a8300122a830_01224160.cpp"
