// NCreatureMode::CModeJackOfBladesFloat::~CModeJackOfBladesFloat() -- implicit destructor: PEmitter2, PEmitter, then the Filter (its Group string and the CAnimFilterBase vtable reset), then ~CModeStandBase
// Leaf: ??1CModeJackOfBladesFloat@NCreatureMode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00740420, 42 bytes, thiscall; tail `jmp ~CModeStandBase` 0x0073D860.
// Identity (proven, two sources): the only caller is the scalar deleting destructor 0x00740400, slot 0 of vtable 0x01267D10
//   (RTTI .?AVCModeJackOfBladesFloat@NCreatureMode@@ : CModeStandBase : CTCCreatureModeManager::CModeBase; the vtable is stored by the
//   constructor at 0x0074035B); FableWin.pdb ??1CModeJackOfBladesFloat@NCreatureMode@@UAE@XZ (0x024BAEF0). It stores no vtable of its own, so it is
//   the compiler-generated destructor. Members (Ego_r.pdb, no STL container, so the offsets are retail's): Filter
//   (CAnimFilterOfGroup) +0x68, PEmitter (CIntelligentPointer<CThing>) +0x74, PEmitter2 (CIntelligentPointer<CThing>) +0x7C; sizeof 0x84.
//   The catalog label "_Dest_val<std::allocator<CMacro>,CMacro>" is propagated and wrong. Byte-near-twins 0x00741390 (~CModeScreamerAggressive) / 0x008AC4D0 (~CModeScreamerSuperAttack) are
//   other classes' implicit destructors (each named from its own ??_G / vtable; three symbols).
// Callees: ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10 (twice), ??1CCharString@@QAE@XZ 0x0099EAE0, ??_7CAnimFilterBase@@6B@
//   0x0122FFCC (the inline ~CAnimFilterBase store), ??1CModeStandBase@@UAE@XZ 0x0073D860 (tail).
// Unit (account C, 2026-12-25): the file of the constructor 0x00740340, whose object emits the class table and with it this function (no code of its own).
#include "../src/compiled/00/74/NCreatureModeCModeJackOfBladesFloat_CModeJackOfBladesFloat_00740340.cpp"
