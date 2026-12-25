// CCreatureAction_DragonBurninateInto::CCreatureAction_DragonBurninateInto(CThingCreatureBase& creature, std::vector<C3DVector>& movement_points, C3DVector& previous_point, float burn_start, float burn_stop, C3DVector& flame_start_pos, C3DVector& flame_end_pos) -- base CCombatActionBase(creature, 250, the creature's "SWORD_SWING" sound pair), then the flight path, burn window and flame end points
// Leaf: ??0CCreatureAction_DragonBurninateInto@@QAE@AAVCThingCreatureBase@@AAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAVC3DVector@@MM22@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009537B0, length 208 bytes, `ret 1Ch`. Vtable 0x01294374.
// Identity: Ego_r.pdb / FableWin.pdb ??0CCreatureAction_DragonBurninateInto@@QAE@AAVCThingCreatureBase@@AAV?$vector@..@std@@AAVC3DVector@@MM22@Z
//   (engine/CCreatureAction_DragonBurninateInto.h retail branch); the probed caller binds it.
// Callees: CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0 ("SWORD_SWING" @ 0x0127AC80), CCombatActionBase::GetSoundPair 0x008561A0
//   (`__fastcall`, CSoundPair by hidden pointer), CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&)
//   0x00858030, std::vector<C3DVector> copy constructor 0x006F0810.
// Shape: the literal is an implicit CCharString temporary built before the base arguments and destroyed after the base call;
//   init-list members in declaration order (C3DVector's memberwise user copy ctor; floats copied as dwords).
// Unit (account C, 2026-12-25): the file of its one caller 0x00951430 (CAIStateGroup_JackDragon), which defines this constructor; at HEAD both files defined it.
#include "../src/compiled/00/95/CAIStateGroupJackDragon_IntoGroundSwoop_00951430.cpp"
