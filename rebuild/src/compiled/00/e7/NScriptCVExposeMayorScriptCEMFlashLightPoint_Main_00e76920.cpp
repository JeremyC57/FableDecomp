// NScript::CV_ExposeMayorScript::CEM_FlashLightPoint::Main() -- Expose-the-Mayor lamp point entity: waits for stage 2, spawns the parent's CheckLampSlot thread, then until the hero has flashed the lights correctly waits for the hero to come within MaxFlashDistFromStables, waits for the hand lamp to go off and on again, spawns HeroFlashesLamp(5) and waits for a result or a lamp reset
// Leaf: ?Main@CEM_FlashLightPoint@CV_ExposeMayorScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first).
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: engine/CCountedPointer.h included before it.
// Naming wave 25: ?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ 0x00F35B30 (Ego_r.pdb / FableWin.pdb: global class, const)
//   is declared on the global CEntityScriptBase the entity derives from (engine/CEntityScriptBase.h); was CV_ExposeMayorScript::CEM_FlashLightPoint::IsActiveThreadTerminating (non-const).
// Retail: Fable.exe (TLC, VC7.1) NScript::CV_ExposeMayorScript::CEM_FlashLightPoint::Main @ 0x00E76920, 851 bytes (+ int3 padding).
// Callees: IsActiveThreadTerminating 0x00F35B30 (on this), operator new 0x00BFEA1A (0x3c / 0x40 bytes), CCharString(const
// char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, operator+ 0x0099F570 (__fastcall), CSpawnedFuncBase ctor 0x00CDD450,
// CScriptBase::AddSpawnedFunction 0x00CB7E50 (catalog "CGuiVarTransferStruct::Add" is propagated), IsDistanceBetweenThingsUnder
// 0x00CBE2FF (__fastcall); GameCalls slots 7 NewScriptFrame (+0x1c), 70 GetHero (+0x118), 185 IsHeroHandLampLit (+0x2e4),
// 376 Pause (+0x5e0). Spawned threads: CSpawnedFunc<CV_ExposeMayorScript> (vtable 0x012E96E0, CheckLampSlot 0x00E76CA0)
// and CSpawnedFunc1<CV_ExposeMayorScript, long> (vtable 0x012E9924, HeroFlashesLamp 0x00E76E90, Par1 = 5).
// Strings: "CheckLampSlot" 0x012E9950, "HeroFlashesLamp" 0x012E9940, "ParentClass." 0x012C9934, "" 0x0122D70E.
// Layout: CEM_FlashLightPoint (Ego_r.pdb, 28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14,
// PMasterData +0x18. CV_ExposeMayorScript members sit 0x14 below their PDB offsets (quest-script base 0x40 in retail, as
// for the other quest scripts): StageNumber +0x60 -> +0x4c, HeroFlashedLightsCorrectly +0x64 -> +0x50, ResetLamp +0x66 ->
// +0x52, MaxFlashDistFromStables +0xb0 -> +0x9c.
// Shape: generated script code (`if (IsActiveThreadTerminating()) return;` after every statement, WAIT_UNTIL loops of
// NewScriptFrame + terminate test); the spawned threads are the landed CFishCompOrganiser::OnPredicateFail
// (0x00E7F030) model: the thread name temporaries exist only when the new succeeded, so VC guards them with flag
// masks (7, then 0x38) in ebx.
// Naming wave 35: identity reg 00e75cb4 "EM_FlashLightPoint" in 00e75ba0; Alloc 00e76730; vtable 012e98ec slot 1; PDB ?Main@CEM_FlashLightPoint@CV_ExposeMayorScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CEM_FlashLightPoint::Main (wave3/labels_alloc.tsv); PDB ?Main@CEM_FlashLightPoint@CV_ExposeMayorScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CEM_FlashLightPoint@CV_ExposeMayorScript@NScript@@QAEXXZ`; the PDB member, a private virtual, since then.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/CV_ExposeMayorScript.h"
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
using NScript::CV_ExposeMayorScript;
// The nested entity class, which the script's header only declares (Ego_r.pdb, 0x1c bytes)
class CV_ExposeMayorScript::CEM_FlashLightPoint : public CEntityScriptBase {
protected:
    CV_ExposeMayorScript* ParentClass;                  // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // slot 1
};

void NScript::CV_ExposeMayorScript::CEM_FlashLightPoint::Main()
{
    while (ParentClass->StageNumber != 2) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    ParentClass->AddSpawnedFunction(
        new CSpawnedFunc<CV_ExposeMayorScript>(CCharString("ParentClass.") + CCharString("CheckLampSlot"), 0,
                                                ParentClass, &CV_ExposeMayorScript::CheckLampSlot),
        CCharString("", -1));
    while (!ParentClass->HeroFlashedLightsCorrectly) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
        while (!IsDistanceBetweenThingsUnder(Game->GetHero(), Me, ParentClass->MaxFlashDistFromStables)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        while (Game->IsHeroHandLampLit()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        while (!Game->IsHeroHandLampLit()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        ParentClass->AddSpawnedFunction(
            new CSpawnedFunc1<CV_ExposeMayorScript, long>(CCharString("ParentClass.") + CCharString("HeroFlashesLamp"), 0,
                                                          ParentClass, &CV_ExposeMayorScript::HeroFlashesLamp, 5),
            CCharString("", -1));
        while (!ParentClass->HeroFlashedLightsCorrectly && !ParentClass->ResetLamp) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        ParentClass->ResetLamp = false;
        Game->Pause(0.5f);
    }
    if (IsActiveThreadTerminating()) return;
}
