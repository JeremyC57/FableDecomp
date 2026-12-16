// NGlobalConsole::`dynamic atexit destructor for 'LastSpeechSubString'' -- destroys the static NGlobalConsole::LastSpeechSubString at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228A20, 10 bytes: b9 00 87 3b 01 e9 b6 60 77 ff (the `_$E2` the initializer row 0x0121A0B0 registers with _atexit).
// Name: Ego_r.pdb release\global_console.obj proc 473 / FableWin.pdb debug\global_console.obj proc 1369: NGlobalConsole::`dynamic atexit destructor for 'LastSpeechSubString'' (two PDBs; the objects agree).
//   The static: ?LastSpeechSubString@NGlobalConsole@@3VCCharString@@A (0x013B8700), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A0B0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228a20@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b8700@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_NGlobalConsoleLastSpeechSubString_0121a0b0.cpp"
