// CDoor::Main -- open while the hero's hand lamp is lit; close when extinguished, until termination
// Actual CScriptThing/CGameScriptInterface headers. Predicate CIsThingAlive nativeVT012C32F0, copy4ABE90,dtorE241B0.
// Game native slots confirmed in cgsi_slots_aligned.tsv and retail dispatch:7 NewScriptFrame,185 IsHeroHandLampLit,425 OpenDoor,426 CloseDoor.
// SetPredicateF35B10; IsActiveThreadTerminatingF35B30. Native278 bytes.
// Leaf: ?Main@CDoor@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Naming wave 27 (family main, DECISIONS_W26 D1): Ego_r.pdb / FableWin.pdb nest the entity in its script class and spell
//   Main a private virtual (?Main@CDoor@CPersonalScript_EmptyScript@NScript@@EAEXXZ); the local CEntityScriptBase carries the retail slot list of vtable 0x012C3224
//   (engine/CEntityScriptBase.h). Was: ?Main@CDoor@@QAEXXZ (not nested), the vptr a `void* VTable` member.
// Naming wave 26 (family pred): CEntityScriptBase is the global PDB class (Ego_r.pdb / FableWin.pdb) with
//   ?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z 0x00F35B10 and the const
//   ?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ 0x00F35B30; the predicate parameter is an NScript::CPredicateBase.
//   Was: SetPredicate declared on CDoor (?SetPredicate@CDoor@@...), which cast `this` to CEntityScriptBase for the accessor.
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#include "engine/CEmptyData.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0){}else for
#endif

#include "engine/CPersonalScript_EmptyScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }   // 0x00E241B0
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts made the predicate before this Main; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
inline void NScript::CPersonalScript_EmptyScript::CDoor::Main(){
 // Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
 {
     NScript::CIsThingAlive alive(Me);
     SetPredicate(alive);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
 }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
 Game.NewScriptFrame();if(IsActiveThreadTerminating())return;
 while(!IsActiveThreadTerminating()){
  while(!Game.IsHeroHandLampLit()){Game.NewScriptFrame();if(IsActiveThreadTerminating())return;}
  if(IsActiveThreadTerminating())return;
  Game.OpenDoor(Me);
  while(Game.IsHeroHandLampLit()){Game.NewScriptFrame();if(IsActiveThreadTerminating())return;}
  if(IsActiveThreadTerminating())return;
  Game.CloseDoor(Me);Game.NewScriptFrame();
 }
}

inline NScript::CPersonalScript_EmptyScript::CDoor::CDoor(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(parent.Game, me), ParentClass(parent)
{
    PMasterData = static_cast<CEmptyData*>(data);
}
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CPersonalScript_EmptyScript::CDoor::Alloc(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CDoor(parent, data, me));
}

// Fidelity: scaffolding, not retail. In retail CPersonalScript_EmptyScript::RegisterMain takes the address of Alloc; here this helper does.
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *EntityFactory)(NScript::CPersonalScript_EmptyScript&, CScriptDataBase*, const CScriptThing&);
EntityFactory ReferenceEntity() { return &NScript::CPersonalScript_EmptyScript::CDoor::Alloc; }
}
