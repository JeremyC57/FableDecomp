// `anonymous namespace'::`dynamic atexit destructor for 'DEMO_TOWNLIFE_EVIL_ARRIVAL_HOLY_SITE'' -- destroys the static DEMO_TOWNLIFE_EVIL_ARRIVAL_HOLY_SITE at exit (??1CWideString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228A97, 10 bytes: b9 3c 87 3b 01 e9 6f 2a 77 ff (the `_$E2` the initializer row 0x0121A1D9 registers with _atexit).
// Name: Ego_r.pdb release\new_frontend_game_component.obj proc 204 / FableWin.pdb debug\new_frontend_game_component.obj proc 160: `anonymous namespace'::`dynamic atexit destructor for 'DEMO_TOWNLIFE_EVIL_ARRIVAL_HOLY_SITE'' (two PDBs; the objects agree).
//   The static: ?DEMO_TOWNLIFE_EVIL_ARRIVAL_HOLY_SITE@?A0x2ba4d071@@3VCWideString@@A (0x013B873C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A1D9's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228a97@@YIXXZ, ?Invoke_0099b510@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b873c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_DEMOTOWNLIFEEVILARRIVALHOLYSITE_0121a1d9.cpp"
