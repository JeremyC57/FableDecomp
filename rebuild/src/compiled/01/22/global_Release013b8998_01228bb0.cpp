// CProgressDisplay::`dynamic atexit destructor for 'PFont'' -- the inline ~CCountedPointer on the static CProgressDisplay::PFont at exit: release the counted object through its
//   info block (delete function, then operator delete of the block) on the last reference, then null both words
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01228BB0, 57 bytes; registered with atexit by the dynamic initializer 0x0121A3A0.
// Identity (NF503, R502-7 (b)): the static at 0x013B8998 is ?PFont@CProgressDisplay@@0V?$CCountedPointer@VCFontBank@@@@A (tracker PDB spelling at that address; name sets:
//   Ego_d carved); Ego_r.pdb `dynamic atexit destructor for 'CProgressDisplay::PFont'' in progress_debug_display.obj.
//   Was the stand-in ?Release_013b8998@@YAXXZ on a descriptive static.
// TU (Option S, owner 0x0121A3A0): the compiler emits this function as _$E2 from the static's definition in its initializer's
//   translation unit, included below with no code of its own.
#include "../src/compiled/01/21/staticinit_gCStatic01228bb001228bb0_0121a3a0.cpp"
