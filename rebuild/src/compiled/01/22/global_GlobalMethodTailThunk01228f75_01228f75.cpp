// dynamic atexit destructor of BUY_ITEM_DESC_STRING -- destroys the static BUY_ITEM_DESC_STRING at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228F75, 10 bytes: b9 80 8b 3b 01 e9 61 5b 77 ff (the `_$E2` the initializer row 0x0121AA1D registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'BUY_ITEM_DESC_STRING'' (Ego_r.pdb, FableWin.pdb).
//   The static: ?BUY_ITEM_DESC_STRING@?A0xda6d268c@@3VCCharString@@A (0x013B8B80), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121AA1D's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_BUYITEMDESCSTRING_0121aa1d.cpp"
