// `dynamic atexit destructor for 'CTCFireheartMinigame::BlockNames'' -- destroys the static array CTCFireheartMinigame::BlockNames at exit, last element first (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229E20, 32 bytes: the `_$E2` that the initializer row 0x0121F2D0 registers with _atexit.
// Name: Ego_r.pdb and FableWin.pdb have `dynamic atexit destructor for 'CTCFireheartMinigame::BlockNames''.
//   The static: 0x013BAEB0, 4 x 4 CCharString, defined by the initializer row's TU.
// Initializer / atexit pair unit: VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an
//   Option S thin row of the initializer's unit (the 0x012294A0 / 0x0122A890 form): it includes that file and has no code of its own.
//   Was a stand-in with a made-up loop target (AutoTinyReverseLoopTarget::Invoke = ~CCharString 0x0099EAE0).
#include "../src/compiled/01/21/CTCFireheartMinigame_EBlockNames_0121f2d0.cpp"
