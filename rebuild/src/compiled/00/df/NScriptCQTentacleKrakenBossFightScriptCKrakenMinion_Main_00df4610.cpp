// NScript::CQ_TentacleKrakenBossFightScript::CKrakenMinion::Main() -- kraken minion entity script: register the alive-filter, run a frame, then (unless done) keep trying to start scripting Me at priority 3, add the "HUD_ORB_QUEST_CORE" minimap marker and give Me the hero as its best enemy target
// Leaf: ?Main@CKrakenMinion@CQ_TentacleKrakenBossFightScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DF4610, 281 bytes (+ int3 padding). Entity-script slot 1 (Main).
// Callees: CScriptThing copy ctor 0x004ABE90 / dtor 0x004AA840 (NScript::CIsThingConscious filter, vtable 0x012C2FE8), filter registration
//   0x00F35B10 / IsDone 0x00F35B30 on `this` (propagated manifest labels), CBaseObject ctor 0x0099A380 (labelled
//   CBaseIntelligentPointer), the scripted-thing handle's IsValid 0x00CD23B9 / Release 0x00CD2770 / dtor 0x007E74D0
//   (labels HasPhysicsMesh / Clear / ~CScriptGameResourceObjectMovieBase are propagated), CCharString 0x0099EBF0 / 0x0099EAE0,
//   CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 350 MiniMapAddMarker,
//   451 GiveThingBestEnemyTarget.
// Shape: the landed CFH_BriarRose / CV_ChickenKickingScript models: the handle is a 0x10-byte local (out-of-line base ctor,
//   own vtable store, PImp words zeroed through eax, out-of-line dtor on every exit after its construction); the start loop is
//   `while (!Start(...)) { NewScriptFrame(); if (IsActiveThreadTerminating()) return; }` (rotated); the marker name is an implicit conversion.
// Naming wave 35: identity reg 00df4289 "KrakenMinion" in 00df4240; Alloc 00df4520; vtable 012de590 slot 1; PDB ?Main@CKrakenMinion@CQ_TentacleKrakenBossFightScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CKrakenMinion::Main (wave3/labels_alloc.tsv); PDB ?Main@CKrakenMinion@CQ_TentacleKrakenBossFightScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CKrakenMinion@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_TentacleKrakenBossFightScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CIsThingConscious.h"
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
namespace NScript {
class CQ_TentacleKrakenBossFightScript::CKrakenMinion : public CEntityScriptBase {   // 0x1c bytes
public:
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_TentacleKrakenBossFightScript& ParentClass;   // +0x14
    CQ_SunnyvaleMasterData* PMasterData;   // +0x18
private:
    virtual void Init();
    virtual void OnPredicateFail();
    virtual void Main();
};
}

void NScript::CQ_TentacleKrakenBossFightScript::CKrakenMinion::Main()
{
    {
        NScript::CIsThingConscious filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase handle;
    if (handle.IsValid())
        handle.Release();
    while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_HIGH)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (!IsActiveThreadTerminating()) {
        Game->MiniMapAddMarker(Me, "HUD_ORB_QUEST_CORE");
        Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
    }
}
