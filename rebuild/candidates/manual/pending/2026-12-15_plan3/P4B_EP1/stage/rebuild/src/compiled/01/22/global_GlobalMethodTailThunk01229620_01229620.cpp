// `dynamic atexit destructor for 'CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX'' -- destroys the static CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229620, 10 bytes: b9 1c ac 3b 01 e9 b6 54 77 ff (the `_$E2` the initializer row 0x0121E5E0 registers with _atexit).
// Name: Ego_r.pdb release\tc_day_or_night_only_support.obj proc 21 / FableWin.pdb debug\tc_day_or_night_only_support.obj proc 61: `dynamic atexit destructor for 'CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX'' (two PDBs; the objects agree).
//   The static: ?NIGHT_ONLY_SUFFIX@CTCDayOrNightOnlySupport@@2VCCharString@@B (0x013BAC1C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121E5E0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229620@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bac1c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_CTCDayOrNightOnlySupportNIGHTONLYSUFFIX_0121e5e0.cpp"
