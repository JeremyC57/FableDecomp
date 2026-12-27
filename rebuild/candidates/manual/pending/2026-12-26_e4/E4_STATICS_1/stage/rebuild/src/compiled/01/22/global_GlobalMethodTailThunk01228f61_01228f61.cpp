// `dynamic atexit destructor for 'ITEMS_SUBTITLE'' -- destroys the static ITEMS_SUBTITLE at exit
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228F61, 10 bytes: the `_$E2` that the initializer row 0x0121A9E3 registers with _atexit.
// Name: Ego_r.pdb tc_inventory_trade.obj and FableWin.pdb have `dynamic atexit destructor for 'ITEMS_SUBTITLE''.
// Initializer / atexit pair unit (the form of 0x0122A9E0, kit P4B_EP9): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an
//   Option S thin row of the initializer's unit: it includes that file and has no code of its own. Was a stand-in (?GlobalMethodTailThunk_01228f61@@YIXXZ).
#include "../src/compiled/01/21/staticinit_ITEMSSUBTITLE_0121a9e3.cpp"
