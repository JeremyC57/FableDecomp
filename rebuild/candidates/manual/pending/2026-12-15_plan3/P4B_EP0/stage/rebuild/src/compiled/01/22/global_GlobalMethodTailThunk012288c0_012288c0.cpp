// `dynamic atexit destructor for 'CUserProfileManager::m_strProfileName'' -- destroys the static CUserProfileManager::m_strProfileName at exit (??1CWideString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x012288C0, 10 bytes: b9 54 7d 3b 01 e9 46 2c 77 ff (the `_$E2` the initializer row 0x01219EC0 registers with _atexit).
// Name: Ego_r.pdb release\user_profile_manager.obj proc 291 / FableWin.pdb debug\user_profile_manager.obj proc 971: `dynamic atexit destructor for 'CUserProfileManager::m_strProfileName'' (two PDBs; the objects agree).
//   The static: ?m_strProfileName@CUserProfileManager@@0VCWideString@@A (0x013B7D54), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP0; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01219EC0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_012288c0@@YIXXZ, ?Invoke_0099b510@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b7d54@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_CUserProfileManagermstrProfileName_01219ec0.cpp"
