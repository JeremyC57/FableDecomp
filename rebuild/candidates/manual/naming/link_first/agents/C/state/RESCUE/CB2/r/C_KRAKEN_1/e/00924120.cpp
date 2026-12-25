// CCreatureAction_KrakenLowAttackInto::PerformAction() -- start the kraken's low attack beam and switch on its head tracking
// Leaf: ?PerformAction@CCreatureAction_KrakenLowAttackInto@?A0xe2035276@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00924120, length 91 bytes (+ int3 padding), vtable slot 3 of 0x01290B0C
// (RTTI `?A0x29922355::CCreatureAction_KrakenLowAttackInto`, anonymous namespace of the kraken TU; FableWin.pdb names
// ?PerformAction@CCreatureAction_KrakenLowAttackInto@?A0xe2035276@@UAEXXZ).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature at +8), CVectorMap::LowerBound @ 0x0040F020 (the inlined
// GetInterface for type 0xe2 = CTCKraken, bit 2 of the bitset byte at +0x3c), CTCKraken::StartLowAttackBeam @ 0x007FC7A0
// (manifest says StartHighAttackBeam: that is 0x007FC7D0; this one scales CKrakenDef::DelayBeforeLowBeam +0x4c and sets mode 4).
// Shape: the UNCHECKED out-parameter lookup in an inline accessor (the absent arm reads the uninitialised out pointer = the
// shared key word); the component stays in esi for both the call and the HeadTrackTarget store, so both arms duplicate the tail.
// Layout: CTCKraken retail HeadTrackTarget +0x51 (Ego_r.pdb +0x61: the two std::list members are 4 bytes smaller each in retail).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
