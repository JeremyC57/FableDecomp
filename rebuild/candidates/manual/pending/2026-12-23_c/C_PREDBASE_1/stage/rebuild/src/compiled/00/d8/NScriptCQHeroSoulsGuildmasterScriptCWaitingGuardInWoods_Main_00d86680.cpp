// NScript::CQ_HeroSoulsGuildmasterScript::CWaitingGuardInWoods::Main() -- a guard waiting in the Guildmaster's woods: alive filter on Me, scripted control (priority 4, retried each frame), wait for the guildmaster cutscene flag, put a small red orb on the mini-map, then idle until the distance stage is reached, the hero hits him (directly, or with any special ability but number 14) or the hero comes close (or within the outer range while he is on screen); then target the hero and idle forever
// Leaf: ?Main@CWaitingGuardInWoods@CQ_HeroSoulsGuildmasterScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D86680, 762 bytes (+ int3 padding); entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840, SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30,
//   CBaseObject ctor 0x0099A380, the scripted-thing handle's IsValid 0x00CD23B9 / Release 0x00CD2770 / dtor 0x007E74D0,
//   CCharString 0x0099EBF0 / 0x0099EAE0, IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall); CScriptThing slots 6
//   GetPosition, 21 MsgIsHitBy, 41 MsgIsHitBySpecialAbilityFrom, 42 MsgIsHitByAnySpecialAbilityFrom; GameCalls slots 7
//   NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 350 MiniMapAddMarker, 421 IsCameraPosOnScreen, 451
//   GiveThingBestEnemyTarget. Strings "HUD_ORB_RED_SMALL" 0x012D4BF0, "SCRIPT_NAME_HERO" 0x0125D1C8; pGlobalScriptDef 0x0143E90C.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (CQ_HeroSoulsGuildmasterScript: PlayedGuildMasterCS
//   PDB +0x5d = retail +0x49, DistanceReached PDB +0x68 = retail +0x54; the 0x14 shift of the landed sibling
//   CMuteGuardOutsideWoods::Main 0x00D86150), PMasterData +0x18. The two CScriptDef longs at retail +0xc94 / +0xc98 are the
//   guildmaster-woods guard ranges (HS_GM* block of the PDB; exact names not provable from the bytes, named descriptively).
// Shape: the sibling's model; the wait condition owns three conditional CCharString temporaries (flag word in ebx,
//   destroyed in reverse) and is materialised as a bool before the branch.
// Naming wave 35: identity reg 00d84f6b "WaitingGuardInWoods" in 00d84d60; Alloc 00d86560; vtable 012d4bd4 slot 1; PDB ?Main@CWaitingGuardInWoods@CQ_HeroSoulsGuildmasterScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CWaitingGuardInWoods::Main (wave3/labels_alloc.tsv); PDB ?Main@CWaitingGuardInWoods@CQ_HeroSoulsGuildmasterScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CWaitingGuardInWoods@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_HeroSoulsGuildmasterScript moved into NScript); same bytes.
namespace NScript { class CPredicateBase; }
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"                              // CCharString (agentNF60: was a local stand-in)
#include "engine/C3DVector.h"
class CScriptThing { public:                                  // 12 bytes, vtable 0x01238C8C
    virtual void s000();   // slot 0 (+0x0)
    virtual void s001(); virtual void s002(); virtual void s003(); virtual void s004(); virtual void s005(); virtual const C3DVector& GetPosition() const;   // slot 6 (+0x18)
    virtual void s007(); virtual void s008();
    virtual void s009(); virtual void s010(); virtual void s011(); virtual void s012(); virtual void s013(); virtual void s014(); virtual void s015(); virtual void s016();
    virtual void s017(); virtual void s018(); virtual void s019(); virtual void s020();
    virtual bool MsgIsHitBy(const CCharString& name) const;   // slot 21 (+0x54)
    virtual void s022(); virtual void s023(); virtual void s024(); virtual void s025(); virtual void s026(); virtual void s027(); virtual void s028(); virtual void s029();
    virtual void s030(); virtual void s031(); virtual void s032(); virtual void s033(); virtual void s034(); virtual void s035(); virtual void s036(); virtual void s037();
    virtual void s038(); virtual void s039(); virtual void s040();
    virtual bool MsgIsHitBySpecialAbilityFrom(long ability, const CCharString& name) const;   // slot 41 (+0xa4)
    virtual bool MsgIsHitByAnySpecialAbilityFrom(const CCharString& name) const;   // slot 42 (+0xa8)
    void* PImp_Data;                                   // +0x04
    void* PImp_Info;                                   // +0x08
    CScriptThing(const CScriptThing& other);           // 0x004ABE90
    virtual ~CScriptThing();                                   // 0x004AA840
};
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/CCountedPointer.h"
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
    bool GiveWarningCutscene;                          // +0x4c
    long GuardInWoodsCount;                            // +0x50
    long DistanceReached;                              // +0x54
public:
    class CWaitingGuardInWoods;      // the entity class below (naming wave 35)
};
}
using NScript::CQ_HeroSoulsGuildmasterScript;
// agentNF60: the local CScriptDef model named these members descriptively; engine/CScriptDef.h (Ego_r / FableWin names at the
//   retail offsets) names them: GuildmasterWoodsGuardOuterDistance -> HS_GMLongDistance (+0xc94), GuildmasterWoodsGuardInnerDistance -> HS_GMGuardDistance (+0xc98).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF

namespace NScript {
class CQ_HeroSoulsGuildmasterScript::CWaitingGuardInWoods : public CEntityScriptBase {
public:
    CQ_HeroSoulsGuildmasterScript* ParentClass;        // +0x14
    void*                          PMasterData;        // +0x18
private:
    virtual void Main();                          // PDB ?Main@CWaitingGuardInWoods@CQ_HeroSoulsGuildmasterScript@NScript@@EAEXXZ
};
}

void NScript::CQ_HeroSoulsGuildmasterScript::CWaitingGuardInWoods::Main()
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
    while (!ParentClass->PlayedGuildMasterCS) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    Game->MiniMapAddMarker(Me, "HUD_ORB_RED_SMALL");
    while (ParentClass->DistanceReached != 2
           && !Me.MsgIsHitBy("SCRIPT_NAME_HERO")
           && (!Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
               || Me.MsgIsHitBySpecialAbilityFrom(14, "SCRIPT_NAME_HERO"))
           && !IsDistanceBetweenThingsUnder(Me, Game->GetHero(), (float)pGlobalScriptDef->HS_GMGuardDistance)
           && (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), (float)pGlobalScriptDef->HS_GMLongDistance)
               || !Game->IsCameraPosOnScreen(Me.GetPosition()))) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    if (scripted.IsValid())
        scripted.Release();
    Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}