// NCreatureMode::CModeScorpionKingTailPlunge::~CModeScorpionKingTailPlunge() -- implicit destructor: PDustTrailEmitter, PTailEmitter, PTarget, the Filter (Group string + CAnimFilterBase vtable reset), then ~CModeStandBase
// Leaf: ??1CModeScorpionKingTailPlunge@NCreatureMode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E37C0, 59 bytes (+ int3 padding to 0x008E3800), thiscall; tail `jmp ~CModeStandBase`
//   0x0073D860.
// Identity (proven, two sources): the only caller 0x008E37A3 is the scalar deleting destructor 0x008E37A0, slot 0 of vtable
//   0x01285860 (RTTI .?AVCModeScorpionKingTailPlunge@NCreatureMode@@ : CModeStandBase : CTCCreatureModeManager::CModeBase);
//   FableWin.pdb ??1CModeScorpionKingTailPlunge@NCreatureMode@@UAE@XZ (0x02853510, right after ??_G 0x028534D0). It stores no
//   vtable of its own: the compiler-generated destructor. Ego_r.pdb members (offsets are retail's): RecoveryCount +0x68,
//   DustEffectCounter +0x6C, SpikeTime +0x70, SpikeDecisionTime +0x74, Filter +0x78, PCreature +0x84, bRecovering +0x88,
//   TargetPos +0x89, TailPos +0x95 (C3DVector, 1-aligned), PTarget +0xA1, PTailEmitter +0xA9, PDustTrailEmitter +0xB1 (odd
//   offsets: the CIntelligentPointer type is 1-packed); sizeof 0xBC. The catalog label
//   "CAIStateGroup_CarryCrateAndFollow::~CAIStateGroup_CarryCrateAndFollow" is propagated and wrong. Byte-near-twin 0x008E3720 is
//   ~CModeJackOfBladesFlash (own ??_G 0x008E3700, vtable 0x012857A8): two symbols.
// Callees: ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10 (x3), ??1CCharString@@QAE@XZ 0x0099EAE0, ??_7CAnimFilterBase@@6B@ 0x0122FFCC,
//   ??1CModeStandBase@@UAE@XZ 0x0073D860 (tail).
// Unit (account C, 2026-12-25): the file of the constructor 0x008D81F0, whose object emits the class table and with it this function (no code of its own).
#include "../src/compiled/00/8d/NCreatureModeCModeScorpionKingTailPlunge_CModeScorpionKingTailPlunge_008d81f0.cpp"
