// `dynamic atexit destructor for 'NPCAttitudeStrings'' -- destroys the static NPCAttitudeStrings at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122AEF0, 32 bytes: 56 57 be 40 e9 43 01 bf 03 00 00 00 8d 64 24 00 83 ee 04 8b ce e8 d6 3b 77 ff 4f 75 f3 5f 5e c3 (the `_$E2` the initializer row 0x01224CE0 registers with _atexit).
// Name: Ego_r.pdb .\Release\register_scripts.obj proc 6473 / FableWin.pdb Debug\register_scripts.obj proc 9642: `dynamic atexit destructor for 'NPCAttitudeStrings'' (two PDBs; the objects agree).
//   The static: ?NPCAttitudeStrings@@3PAVCCharString@@A (0x0143E934), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP3; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01224CE0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?CreateCRC@@YIXXZ, ?Invoke@AutoTinyReverseLoopTarget@@QAEXXZ, ?g_AutoTinyReverseLoopObjects_0143e934@@3PAUAutoTinyReverseLoopTarget@@A).
#include "../src/compiled/01/22/global_E1_01224ce0.cpp"
