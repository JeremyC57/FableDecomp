// NScript::CV_RandomPopulationSimScript::CRandomPopulationCreature::Main() -- a randomly populated creature: register an alive-filter over Me; the first time through, attach Me to its village ("PopulationVillageEvil" for type 2, "PopulationVillageGood" for types 0/1) when that village is alive; make Me non-persistent, take it under scripted control and walk it to its exit point until within 2 units; then (non-evil types) lower the current region's population scale by 0.05 clamped to [0,1], remove Me and idle
// Leaf: ?Main@CRandomPopulationCreature@CV_RandomPopulationSimScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EC1EF0, length 836 bytes, plain `ret`.
// Callees: CIsThingAlive (vtable 0x012C32F0) over the CScriptThing copy ctor 0x004ABE90, ~CIsThingAlive 0x00E241B0,
// RegisterFilter 0x00F35B10, IsActiveThreadTerminating 0x00F35B30; CScriptThing::IsAlive 0x004AB130 (devirtualised on a
// local), ~CScriptThing 0x004AA840 (village exits) and its inline expansion (the GetScriptThing temporary: vtable
// 0x01238C8C, counted-pointer release, operator delete 0x00BFE9BC, ~CBaseClass 0x0099A2E0); scripted-thing handle (vtable
// 0x0127094C) over CBaseObject 0x0099A380, IsValid 0x00CD23B9, Release 0x00CD2770, MoveToPosition 0x007E72F0,
// IsPerformingScriptTask 0x007E7450, GetScriptThing 0x007E7490, dtor 0x007E74D0; IsDistanceFromThingToPositionOver
// 0x00CBE45C (__fastcall); CCharString 0x0099EBF0 / 0x0099EAE0; CGameScriptInterface slots 7 NewScriptFrame,
// 8 StartScriptingEntity, 72 GetThingWithScriptName, 108 RemoveThing, 477 SetThingPersistent, 492 EntityAttachToVillage.
// Literals "PopulationVillageEvil" 0x012F13DC, "PopulationVillageGood" 0x012F13C4; floats 0.05f 0x0125A15C, 0.0f
// 0x0122DEDC, 1.0f 0x0122DED8.
// Layout: Ego_r.pdb CRandomPopulationCreature (48 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14,
// PMasterData +0x18, Exit +0x1c, MyType +0x28, AttachedToVillage +0x2c; CV_RandomPopulationSimScript is retail = PDB
// - 0x14: CurrentPopulationScale[4] +0x48, CurrentPopulationRegion +0x5c.
// Shape: the two village arms are identical apart from the literal and VC7.1 cross-jumps them; the landed
// CHTG_FreedomFighter::Main 0x00D701C0 walk loop; the village ~CScriptThing exits call it out of line by VC7.1's per-site frequency rule (docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Naming wave 35: identity reg 00ec1959 "RandomPopulationVillager" in 00ec1910; Alloc 00ec1b70; vtable 012f1390 slot 1; PDB ?Main@CRandomPopulationCreature@CV_RandomPopulationSimScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CRandomPopulationCreature::Main (wave3/labels_alloc.tsv); PDB ?Main@CRandomPopulationCreature@CV_RandomPopulationSimScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CRandomPopulationCreature@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CV_RandomPopulationSimScript moved into NScript); same bytes.
// Model (2026-12-28): shared headers; the handle keeps its implicit destructor, so the class table's ??_G 0x007E7520 is the home's bytes.
// Inline-budget:  from the handle's first use to the end of Main -- retail calls ~ScriptedThingBase 0x007E74D0 at both
//   exits (0x00EC2187, 0x00EC2228) while the deleting destructor has it expanded.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
bool FABLE_FASTCALL IsDistanceFromThingToPositionOver(const CScriptThing& thing, const C3DVector& pos, float distance);   // 0x00CBE45C
inline CScriptThing::~CScriptThing() { }                 // 0x004AA840, expanded for the village handles
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
namespace NScript {
class CV_RandomPopulationSimScript {
public:
    unsigned char _pad00[0x48];
    float CurrentPopulationScale[4];                    // +0x48
    bool  HighDetailSimulationActive;                   // +0x58
    long  CurrentPopulationRegion;                      // +0x5c
public:
    class CRandomPopulationCreature; // the entity class below (naming wave 35)
};
}
using NScript::CV_RandomPopulationSimScript;
namespace NScript {
class CV_RandomPopulationSimScript::CRandomPopulationCreature : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
    CV_RandomPopulationSimScript* ParentClass;          // +0x14
    void* PMasterData;                                  // +0x18 CQ_SunnyvaleMasterData*
    CScriptThing Exit;                                  // +0x1c
    long MyType;                                        // +0x28
    bool AttachedToVillage;                             // +0x2c
private:
    virtual void Main();                          // PDB ?Main@CRandomPopulationCreature@CV_RandomPopulationSimScript@NScript@@EAEXXZ
};
}

void NScript::CV_RandomPopulationSimScript::CRandomPopulationCreature::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    if (!AttachedToVillage) {
        if (IsActiveThreadTerminating())
            return;
        AttachedToVillage = true;
        if (MyType == 2) {
            if (IsActiveThreadTerminating())
                return;
            CScriptThing village = Game->GetThingWithScriptName("PopulationVillageEvil");
            if (village.IsAlive()) {
                if (IsActiveThreadTerminating())
                    return;
                Game->EntityAttachToVillage(Me, village);
            }
        } else if (MyType == 0 || MyType == 1) {
            if (IsActiveThreadTerminating())
                return;
            CScriptThing village = Game->GetThingWithScriptName("PopulationVillageGood");
            if (village.IsAlive()) {
                if (IsActiveThreadTerminating())
                    return;
                Game->EntityAttachToVillage(Me, village);
            }
        }
    }
    Game->SetThingPersistent(Me, false);
    CScriptGameResourceObjectScriptedThingBase handle;
    if (handle.IsValid())
        handle.Release();
    while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_LOW)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    {
    C3DVector exitPos = Exit.GetPos();
    while (IsDistanceFromThingToPositionOver(handle.GetScriptThing(), exitPos, 2.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        handle.MoveToPosition(exitPos, 0.0f, (EScriptEntityMoveType)0, false, true);
        while (handle.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
    }
    }
    if (IsActiveThreadTerminating())
        return;
    if (MyType != 2) {
        if (IsActiveThreadTerminating())
            return;
        ParentClass->CurrentPopulationScale[ParentClass->CurrentPopulationRegion] -= 0.05f;
        if (ParentClass->CurrentPopulationScale[ParentClass->CurrentPopulationRegion] < 0.0f)
            ParentClass->CurrentPopulationScale[ParentClass->CurrentPopulationRegion] = 0.0f;
        else if (ParentClass->CurrentPopulationScale[ParentClass->CurrentPopulationRegion] > 1.0f)
            ParentClass->CurrentPopulationScale[ParentClass->CurrentPopulationRegion] = 1.0f;
    }
    Game->RemoveThing(Me, false, true);
    do
        Game->NewScriptFrame();
    while (!IsActiveThreadTerminating());
}
