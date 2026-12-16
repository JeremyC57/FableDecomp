// `anonymous namespace'::`dynamic atexit destructor for 'EASY_KEY'' -- destroys the static EASY_KEY at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228EB0, 10 bytes: b9 f8 8a 3b 01 e9 26 5c 77 ff (the `_$E2` the initializer row 0x0121A790 registers with _atexit).
// Name: Ego_r.pdb release\tc_hero_online_scoreboard.obj proc 214 / FableWin.pdb debug\tc_hero_online_scoreboard.obj proc 991: `anonymous namespace'::`dynamic atexit destructor for 'EASY_KEY'' (two PDBs; the objects agree).
//   The static: ?EASY_KEY@?A0x7d7ebb60@@3VCCharString@@A (0x013B8AF8), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP7; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A790's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228eb0@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b8af8@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_EASYKEY_0121a790.cpp"
