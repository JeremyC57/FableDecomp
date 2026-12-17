// `dynamic atexit destructor for 'CTCCreatureModeManager::RegisteredModes'' -- destroys the static CTCCreatureModeManager::RegisteredModes at exit (_free)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229A20, 17 bytes: a1 44 ad 3b 01 85 c0 74 07 50 e8 e5 4f 9d ff 59 c3 (the `_$E2` the initializer row 0x0121ED70 registers with _atexit).
// Name: Ego_r.pdb release\tc_creature_mode_manager.obj proc 482 / FableWin.pdb debug\tc_creature_mode_manager.obj proc 947: `dynamic atexit destructor for 'CTCCreatureModeManager::RegisteredModes'' (two PDBs; the objects agree).
//   The static: ?RegisteredModes@CTCCreatureModeManager@@0V?$CVectorMap@KVCRegisteredModeInfo@CTCCreatureModeManager@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@@A (0x013BAD44), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_3; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121ED70's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (DisplayProgress, ?g_AutoTinyOptionalObject_013bad44@@3PAXA, _free).
#include "../src/compiled/01/21/staticinit_gCStatic01229a2001229a20_0121ed70.cpp"
