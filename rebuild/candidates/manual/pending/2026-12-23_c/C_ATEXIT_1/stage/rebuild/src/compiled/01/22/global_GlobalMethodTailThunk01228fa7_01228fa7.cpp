// dynamic atexit destructor of CATEGORY_CHILD_SELL_LIST_STRING -- destroys the static CATEGORY_CHILD_SELL_LIST_STRING at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228FA7, 10 bytes: b9 94 8b 3b 01 e9 2f 5b 77 ff (the `_$E2` the initializer row 0x0121AAAE registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'CATEGORY_CHILD_SELL_LIST_STRING'' (Ego_r.pdb, FableWin.pdb).
//   The static: ?CATEGORY_CHILD_SELL_LIST_STRING@?A0x43460f12@@3VCCharString@@A (0x013B8B94), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121AAAE's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_CATEGORYCHILDSELLLISTSTRING_0121aaae.cpp"
