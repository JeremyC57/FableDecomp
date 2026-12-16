// `dynamic atexit destructor for 'CTCDayOrNightOnlySupport::DAY_ONLY_SUFFIX'' -- destroys the static CTCDayOrNightOnlySupport::DAY_ONLY_SUFFIX at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229610, 10 bytes: b9 18 ac 3b 01 e9 c6 54 77 ff (the `_$E2` the initializer row 0x0121E5C0 registers with _atexit).
// Name: Ego_r.pdb release\tc_day_or_night_only_support.obj proc 20 / FableWin.pdb debug\tc_day_or_night_only_support.obj proc 60: `dynamic atexit destructor for 'CTCDayOrNightOnlySupport::DAY_ONLY_SUFFIX'' (two PDBs; the objects agree).
//   The static: ?DAY_ONLY_SUFFIX@CTCDayOrNightOnlySupport@@2VCCharString@@B (0x013BAC18), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121E5C0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229610@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bac18@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_CTCDayOrNightOnlySupportDAYONLYSUFFIX_0121e5c0.cpp"
