// `dynamic atexit destructor for 'COpinionReactionManager::AttitudeStrings'' -- destroys the static COpinionReactionManager::AttitudeStrings at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x012295F0, 32 bytes: 56 57 be 18 ac 3b 01 bf 12 00 00 00 8d 64 24 00 83 ee 04 8b ce e8 d6 54 77 ff 4f 75 f3 5f 5e c3 (the `_$E2` the initializer row 0x0121E480 registers with _atexit).
// Name: Ego_r.pdb release\opinion_reaction_manager.obj proc 72 / FableWin.pdb debug\opinion_reaction_manager.obj proc 260: `dynamic atexit destructor for 'COpinionReactionManager::AttitudeStrings'' (two PDBs; the objects agree).
//   The static: ?AttitudeStrings@COpinionReactionManager@@0QBVCCharString@@B (0x013BABD0), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP8; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121E480's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?CreateCRC@@YIXXZ, ?Invoke@AutoTinyReverseLoopTarget@@QAEXXZ, ?g_AutoTinyReverseLoopObjects_013babd0@@3PAUAutoTinyReverseLoopTarget@@A).
#include "../src/compiled/01/21/COpinionReactionManager_EAttitudeStrings_0121e480.cpp"
