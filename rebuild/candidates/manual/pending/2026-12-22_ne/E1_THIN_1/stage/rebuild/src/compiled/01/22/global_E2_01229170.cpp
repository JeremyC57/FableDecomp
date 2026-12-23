// _$E2() -- `dynamic atexit destructor for 'CTCTavernGame::GetTextWithNarrator::no_text_entry'': forward through the global object
// Leaf: _$E2
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x005EB3A0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229170, 10 bytes: `mov ecx, offset 0x013B8C58 ; jmp 0x0099B510`.
// Shape (family K004, representative 0x0048573D): a forwarder whose only work is a member call on one global object, which
//   VC7.1 emits as the `this` load and a tail jump.
// Identity (probable): its global 0x013B8C58 is bound ?no_text_entry@?1??GetTextWithNarrator@CTCTavernGame@@QAE?AVCWideString@@K@Z@4V3@A (the function-local static CWideString read by GetTextWithNarrator 0x005EB423) and the jump target is ~CWideString 0x0099B510; FableWin.pdb lists the GetTextWithNarrator `dynamic atexit destructor for 'no_text_entry'' (its debug scope number is 19, the binding spells ?1); VC7.1 emits the stub as the TU-local `_$E2` in .text$yd, where retail's sits (0x01229170, past the code).
#include "../src/compiled/00/5e/CTCTavernGame_GetTextWithNarrator_005eb3a0.cpp"
