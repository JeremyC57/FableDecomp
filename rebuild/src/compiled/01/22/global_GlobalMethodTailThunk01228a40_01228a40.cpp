// NGlobalConsole::`dynamic atexit destructor for 'GConsoleDebugString'' -- destroys the static NGlobalConsole::GConsoleDebugString at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228A40, 10 bytes: b9 08 87 3b 01 e9 96 60 77 ff (the `_$E2` the initializer row 0x0121A0F0 registers with _atexit).
// Name: Ego_r.pdb release\global_console.obj proc 475 / FableWin.pdb debug\global_console.obj proc 1371: NGlobalConsole::`dynamic atexit destructor for 'GConsoleDebugString'' (two PDBs; the objects agree).
//   The static: ?GConsoleDebugString@NGlobalConsole@@3VCCharString@@A (0x013B8708), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A0F0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228a40@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b8708@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_NGlobalConsoleGConsoleDebugString_0121a0f0.cpp"
