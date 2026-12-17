// `anonymous namespace'::`dynamic atexit destructor for 'DEMO_COMBAT_STRENGTH_QUEST'' -- destroys the static DEMO_COMBAT_STRENGTH_QUEST at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228AA1, 10 bytes: b9 40 87 3b 01 e9 35 60 77 ff (the `_$E2` the initializer row 0x0121A1F4 registers with _atexit).
// Name: Ego_r.pdb release\new_frontend_game_component.obj proc 205 / FableWin.pdb debug\new_frontend_game_component.obj proc 161: `anonymous namespace'::`dynamic atexit destructor for 'DEMO_COMBAT_STRENGTH_QUEST'' (two PDBs; the objects agree).
//   The static: ?DEMO_COMBAT_STRENGTH_QUEST@?A0x4ae0892e@@3VCCharString@@A (0x013B8740), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A1F4's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228aa1@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b8740@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_DEMOCOMBATSTRENGTHQUEST_0121a1f4.cpp"
