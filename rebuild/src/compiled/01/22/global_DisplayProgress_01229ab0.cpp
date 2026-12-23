// `dynamic atexit destructor for 'CTCShapeManager::RegisteredInstantiations'' -- destroys the static (0x013BAD80) at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229AB0, 17 bytes (the `_$E2` the initializer row 0x0121EE20 registers with _atexit).
// Name of the static: Ego_d exact private static; Ego_r dynamic initializer; the constructor 0x00762090 pushes this.
// Initializer / atexit pair unit (form of the landed 0x01228BF0): VC7.1 emits a static's atexit destructor only in the unit that defines
//   the static, so this row is an Option S thin row of the initializer: it includes that file and has no code of its own.
#include "../src/compiled/01/21/staticinit_gCStatic01229ab001229ab0_0121ee20.cpp"
