// CCreatureAction_DragonFireBlastForward::CCreatureAction_DragonFireBlastForward(CThingCreatureBase& creature, CThing& target) -- the base constructor with both arguments, then this class's vtable
// Leaf: ??0CCreatureAction_DragonFireBlastForward@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953750, 32 bytes (+ int3 padding), thiscall, `ret 8`. Vtable 0x012940E4.
// Identity (proven): CCreatureAction_DragonFireBlastForward::CCreatureAction_DragonFireBlastForward(CThingCreatureBase& creature, CThing& target); evidence: the stored vtable 0x012940E4's RTTI is CCreatureAction_DragonFireBlastForward (<- CCreatureAction_DragonFireBlastBase <- CCombatActionBase <- CCreatureActionBase); the base call 0x00953630 stores CCreatureAction_DragonFireBlastBase's vtable 0x01293F9C; built by CAIStateGroup_JackDragon::UpdateHover 0x00951FB0; FableWin.pdb ??0CCreatureAction_DragonFireBlastForward@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z.
// Label: the manifest's "CDrawAutoPickups" is propagated (family J100: five byte-identical two-argument forwarding constructors;
//   retail has no identical-code folding).
// Callees: CCreatureAction_DragonFireBlastBase::CCreatureAction_DragonFireBlastBase(CThingCreatureBase&, CThing&) 0x00953630.
// Layout: the base 0x00953630 builds the CCombatActionBase part, stores its own vtable 0x01293F9C and constructs its CIntelligentPointer PShot (+0x114). Local polymorphic partial views (the engine headers of this chain, where they exist, are Ego_r layouts
//   with the vptr as a data word); the class adds no members.
// Body: written in the class: FableWin.pdb has it in ai_state_group_dragon.obj and the ordinary functions of the class in combat_action_dragon.obj; in Fable.exe it stands in one run with the class-body functions of the dragon actions (0x00953200 to 0x00953880) and in front of their deleting destructors; 0x00951FB0 calls it once and has it expanded in place once.
// Unit (account C, 2026-12-25): the deleting destructor of the class, whose object makes this function too (no code of its own).
#include "../src/compiled/00/95/CCreatureActionDragonFireBlastForward_scalardeletingdestructor_00953a00.cpp"
