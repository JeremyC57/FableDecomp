// NScript::CQ_GuildTrainingScript::CSpeedFriend::Main() -- acquire scripting ownership, disable hero pushing, and yield until termination
// Leaf: ?Main@CSpeedFriend@CQ_GuildTrainingScript@NScript@@EAEXXZ
// Retail00D408B0,292 bytes. RegistrationD3C08B names SpeedFriend; factoryD407C0
// installs nativeVT012CDF28. PDB corroborates NScript::CQ_GuildTrainingScript::CSpeedFriend.
// Naming wave 26 (family pred): CEntityScriptBase is the global PDB class (Ego_r.pdb / FableWin.pdb) with
//   ?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z 0x00F35B10 and the const
//   ?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ 0x00F35B30; the predicate parameter is an NScript::CPredicateBase.
//   Was: SetPredicate declared on the entity class (?SetPredicate@CSpeedFriend@@...).
// Naming wave 35: identity Anniversary wave 2026-11-04 (high): vtable 0x012CDF28 slot 1; Anniversary RTTI NScript::CQ_GuildTrainingScript::CSpeedFriend (string-literal match, validated 257/258); PDB name set has the Main member of NScript::CQ_GuildTrainingScript::CSpeedFriend; slot layout from named TLC siblings; function referenced by this vtable only (2026-11-04_anniversary/labels_high.tsv); PDB ?Main@CSpeedFriend@CQ_GuildTrainingScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CVtable012CDF28@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); class CVtable012CDF28 renamed CSpeedFriend); same bytes.
// Inline-budget: inline_depth(1) round the constructor and the destructor of CIsThingConscious. Main calls CScriptThing's copy constructor 0x004ABE90 (0x00D408C7)
//   and ~CScriptThing 0x004AA840 (0x00D408E4) inside the expanded predicate, and copies the by-value argument of SetIsPushableByHero in place.
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingConscious.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/EScriptAIPriority.h"
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
// Parent flag meaning remains inferred/unknown; only its native offset is asserted.
struct NativeParent {unsigned char UnrecoveredPrefix[0x4c];bool ScriptFlag;};
namespace NScript {
class CQ_GuildTrainingScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CSpeedFriend;
};
class CQ_GuildTrainingScript::CSpeedFriend : public CEntityScriptBase {
public:
    NativeParent* Parent; void* Master;
private:
    virtual void Main();
    virtual void Init();
    virtual void OnPredicateFail();
public:
    virtual CScriptBase* GetParentScript() const;
};
}
void NScript::CQ_GuildTrainingScript::CSpeedFriend::Main()
{
    { NScript::CIsThingConscious conscious(Me); SetPredicate(conscious); }
    Game->NewScriptFrame(); if (IsActiveThreadTerminating()) return;
    CScriptGameResourceObjectScriptedThingBase resource;
    if (resource.IsValid()) resource.Release();
    while (!Game->StartScriptingEntity(Me, resource, (EScriptAIPriority)4)) { Game->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
    if (IsActiveThreadTerminating()) return;
    Game->SetIsPushableByHero(Me, false);
    do { Game->NewScriptFrame(); } while (!IsActiveThreadTerminating());
}
