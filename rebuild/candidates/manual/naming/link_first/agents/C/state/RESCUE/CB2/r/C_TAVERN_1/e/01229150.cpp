// CTCTavernGame::SetStateAfterInstructions'::`5'::`dynamic atexit destructor for 'no_text_entry''() -- destroy the function-local static CWideString no_text_entry at exit
// Leaf: _$E2
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x005EB9E0, whose file holds SetStateAfterInstructions 0x005EB180, defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229150, 10 bytes: `mov ecx, offset 0x013B8C50 ; jmp 0x0099B510` (~CWideString on the static).
// Identity (two sources): (1) the only reference to 0x01229150 is the `push offset 0x01229150 ; call atexit 0x004012BC` at 0x005EB1FD
//   inside CTCTavernGame::SetStateAfterInstructions 0x005EB180, right after the guarded construction of the static at 0x013B8C50
//   (guard 0x013B8C54 bit 0, L"Missing text entry" 0x01255FE8); (2) both PDB name sets list
//   `CTCTavernGame::SetStateAfterInstructions'::`5'::`dynamic atexit destructor for 'no_text_entry'' (donors 0x0400F380 / 0x0101BF30):
//   scope 5 = a function-scope static declared after one if-block (VC7.1 numbering, probed: `if (a) { ...; return; }` then the
//   static gives ?4?), which is retail's shape (the early `LeaveGame(); return;` block at 0x005EB191..AC precedes the static).
//   Static: our object names it ?no_text_entry@?5??SetStateAfterInstructions@.. (reloc_bindings.tsv), one scope deeper than the PDBs' `5' (?4?): the block around the sound string
//   counts. With a temporary in its place the number is ?4?, but the function has 531 bytes in place of 536 (tried 2026-12-27).
//   VC7.1 emits the stub as the TU-local `_$E2` in .text$yd, past the code (precedent: landed 0x01229170).
// Callees: ??1CWideString@@QAE@XZ 0x0099B510.
// Header: engine/CTCTavernGame.h (FABLE_RETAIL_CTCTAVERNGAME).
// Pick-any: ?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ (home 0x00485033), a speed-mode copy of the unit that nothing calls; the landed 0x005EB9E0 emits the same one.
// Pick-any: ??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ (home 0x0048550C), a speed-mode copy of the unit that nothing calls; the landed 0x005EB9E0 emits the same one.
#include "../src/compiled/00/5e/CTCTavernGame_FrameUpdate_005eb9e0.cpp"
