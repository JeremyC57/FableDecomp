// NScript::CQ_HeroSoulsGuildmasterScript::CMuteGuardOutsideWoods::Main() -- a mute guard outside the Guildmaster's woods: alive filter on Me, scripted control (priority 4, retried each frame), then idle until the hero hits him (directly, or with any special ability but number 14) or the outside-wood guards are already attacking; then raise the attack flag, target the hero and drop scripted control
// Leaf: ?Main@CMuteGuardOutsideWoods@CQ_HeroSoulsGuildmasterScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first); MsgIsHitBySpecialAbilityFrom takes EHeroAbility (slot 41, 0x004AAD20: ?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z in Ego_r.pdb and FableWin.pdb); the literal 14 is HERO_ABILITY_HEAL_LIFE_SPELL (engine/EHeroAbility.h, Ego_r enum); engine/EHeroAbility.h included (Ego_r enum EHeroAbility).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D86150, 563 bytes (+ int3 padding); entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840, SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30,
//   CBaseObject ctor 0x0099A380, the scripted-thing handle's IsValid 0x00CD23B9 / Release 0x00CD2770 / dtor 0x007E74D0,
//   CCharString 0x0099EBF0 / 0x0099EAE0; CScriptThing slots 21 MsgIsHitBy, 41 MsgIsHitBySpecialAbilityFrom, 42
//   MsgIsHitByAnySpecialAbilityFrom; GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 451
//   GiveThingBestEnemyTarget. String "SCRIPT_NAME_HERO" 0x0125D1C8.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (CQ_HeroSoulsGuildmasterScript: OutsideWoodGuardsAttack
//   PDB +0x5f = retail +0x4b, as in the landed CGuardInWoods::Main 0x00D864B0), PMasterData +0x18. Models from the landed
//   CBRIAR_ROSE_IMPOSTER::Main 0x00D81820.
// Shape: the wait condition owns three conditional CCharString temporaries (flag word in ebx, destroyed in reverse) and is
//   materialised as a bool before the branch.
// Naming wave 35: identity reg 00d84e8f "MuteGuardOutsideWoods" in 00d84d60; Alloc 00d86080; vtable 012d4b9c slot 1; PDB ?Main@CMuteGuardOutsideWoods@CQ_HeroSoulsGuildmasterScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CMuteGuardOutsideWoods::Main (wave3/labels_alloc.tsv); PDB ?Main@CMuteGuardOutsideWoods@CQ_HeroSoulsGuildmasterScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CMuteGuardOutsideWoods@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_HeroSoulsGuildmasterScript moved into NScript); same bytes.
namespace NScript { class CPredicateBase; }
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};
#define FABLE_RETAIL_NSCRIPT
#include "engine/EHeroAbility.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
void operator delete(void* p);                         // 0x00BFE9BC (MSVCR71)
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#include "engine/CPredicateBase.h"
namespace NScript {
class CIsThingAlive : public NScript::CPredicateBase { public:                                 // vtable 0x012C32F0: a predicate holding a script thing
    CScriptThing m_thing;                              // +0x04
    CIsThingAlive(const CScriptThing& thing) : m_thing(thing) { }
    virtual bool operator()() const;
    virtual CPredicateBase* Clone() const;
    virtual ~CIsThingAlive() { }
};
}
using NScript::CIsThingAlive;
class CEntityScriptBase { public:                             // retail 0x14 bytes
    virtual void v00();
    CGameScriptInterface* Game;                        // +0x04
    CScriptThing          Me;                          // +0x08
    bool IsActiveThreadTerminating() const;            // 0x00F35B30
public:
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
};
namespace NScript {
class CQ_HeroSoulsGuildmasterScript {
public:
    unsigned char _pad[0x48];
    bool PlayedBriarCS;                                // +0x48
    bool PlayedGuildMasterCS;                          // +0x49
    bool PlayedGuildCS;                                // +0x4a
    bool OutsideWoodGuardsAttack;                      // +0x4b
public:
    class CMuteGuardOutsideWoods;    // the entity class below (naming wave 35)
};
}
using NScript::CQ_HeroSoulsGuildmasterScript;
namespace NScript {
class CQ_HeroSoulsGuildmasterScript::CMuteGuardOutsideWoods : public CEntityScriptBase {
public:
    CQ_HeroSoulsGuildmasterScript* ParentClass;        // +0x14
    void*                          PMasterData;        // +0x18
private:
    virtual void Main();                          // PDB ?Main@CMuteGuardOutsideWoods@CQ_HeroSoulsGuildmasterScript@NScript@@EAEXXZ
};
}

void NScript::CQ_HeroSoulsGuildmasterScript::CMuteGuardOutsideWoods::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (scripted.IsValid())
        scripted.Release();
    while (!Game->StartScriptingEntity(Me, scripted, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    while (!(Me.MsgIsHitBy("SCRIPT_NAME_HERO")
             || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                 && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))
             || ParentClass->OutsideWoodGuardsAttack)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    ParentClass->OutsideWoodGuardsAttack = true;
    Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
    if (scripted.IsValid())
        scripted.Release();
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}