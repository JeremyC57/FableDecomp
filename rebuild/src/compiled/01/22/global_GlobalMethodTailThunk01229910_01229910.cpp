// `dynamic atexit destructor for 'COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT'' -- destroys the static COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229910, 10 bytes: b9 e0 ac 3b 01 e9 c6 51 77 ff (the `_$E2` the initializer row 0x0121EB80 registers with _atexit).
// Name: Ego_r.pdb release\external_name_definitions.obj proc 97 / FableWin.pdb debug\external_name_definitions.obj proc 97: `dynamic atexit destructor for 'COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT'' (two PDBs; the objects agree).
//   The static: ?COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT@@3VCCharString@@B (0x013BACE0), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121EB80's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229910@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bace0@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_COMBATACTIONEVENTALLOWMOVEMENTINTERRUPT_0121eb80.cpp"
