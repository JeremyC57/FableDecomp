// `anonymous namespace'::`dynamic atexit destructor for 'DECAPITATION_DUMMY_OBJECT_NAME'' -- destroys the static DECAPITATION_DUMMY_OBJECT_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229EE0, 10 bytes: b9 0c af 3b 01 e9 f6 4b 77 ff (the `_$E2` the initializer row 0x0121F470 registers with _atexit).
// Name: Ego_r.pdb release\tc_decapitation.obj proc 6 / FableWin.pdb debug\tc_decapitation.obj proc 18: `anonymous namespace'::`dynamic atexit destructor for 'DECAPITATION_DUMMY_OBJECT_NAME'' (two PDBs; the objects agree).
//   The static: ?DECAPITATION_DUMMY_OBJECT_NAME@?A0x711a44f7@@3VCCharString@@A (0x013BAF0C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121F470's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229ee0@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013baf0c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_DECAPITATIONDUMMYOBJECTNAME_0121f470.cpp"
