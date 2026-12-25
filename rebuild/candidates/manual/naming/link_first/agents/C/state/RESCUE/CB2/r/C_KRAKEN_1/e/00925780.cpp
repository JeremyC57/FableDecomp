// CCreatureAction_KrakenHighAttackLoop::CCreatureAction_KrakenHighAttackLoop(CThingCreatureBase&, CThing&, long, bool) -- base CCombatActionBase(creature, target, 150, CSoundPair()), the two settings, animation "ATTACK_HIGH_LOOP"
// Leaf: ??0CCreatureAction_KrakenHighAttackLoop@?A0xe2035276@@QAE@AAVCThingCreatureBase@@AAVCThing@@J_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00925780, length 115 bytes (+ int3 padding). Vtable 0x0129107C (RTTI
// `?A0x29922355::CCreatureAction_KrakenHighAttackLoop`: the class lives in an anonymous namespace of the kraken TU).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) @ 0x00857F30,
// CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCombatActionBase::SetCombatAnimation @ 0x008574D0, CCharString::~CCharString @ 0x0099EAE0.
// Shape: the zeroed sound pair is built by its inline constructor (register-zeroed frame words, landed 0x008CBD50); both settings are
// initialiser-list members (the long at +0x118 is stored before the vtable, the byte at +0x114 after it); the name is a scoped local.
// Names: the class is defined in `namespace { }` (RTTI `.?AVCCreatureAction_KrakenHighAttackLoop@?A0x29922355@@`; the
//   name sets hold `??0CCreatureAction_KrakenHighAttackLoop@?A0x...@@QAE@AAVCThingCreatureBase@@AAVCThing@@J_N@Z`, so the
//   owner and thing arrive by reference and every class mangles V). Callee signatures follow the same name sets.
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
