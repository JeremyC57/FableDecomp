// `dynamic atexit destructor for 'NProgressDisplay::PProgressDisplay'' -- the inline ~CCountedPointer at exit: releases the display through its count block on the last reference, then clears both words
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122A890, 57 bytes; registered with atexit by the dynamic initializer 0x012241B0.
// Identity: the variable at 0x013CAA38 is ?PProgressDisplay@NProgressDisplay@@3V?$CCountedPointer@VCAProgressDisplay@@@@A (Ego_d.pdb has the spelling, Ego_r.pdb and FableWin.pdb its `dynamic initializer` and `dynamic atexit destructor`). (NE3, 2026-12-22, kit NE3_LINK_ROWS_2)
// TU (Option S, owner 0x012241B0): the compiler emits this function from the variable's definition in its initializer's translation unit, included below with no code of its own.
#include "../src/compiled/01/22/staticinit_gCStatic0122a8900122a890_012241b0.cpp"
