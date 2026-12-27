// `dynamic atexit destructor for 'error'' -- destroys the static at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01228A50, 1 bytes.
// Name: Ego_r.pdb ui_dirtydisc.obj and FableWin.pdb have `dynamic atexit destructor for 'error''; second source: of the statics that Ego_r.pdb has between GConsoleDebugString (0x0121A0F0 here) and DEMO_WORLD_NAME (0x0121A11C, directly behind this function, as 0x0100C52C behind 0x0100C520 there) only `error` has an exit destructor of 1 byte; the others have 60 and 65 (kit E4_STATICS_1).
// Shape: the variable is defined in the row of its initializer 0x0121A110; the compiler writes both functions from that definition.
#include "../src/compiled/01/21/staticinit_gCStatic01228a5001228a50_0121a110.cpp"
