// `dynamic atexit destructor for 'CGameJoystickManager::PClass'' -- destroys the static CGameJoystickManager::PClass at exit (??3@YAXPAX@Z)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228BF0, 57 bytes: a1 a4 89 3b 01 56 33 f6 3b c6 74 1f ff 08 a1 a4 89 3b 01 39 30 75 14 8b 48 08 ff 50 04 a1 a4 89 3b 01 50 e8 a4 5d 9d ff 83 c4 04 89 35 a0 89 3b 01 89 35 a4 89 3b 01 5e c3 (the `_$E2` the initializer row 0x0121A3B0 registers with _atexit).
// Name: Ego_r.pdb release\game_joystick_manager.obj proc 11 / FableWin.pdb debug\game_joystick_manager.obj proc 15: `dynamic atexit destructor for 'CGameJoystickManager::PClass'' (two PDBs; the objects agree).
//   The static: ?PClass@CGameJoystickManager@@0V?$CCountedPointer@VCGameJoystickManager@@@@A (0x013B89A0), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_3; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A3B0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?Release_013b89a0@@YAXXZ, ??3@YAXPAX@Z, ?g_pointer_013b89a0@@3UCCountedPointerStatic@@A).
#include "../src/compiled/01/21/staticinit_gCStatic01228bf001228bf0_0121a3b0.cpp"
