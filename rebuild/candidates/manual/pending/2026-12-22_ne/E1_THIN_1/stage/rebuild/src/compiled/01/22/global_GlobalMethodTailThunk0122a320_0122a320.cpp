// `anonymous namespace'::`dynamic atexit destructor for 'IGNORE_STRING'' -- destroys the static IGNORE_STRING at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E5
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00932B50, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe @ 0x0122A320, 10 bytes: b9 c8 b6 3b 01 e9 b6 47 77 ff (the `_$E2` the initializer row 0x01221A00 registers with _atexit).
// Name: Ego_r.pdb release\ai_state_group_minion_guard_react_to_criminal.obj proc 14 / FableWin.pdb debug\ai_state_group_minion_guard_react_to_criminal.obj proc 18: `anonymous namespace'::`dynamic atexit destructor for 'IGNORE_STRING'' (two PDBs; the objects agree).
//   The static: ?IGNORE_STRING@?A0x63f4d3aa@@3VCCharString@@A (0x013BB6C8), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01221A00's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a320@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bb6c8@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/00/93/CAIStateGroupMinionGuardReactToCriminal_Update_00932b50.cpp"
