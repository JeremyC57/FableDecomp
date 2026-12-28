// NScript::CQ_AmbushTradersScript::CAT_Phase3Archer::Main() -- Arena phase-3 archer: alive filter on Me, find "AT_ConvoySpy" and ally it with every live guard of the parent; make it (or the hero) the archer's best enemy target, mark the archer on the minimap, wait for the phase to end, then take scripted control, walk to the nearest REGION_EXIT_POINT and fade out
// Inline-budget: #pragma inline_depth(0) -- four terminate checks (each tried alone: all four are needed). Fable.exe calls the implicit ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0 at every exit; the class table
//   needs the body in sight (??_G 0x007E7520, 87 bytes, has it expanded). Without the pragma Main expands the call there (1180 v 1049 bytes).
// Leaf: ?Main@CAT_Phase3Archer@CQ_AmbushTradersScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F04CC0, 1056 bytes; entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840, CIsThingAlive dtor 0x00E241B0, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CBaseObject ctor 0x0099A380, scripted-thing handle IsValid 0x00CD23B9 /
//   Release 0x00CD2770 / MoveToPosition 0x007E72F0 / dtor 0x007E74D0, CCharString 0x0099EBF0 / 0x0099EAE0,
//   IsDistanceBetweenThingsUnder 0x00CBE2FF, FadeOutAndKillEntity 0x00CBE716; GameCalls slots 7, 8, 70 GetHero,
//   72 GetThingWithScriptName, 81 GetNearestWithDefName, 350 MiniMapAddMarker, 451 GiveThingBestEnemyTarget,
//   597 EntitySetThingAsEnemyOfThing, 599 EntitySetThingAsAllyOfThing.
// Data: "AT_ConvoySpy" 0x012F7CE8, "HUD_ORB_RED_SMALL" 0x012D4BF0, "REGION_EXIT_POINT" 0x012CA510, zero vector 0x0143E8E0.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (phase flags +0x48 / +0x49, guard vector +0xa8).
// Naming wave 35: identity reg 00f0276d "AT_Phase3Archer" in 00f024c0; Alloc 00f04bd0; vtable 012f7e4c slot 1; PDB ?Main@CAT_Phase3Archer@CQ_AmbushTradersScript@NScript@@; refs=1; was under-qualified CAT_Phase3Archer::Main (wave3/labels_alloc.tsv); PDB ?Main@CAT_Phase3Archer@CQ_AmbushTradersScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CAT_Phase3Archer@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes.
// Model: the local classes are replaced by the shared headers. The members of the parent have the names of Ego_r.pdb: QuestFailed +0x48, QuestFinished +0x49, AllBandits +0xa8 (the text above calls it the guard vector).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#include "stlport/fable_containers.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }   // text of 0x004AA980
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
namespace NScript {
// Ego_r.pdb CQ_AmbushTradersScript::CAT_Phase3Archer (0x1c); the overrides are those of the entity table 0x012F7E4C.
class CQ_AmbushTradersScript::CAT_Phase3Archer : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_AmbushTradersScript&, CScriptDataBase*, const CScriptThing&);   // 0x00F04BD0
    virtual CScriptBase* GetParentScript() const;        // 0x00F04C70
protected:
    CQ_AmbushTradersScript& ParentClass;                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                 // +0x18
private:
    virtual void Init();                                 // 0x00F09420
    virtual void OnPersist(CPersistContext&);            // 0x00F04C80
    virtual void OnPredicateFail();                      // 0x00F04C90
    virtual void Main();                                 // 0x00F04CC0
};
}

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
inline void NScript::CQ_AmbushTradersScript::CAT_Phase3Archer::Main()
{
    {
        NScript::CIsThingAlive predicate(Me);
        SetPredicate(predicate);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    CScriptGameResourceObjectScriptedThingBase handle;
    CScriptThing spy = Game->GetThingWithScriptName("AT_ConvoySpy");
    for (unsigned long i = 0; i < ParentClass.AllBandits.size(); ++i) {
        if (ParentClass.AllBandits[i].IsAlive() && spy.IsAlive()) {
            if (IsActiveThreadTerminating()) return;
            Game->EntitySetThingAsAllyOfThing(spy, ParentClass.AllBandits[i]);
            Game->EntitySetThingAsAllyOfThing(ParentClass.AllBandits[i], spy);
        }
    }
    if (spy.IsAlive()) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        Game->EntitySetThingAsEnemyOfThing(Me, spy);
        Game->EntitySetThingAsEnemyOfThing(spy, Me);
        Game->GiveThingBestEnemyTarget(Me, spy);
    } else {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
    }
    Game->EntitySetThingAsEnemyOfThing(Me, Game->GetHero());
    Game->EntitySetThingAsEnemyOfThing(Game->GetHero(), Me);
    Game->MiniMapAddMarker(Me, "HUD_ORB_RED_SMALL");
    while (!ParentClass.QuestFailed && !ParentClass.QuestFinished) {
        Game->NewScriptFrame();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    if (handle.IsValid())
        handle.Release();
    while (!Game->StartScriptingEntity(Me, handle, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    CScriptThing exitPoint = Game->GetNearestWithDefName(Me, "REGION_EXIT_POINT");
    if (exitPoint.IsAlive()) {
        if (IsActiveThreadTerminating()) return;
        if (handle.IsValid()) {
            if (IsActiveThreadTerminating()) return;
            handle.MoveToPosition(exitPoint.GetPos(), 1.0f, (EScriptEntityMoveType)1, false, true);
        }
        while (!IsDistanceBetweenThingsUnder(Me, exitPoint, 2.0f)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        FadeOutAndKillEntity(Me, 1.0f, true, true);
    }
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CQ_AmbushTradersScript::CAT_Phase3Archer& other) { return new NScript::CQ_AmbushTradersScript::CAT_Phase3Archer(other); }
}
