// `dynamic atexit destructor for 'GOldAutoSaveProgressDisplay'' -- the inline ~CCountedPointer at exit: releases the display through its count block on the last reference, then clears both words
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01228C60, 57 bytes; registered with atexit by the dynamic initializer 0x0121A420.
// Identity: the variable at 0x013B89E0 is ?GOldAutoSaveProgressDisplay@@3V?$CCountedPointer@VCAProgressDisplay@@@@A (Ego_d.pdb has the spelling, Ego_r.pdb and FableWin.pdb its `dynamic initializer` and `dynamic atexit destructor`). (NE3, 2026-12-22, kit NE3_LINK_ROWS_2)
// TU (Option S, owner 0x0121A420): the compiler emits this function from the variable's definition in its initializer's translation unit, included below with no code of its own.
#include "../src/compiled/01/21/staticinit_gCStatic01228c6001228c60_0121a420.cpp"
