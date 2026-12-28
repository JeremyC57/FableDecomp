// NScript::CQ_EndGameFocalSitesScript::CBattleGuard::Main() -- guard stays villager while near hero, then fades out unless terminating.
// Leaf: ?Main@CBattleGuard@CQ_EndGameFocalSitesScript@NScript@@EAEXXZ
// Naming wave 30 (family cst): the invented second view ScriptThingCopy (??1ScriptThingCopy@@QAE@XZ) over the flattened engine/CScriptThing.h is dropped: engine/CScriptThing.h's retail
//   class declares the out-of-line copy 0x004ABE90 and the virtual ~CScriptThing 0x004AA840 itself (Ego_r.pdb / FableWin.pdb
//   ??0CScriptThing@@QAE@ABV0@@Z / ??1CScriptThing@@UAE@XZ)
// Native00D2C530,273 bytes. RegistrationD2B006 stores allocatorD2C430 for BattleGuard; allocation stores VT12CC320 whose Main is D2C530.
// Parent ctorD2A820 is CQ_EndGameFocalSitesScript; PDB nestedMainD36CB0. Predicate12C32F0 is genuine CIsThingAlive (operator()/Clone/dtor).
// Naming wave 35: identity reg 00d2b006 "BattleGuard" in 00d2aa40; Alloc 00d2c430; vtable 012cc320 slot 1; PDB ?Main@CBattleGuard@CQ_EndGameFocalSitesScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was CVtable_012cc320::vfunc_1 (wave3/labels_alloc.tsv); PDB ?Main@CBattleGuard@CQ_EndGameFocalSitesScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CBattleGuard@CQ_EndGameFocalSitesScript@NScript@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (base CEntityScriptBase made polymorphic); nested class fixed in place); same bytes.
// Model: shared headers only (CScriptThing, CEntityScriptBase, CGameScriptInterfaceBase, the CBaseObject-family handle with its implicit
//   destructor, CIsThingAlive). The implicit handle destructor makes the class table's ??_G 0x007E7520 and ~ 0x007E74D0 the home's bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/C3DVector.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include <stdlib.h>
#include "engine/fable_script_fade.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

namespace NScript {
class CQ_EndGameFocalSitesScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CBattleGuard;
};
class CQ_EndGameFocalSitesScript::CBattleGuard : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
    CQ_EndGameFocalSitesScript* ParentClass;            // +0x14
    void* PMasterData;                                  // +0x18
private:
    virtual void Main();                          // PDB ?Main@CBattleGuard@CQ_EndGameFocalSitesScript@NScript@@EAEXXZ
};
}
void NScript::CQ_EndGameFocalSitesScript::CBattleGuard::Main(){
 SetPredicate(NScript::CIsThingAlive(Me));Game->NewScriptFrame();if(IsActiveThreadTerminating())return;
 rand();CScriptGameResourceObjectScriptedThingBase resource;
 {CCharString faction("FACTION_VILLAGERS",-1);Game->EntitySetInFaction(Me,faction);}
 while(IsDistanceBetweenThingsUnder(Me,Game->GetHero(),18.0f)){
  Game->NewScriptFrame();if(IsActiveThreadTerminating())return;
 }
 if(!IsActiveThreadTerminating())FadeOutAndKillEntity(Me,1.0f,true,true);
}
