// `dynamic atexit destructor for 'CIPhysicsFacesSegmentBase::LastSearchIndex'' -- destroys the static (0x013D2D48) at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122AAF0, 17 bytes (the `_$E2` the initializer row 0x01224420 registers with _atexit).
// Name of the static: Ego_d exact protected static; Ego_r dynamic initializer; 0x00A86EA0 grows it.
// Initializer / atexit pair unit (form of the landed 0x01228BF0): VC7.1 emits a static's atexit destructor only in the unit that defines
//   the static, so this row is an Option S thin row of the initializer: it includes that file and has no code of its own.
#include "../src/compiled/01/22/staticinit_gCStatic0122aaf00122aaf0_01224420.cpp"
