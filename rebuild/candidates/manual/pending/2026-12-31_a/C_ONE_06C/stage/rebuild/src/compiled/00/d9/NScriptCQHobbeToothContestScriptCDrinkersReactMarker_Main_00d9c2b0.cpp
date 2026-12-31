// NScript::CQ_HobbeToothContestScript::CDrinkersReactMarker::Main() -- await hero or named Whisper within4, then clear the parent flag
// Leaf: ?Main@CDrinkersReactMarker@CQ_HobbeToothContestScript@NScript@@EAEXXZ
// Retail00D9C2B0,269 bytes. PDB CQ_HobbeToothContestScript owner; parentflag5A meaning unproven.
// Native IsWithinDistance CBE2FF is fastcall(two references,float stack), checks both alive then squared distance.
// Game slots70 GetHero(ref),72 GetThingWithScriptName(value),7 NewScriptFrame; F35B30 termination.
// Literal12D6788 Q_HobbeToothWhisper. Actual Thing/Game/string headers; real79slot Thing interface.
// Naming wave 25: ?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ 0x00F35B30 (Ego_r.pdb / FableWin.pdb: global class, const)
//   is declared on the global CEntityScriptBase the entity derives from (the landed SetPredicate rows' empty-base model; the vptr /
//   Game / Me fields stay on the entity: empty-base layout, bytes unchanged); was CDrinkersReactMarker::IsActiveThreadTerminating (non-const).
// Naming wave 35: identity reg 00d9a494 "DrinkersReactMarker" in 00d9a190; Alloc 00d9c1d0; vtable 012d6b2c slot 1; PDB ?Main@CDrinkersReactMarker@CQ_HobbeToothContestScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was CVtable_012d6b2c::vfunc_1 (wave3/labels_alloc.tsv); PDB ?Main@CDrinkersReactMarker@CQ_HobbeToothContestScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CDrinkersReactMarker@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HobbeToothContestScript.h"
#include "engine/fable_script_distance.h"
// The nested entity class, which the script's header only declares (Ego_r.pdb, 0x1c bytes)
class NScript::CQ_HobbeToothContestScript::CDrinkersReactMarker : public CEntityScriptBase {
protected:
    CQ_HobbeToothContestScript* ParentClass;            // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // slot 1
};

void NScript::CQ_HobbeToothContestScript::CDrinkersReactMarker::Main()
{
    while (!IsDistanceBetweenThingsUnder(Game->GetHero(), Me, 4.0f)
           && !IsDistanceBetweenThingsUnder(Game->GetThingWithScriptName("Q_HobbeToothWhisper"), Me, 4.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (!IsActiveThreadTerminating())
        ParentClass->DrinkingHobbesNotHit = false;
}
