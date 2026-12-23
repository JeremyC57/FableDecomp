// `dynamic atexit destructor for 'CTCAvoidRegionExit::EntranceMarkers'' -- destroys the static (0x013BAEFC) at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229E60, 27 bytes (the `_$E2` the initializer row 0x0121F410 registers with _atexit).
// Name of the static: Ego_d exact private static; Ego_r dynamic initializer / atexit destructor.
// Initializer / atexit pair unit (form of the landed 0x01228BF0): VC7.1 emits a static's atexit destructor only in the unit that defines
//   the static, so this row is an Option S thin row of the initializer: it includes that file and has no code of its own.
#include "../src/compiled/01/21/staticinit_glist013baefc_0121f410.cpp"
