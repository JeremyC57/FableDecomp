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
// Inline-budget: #pragma inline_depth(1) round the constructor and the destructor of the filter CIsThingConscious -- retail calls 0x004ABE90 and 0x004AA840 there and expands the copy at the by-value call; plain inline and /d2inlT20 to 145, /d2inlS5 to 25 do not split them so.
// Model (2026-12-22, kit B_DELDTOR_4): CScriptThing, CIsThingConscious, the scripted-thing handle and the game interface come from their shared headers (was a row-local model of CScriptThing over a flattened header, and calls through a union of member pointers). The table 0x01238C8C has all 79 slots, 0x01231710 is CBaseClass's.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"                        // vtable 0x01238C8C (was a row-local ScriptMethods model over a flattened header)
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }   // 0x004ABE90, expanded at the by-value call site
inline CScriptThing::~CScriptThing() { }                // 0x004AA840, expanded in the deleting destructor 0x004AB170
#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#include "engine/CIsThingConscious.h"
#pragma inline_depth(1)
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }   // the copy 0x004ABE90 is called here
inline NScript::CIsThingConscious::~CIsThingConscious() { }                                          // the destructor 0x004AA840 is called here
#pragma inline_depth()
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterface.h"
class CEntityScriptBase { public:                       // retail 0x14 bytes
    virtual void e00();
    CGameScriptInterface* Game;                         // +0x04
    CScriptThing          Me;                           // +0x08
    bool IsActiveThreadTerminating() const;             // 0x00F35B30
    void SetPredicate(const NScript::CPredicateBase&);  // 0x00F35B10
};
namespace NScript {
class CQ_GuildTrainingScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CSpeedFriend;
};
class CQ_GuildTrainingScript::CSpeedFriend : public CEntityScriptBase {
public:
    CQ_GuildTrainingScript* ParentClass;                // +0x14
    void*                   PMasterData;                // +0x18
private:
    virtual void Main();                          // PDB ?Main@CSpeedFriend@CQ_GuildTrainingScript@NScript@@EAEXXZ
};
}

void NScript::CQ_GuildTrainingScript::CSpeedFriend::Main()
{
    {
        CIsThingConscious filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (scripted.IsValid())
        scripted.Release();
    while (!Game->StartScriptingEntity(Me, scripted, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->SetIsPushableByHero(Me, false);
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}
