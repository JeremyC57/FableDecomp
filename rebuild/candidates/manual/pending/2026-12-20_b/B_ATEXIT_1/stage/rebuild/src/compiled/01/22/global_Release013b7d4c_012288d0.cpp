// `dynamic atexit destructor for 'CUserProfileManager::PClass'' -- destroys the static (0x013B7D4C) at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x012288D0, 57 bytes (the `_$E2` the initializer row 0x01219EB0 registers with _atexit).
// Name of the static: Ego_d exact private static; Ego_r dynamic initializer / atexit destructor.
// Initializer / atexit pair unit (form of the landed 0x01228BF0): VC7.1 emits a static's atexit destructor only in the unit that defines
//   the static, so this row is an Option S thin row of the initializer: it includes that file and has no code of its own.
#include "../src/compiled/01/21/staticinit_gCStatic012288d0012288d0_01219eb0.cpp"
