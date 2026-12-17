// `anonymous namespace'::`dynamic atexit destructor for 'CLOTHING_TITLE_STRING'' -- destroys the static CLOTHING_TITLE_STRING at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228FB1, 10 bytes: b9 98 8b 3b 01 e9 25 5b 77 ff (the `_$E2` the initializer row 0x0121AACB registers with _atexit).
// Name: Ego_r.pdb release\tc_inventory_clothing.obj proc 176 / FableWin.pdb debug\tc_inventory_clothing.obj proc 783: `anonymous namespace'::`dynamic atexit destructor for 'CLOTHING_TITLE_STRING'' (two PDBs; the objects agree).
//   The static: ?CLOTHING_TITLE_STRING@?A0xae129e21@@3VCCharString@@A (0x013B8B98), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121AACB's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228fb1@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b8b98@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_CLOTHINGTITLESTRING_0121aacb.cpp"
