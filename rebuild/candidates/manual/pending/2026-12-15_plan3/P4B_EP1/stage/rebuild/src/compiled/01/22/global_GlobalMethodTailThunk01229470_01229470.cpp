// `dynamic atexit destructor for 'CTCWife::MarriageEnabledMaleVoice'' -- destroys the static CTCWife::MarriageEnabledMaleVoice at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229470, 10 bytes: b9 2c ab 3b 01 e9 66 56 77 ff (the `_$E2` the initializer row 0x0121E1F0 registers with _atexit).
// Name: Ego_r.pdb release\tc_wife.obj proc 87 / FableWin.pdb debug\tc_wife.obj proc 230: `dynamic atexit destructor for 'CTCWife::MarriageEnabledMaleVoice'' (two PDBs; the objects agree).
//   The static: ?MarriageEnabledMaleVoice@CTCWife@@2VCCharString@@B (0x013BAB2C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121E1F0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229470@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bab2c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_CTCWifeMarriageEnabledMaleVoice_0121e1f0.cpp"
