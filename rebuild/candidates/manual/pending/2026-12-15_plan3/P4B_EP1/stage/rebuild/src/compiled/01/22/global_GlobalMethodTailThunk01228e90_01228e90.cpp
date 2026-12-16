// `dynamic atexit destructor for 'ConsoleVarScoreboardServerIPAddress'' -- destroys the static ConsoleVarScoreboardServerIPAddress at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228E90, 10 bytes: b9 f0 8a 3b 01 e9 46 5c 77 ff (the `_$E2` the initializer row 0x0121A750 registers with _atexit).
// Name: Ego_r.pdb release\tc_hero_online_scoreboard.obj proc 212 / FableWin.pdb debug\tc_hero_online_scoreboard.obj proc 989: `dynamic atexit destructor for 'ConsoleVarScoreboardServerIPAddress'' (two PDBs; the objects agree).
//   The static: ?ConsoleVarScoreboardServerIPAddress@@3VCCharString@@A (0x013B8AF0), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A750's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228e90@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b8af0@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_ConsoleVarScoreboardServerIPAddress_0121a750.cpp"
