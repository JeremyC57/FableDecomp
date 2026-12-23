// `dynamic atexit destructor for 'CAIStateGroup_OpinionReactionRoot::Behaviours'' -- destroys the static array CAIStateGroup_OpinionReactionRoot::Behaviours at exit, last element first (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122A460, 32 bytes: the `_$E2` that the initializer row 0x01221D20 registers with _atexit.
// Name: Ego_r.pdb and FableWin.pdb have `dynamic atexit destructor for 'CAIStateGroup_OpinionReactionRoot::Behaviours''.
//   The static: 0x013BB748, 79 COpinionReactionBehaviour of 40 bytes, defined by the initializer row's TU. The loop walks the CCharString member Name (+0x20) of each entry, the only member with a destructor, hence retail's start address 0x013BB768 + 79 * 40.
// Initializer / atexit pair unit: VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an
//   Option S thin row of the initializer's unit (the 0x012294A0 / 0x0122A890 form): it includes that file and has no code of its own.
//   Was a stand-in with a made-up loop target (AutoTinyReverseLoopTarget::Invoke = ~CCharString 0x0099EAE0).
#include "../src/compiled/01/22/CAIStateGroupOpinionReactionRoot_dynamicinitializerforBehavioursobjectsymbolE1ofi_01221d20.cpp"
