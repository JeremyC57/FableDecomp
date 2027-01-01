// NScript::CV_SwordInTheStoneScript::~CV_SwordInTheStoneScript() -- implicit quest-script destructor: deregister the crowd sword timer, destroy the two crowd-member CScriptThing members in reverse order, then ~CScriptBase
// Leaf: ??1CV_SwordInTheStoneScript@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ED7640, 147 bytes, thiscall, tail jump to ~CScriptBase 0x00CBD510.
// Identity (proven): the sole caller 0x00ED7623 is the scalar deleting destructor 0x00ED7620, slot 0 of the RTTI-less vtable
//   0x012F301C; that vtable is stored only by the ctor 0x00ED4AA0 (the landed CV_SwordInTheStoneScript ctor), whose only caller
//   is the Alloc 0x00ED75F0 (`push 80h ; call new ; ... call 0x00ED4AA0`), stored at 0x00CD968A by the script-registration
//   routine right after the level name "V_SwordInTheStone" (string 0x012C5B20) and the save tag "S_VSITS" (0x012F763C): the
//   class is NScript::CV_SwordInTheStoneScript (the V_<name> + "Script" class of that registration; Ego_r.pdb and FableWin.pdb
//   ??1CV_SwordInTheStoneScript@NScript@@UAE@XZ, ?Alloc@CV_SwordInTheStoneScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@
//   AAVCGameScriptInterfaceBase@@@Z). The body stores no vtable of its own: the dtor is compiler-generated. The catalog label
//   is right; the landed ??_G 0x00ED7620 is a CLandscapeBackgroundPatch stand-in.
// Layout: Ego_r.pdb CV_SwordInTheStoneScript members at retail offsets (CScriptBase 0x40 in retail vs 0x54 in Ego_r: members
//   sit 0x14 lower; CLevelScriptBase<CQ_SunnyvaleMasterData> Game +0x40 / MasterScriptData +0x44, as the ctor stores them):
//   SwordRemovalAttemptCount +0x48, the eight bools +0x4C..+0x53, HeroStrengthPhysique/Toughness/Health +0x54..+0x5C,
//   StatsInitialised +0x60, AttackedByHero +0x61, CrowdMemberPullingCurrent +0x64, CrowdMemberPullingNull +0x70 (CScriptThing,
//   vtable 0x01238C8C), CrowdSwordTimer +0x7C (CTimer); retail size 0x80 (the Alloc's `push 80h`).
// Callees: CTimer::~CTimer inline (engine/CTimer.h: pDSTGame 0x0143E8F8 slot 88 DeregisterTimer), ~CScriptThing
//   inline (vtable store, engine/CCountedPointer.h PImp release: the info block's DeleteFunc, operator delete 0x00BFE9BC),
//   CBaseClass::~CBaseClass 0x0099A2E0, ~CScriptBase 0x00CBD510.
// Option S thin row: the compiler writes this destructor in the unit of the constructor 0x00ED4AA0, included below; no code of its own.
#include "../src/compiled/00/ed/NScriptCVSwordInTheStoneScript_CVSwordInTheStoneScript_00ed4aa0.cpp"
