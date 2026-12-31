// NScript::CV_RockTrollFirstEncounterScript::CRTFE_Sparrow::Main() -- acquire scripting ownership and await parent flag or termination
// Leaf: ?Main@CRTFE_Sparrow@CV_RockTrollFirstEncounterScript@NScript@@EAEXXZ
// Retail00EC46B0,259 bytes. RegistrationEC3D93 names RTFE_Sparrow; factoryEC45C0
// installs nativeVT012F16E0. PDB corroborates NScript::CV_RockTrollFirstEncounterScript::CRTFE_Sparrow.
// Actual Thing, Game, Resource and BaseObject headers; named full-width PMFs for verified slots7/8.
// Naming wave 26 (family pred): CEntityScriptBase is the global PDB class (Ego_r.pdb / FableWin.pdb) with
//   ?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z 0x00F35B10 and the const
//   ?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ 0x00F35B30; the predicate parameter is an NScript::CPredicateBase.
//   Was: SetPredicate declared on the entity class (?SetPredicate@CRTFE_Sparrow@@...).
// Naming wave 35: identity reg 00ec3d93 "RTFE_Sparrow" in 00ec3d40; Alloc 00ec45c0; vtable 012f16e0 slot 1; PDB ?Main@CRTFE_Sparrow@CV_RockTrollFirstEncounterScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was CVtable_012f16e0::vfunc_1 (wave3/labels_alloc.tsv); PDB ?Main@CRTFE_Sparrow@CV_RockTrollFirstEncounterScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CVtable012F16E0@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); class CVtable012F16E0 renamed CRTFE_Sparrow); same bytes.
#ifndef FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_NSCRIPT
#endif
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "fable_compiler.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"   // ctor expanded in Main (calls 0x0099A380), dtor 0x007E74D0 called
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/EScriptAIPriority.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
// Parent flag meaning remains inferred/unknown; only its native offset is asserted.
struct NativeParent {unsigned char UnrecoveredPrefix[0x4c];bool ScriptFlag;};
namespace NScript {
class CV_RockTrollFirstEncounterScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CRTFE_Sparrow;
};
}
using NScript::CV_RockTrollFirstEncounterScript;
namespace NScript {
class CV_RockTrollFirstEncounterScript::CRTFE_Sparrow : public CEntityScriptBase {
public:NativeParent* Parent;void* Master;
private:
    virtual void Main();                          // PDB ?Main@CRTFE_Sparrow@CV_RockTrollFirstEncounterScript@NScript@@EAEXXZ
    virtual void Init();
    virtual void OnPredicateFail();
public:
    virtual CScriptBase* GetParentScript() const;
};
}
typedef NScript::CV_RockTrollFirstEncounterScript::CRTFE_Sparrow CRTFE_Sparrow;    // global spelling used below
#ifdef _MSC_VER
FABLE_STATIC_ASSERT(offsetof(CRTFE_Sparrow,Parent)==0x14);
FABLE_STATIC_ASSERT(offsetof(NativeParent,ScriptFlag)==0x4c);
#endif
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_RockTrollFirstEncounterScript::CRTFE_Sparrow::Main(){
 {NScript::CIsThingAlive p(Me);SetPredicate(p);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
 }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
 Game->NewScriptFrame();if(IsActiveThreadTerminating())return;
 CScriptGameResourceObjectScriptedThingBase resource;
 if(resource.IsValid())resource.Release();
 while(!Game->StartScriptingEntity(Me,resource,(EScriptAIPriority)4)){Game->NewScriptFrame();if(IsActiveThreadTerminating())return;}
 if(!IsActiveThreadTerminating()){
  while(!Parent->ScriptFlag){Game->NewScriptFrame();if(IsActiveThreadTerminating())return;}
  IsActiveThreadTerminating();
 }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_RockTrollFirstEncounterScript::CRTFE_Sparrow& other) { return new NScript::CV_RockTrollFirstEncounterScript::CRTFE_Sparrow(other); }
}
