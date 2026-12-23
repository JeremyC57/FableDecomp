// `dynamic atexit destructor for 'NTCScriptedControl::CActionTalkBase::DefaultCameraTags'' -- destroys the static (0x013BAD18) at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229990, 17 bytes (the `_$E2` the initializer row 0x0121EC80 registers with _atexit).
// Name of the static: Ego_d exact private static; Ego_r dynamic initializer; 0x007167E0 fills it.
// Initializer / atexit pair unit (form of the landed 0x01228BF0): VC7.1 emits a static's atexit destructor only in the unit that defines
//   the static, so this row is an Option S thin row of the initializer: it includes that file and has no code of its own.
#include "../src/compiled/01/21/staticinit_gCStatic0122999001229990_0121ec80.cpp"
