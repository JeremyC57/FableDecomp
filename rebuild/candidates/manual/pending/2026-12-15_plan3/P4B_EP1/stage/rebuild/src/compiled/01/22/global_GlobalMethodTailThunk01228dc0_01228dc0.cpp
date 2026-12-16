// `dynamic atexit destructor for 'CSubtitledMessage::MostRecentGroupQueried'' -- destroys the static CSubtitledMessage::MostRecentGroupQueried at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228DC0, 10 bytes: b9 50 8a 3b 01 e9 16 5d 77 ff (the `_$E2` the initializer row 0x0121A610 registers with _atexit).
// Name: Ego_r.pdb release\subtitled_message.obj proc 136 / FableWin.pdb debug\subtitled_message.obj proc 588: `dynamic atexit destructor for 'CSubtitledMessage::MostRecentGroupQueried'' (two PDBs; the objects agree).
//   The static: ?MostRecentGroupQueried@CSubtitledMessage@@0VCCharString@@A (0x013B8A50), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A610's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228dc0@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b8a50@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_CSubtitledMessageMostRecentGroupQueried_0121a610.cpp"
