// CCreatureAction_KrakenLowAttackLoop::FinishAction() -- base FinishAction; while the target lives and loops remain (CKrakenDef::LowStrikeAttackLoops), queue the next low-attack loop (jumping to the last two loops when the action was cut short, ending the attack beam on the second-last), else queue the low-attack out-of animation
// Leaf: ?FinishAction@CCreatureAction_KrakenLowAttackLoop@?A0x29922355@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00924520, 334 bytes, thiscall, plain `ret` (virtual).
// Identity (proven): RTTI vtable 0x01290C64 (.?AVCCreatureAction_KrakenLowAttackLoop@?A0x29922355@@) slot 4 = FinishAction
//   (slot 4 of every CCreatureActionBase vtable); Ego_r.pdb ?FinishAction@CCreatureAction_KrakenLowAttackLoop@?A0xe2035276@@UAEXXZ
//   (donor 0x009477D0). The catalog's "vfunc_4" is that slot. The anonymous-namespace hash differs per build (retail RTTI
//   ?A0x29922355): the Leaf line has that one.
// Callees: CCreatureActionBase::FinishAction 0x00694430, CBaseIntelligentPointer::GetPItem 0x00A01B50, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound
//   0x0040F020 (inline CThing::GetTC<CTCKraken>, TC_KRAKEN = 0xE2), CTCKraken::EndAttackBeam 0x007FC800, the anonymous-namespace ctors
//   CCreatureAction_KrakenLowAttackLoop(CThingCreatureBase&, CThing&, long, bool) 0x009255E0 and
//   CCreatureAction_KrakenLowAttackOutOf(CThingCreatureBase&) 0x00925680 (Ego_r / FableWin), CThingCreatureBase::
//   SetCurrentAction(const CCreatureActionBase&) 0x006644F0, CCombatActionBase::~CCombatActionBase 0x0062E900.
// Shape: CThing::GetTC<CTCKraken>(&kraken) (Ego_r `??$GetTC@VCTCKraken@@@CThing@@QAE_NPAPAVCTCKraken@@@Z`, inline) with its
//   result ignored (retail reads the uninitialised slot when the kraken TC is missing). GetTC passes the interface key to
//   LowerBound as a temporary, compares the found key against the constant and keeps a reference to the map (&Components in
//   edi): the key temporary then shares the kraken slot [esp+10h] by lifetime (2026-10-28 retry; a named key or key copy is a
//   scoped local with its own slot, frame 0x124); the new action is a temporary bound to SetCurrentAction's reference (one 0x11C-byte
//   frame slot for either), destroyed through the implicit derived destructor (direct ~CCombatActionBase call).
// Layout: LowAttackLoop Interrupt +0x114 / LoopNum +0x118 (Ego_r +0x12C / +0x130); CCombatActionBase PTarget +0xA8;
//   CCreatureActionBase TotalTime +0x10 / FramesRunning +0x1C; CTCKraken PKrakenDef +0x0C; CKrakenDef LowStrikeAttackLoops
//   +0x40 (Ego_r +0x40; the high-attack sibling 0x00924930 reads HighStrikeAttackLoops +0x44).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
