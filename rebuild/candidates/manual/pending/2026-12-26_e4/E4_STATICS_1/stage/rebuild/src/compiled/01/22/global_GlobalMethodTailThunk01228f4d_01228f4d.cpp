// `dynamic atexit destructor for 'WEAPONS_SUBTITLE'' -- destroys the static WEAPONS_SUBTITLE at exit
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228F4D, 10 bytes: the `_$E2` that the initializer row 0x0121A9A9 registers with _atexit.
// Name: Ego_r.pdb tc_inventory_trade.obj and FableWin.pdb have `dynamic atexit destructor for 'WEAPONS_SUBTITLE''.
// Initializer / atexit pair unit (the form of 0x0122A9E0, kit P4B_EP9): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an
//   Option S thin row of the initializer's unit: it includes that file and has no code of its own. Was a stand-in (?GlobalMethodTailThunk_01228f4d@@YIXXZ).
#include "../src/compiled/01/21/staticinit_WEAPONSSUBTITLE_0121a9a9.cpp"
