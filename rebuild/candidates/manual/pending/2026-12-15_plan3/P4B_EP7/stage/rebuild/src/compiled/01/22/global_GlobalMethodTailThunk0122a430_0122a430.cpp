// `anonymous namespace'::`dynamic atexit destructor for 'NAME_OF_BITCHIN_BOWL'' -- destroys the static NAME_OF_BITCHIN_BOWL at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A430, 10 bytes: b9 2c b7 3b 01 e9 a6 46 77 ff (the `_$E2` the initializer row 0x01221CA0 registers with _atexit).
// Name: Ego_r.pdb release\ai_state_group_sit_for_meal.obj proc 20 / FableWin.pdb debug\ai_state_group_sit_for_meal.obj proc 36: `anonymous namespace'::`dynamic atexit destructor for 'NAME_OF_BITCHIN_BOWL'' (two PDBs; the objects agree).
//   The static: ?NAME_OF_BITCHIN_BOWL@?A0x87836f99@@3VCCharString@@A (0x013BB72C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP7; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01221CA0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a430@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bb72c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/22/staticinit_NAMEOFBITCHINBOWL_01221ca0.cpp"
