// `anonymous namespace'::`dynamic atexit destructor for 'BUY_ITEM_ICON_STRING'' -- destroys the static BUY_ITEM_ICON_STRING at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228F93, 10 bytes: b9 8c 8b 3b 01 e9 43 5b 77 ff (the `_$E2` the initializer row 0x0121AA74 registers with _atexit).
// Name: Ego_r.pdb release\tc_inventory_trade.obj proc 209 / FableWin.pdb debug\tc_inventory_trade.obj proc 548: `anonymous namespace'::`dynamic atexit destructor for 'BUY_ITEM_ICON_STRING'' (two PDBs; the objects agree).
//   The static: ?BUY_ITEM_ICON_STRING@?A0x5649aea8@@3VCCharString@@A (0x013B8B8C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121AA74's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228f93@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b8b8c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_BUYITEMICONSTRING_0121aa74.cpp"
