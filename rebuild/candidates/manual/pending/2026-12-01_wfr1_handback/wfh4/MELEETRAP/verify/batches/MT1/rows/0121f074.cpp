// $E_STrapCycle() -- dynamic initializer of the anonymous-namespace CCharString STrapCycle ("TRAP_CONTINUOUS"): construct it from the literal (length -1), then register its destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121F074 (unaligned: an /Os-packed TU), 29 bytes, in `.text$yc`, reached
//   from the .CRT$XCU table entry 0x013745F0, plain `ret`; registers the atexit destructor 0x01229BA8
//   (`mov ecx,0x013BAE00 ; jmp ~CCharString`).
// Option S unit (owner ruling 2026-11-24; F-WB1-MELEETRAP, 2026-12-01): STrapCycle is file-local to the trap TU, whose one reader
//   of it is CTCMeleeTrap::InitialiseContinuousPlay (0x00788198, the push at 0x0078819C). The datum's one definition lives in that
//   row, the unit's owner, included below (no code of its own, as the EH funclet rows include their parent); that object's
//   compiler-generated `_$E1` grades against this address. The identity proof (Ego_r.pdb / FableWin.pdb `anonymous namespace'::
//   `dynamic initializer for 'STrapCycle'`, the fourth of the trap TU's four) is in the owner's header.
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, _atexit 0x004012BC.
#include "../src/compiled/00/78/CTCMeleeTrap_InitialiseContinuousPlay_00788198.cpp"
