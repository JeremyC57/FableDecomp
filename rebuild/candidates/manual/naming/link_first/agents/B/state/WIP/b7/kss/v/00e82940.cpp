// NScript::CV_FisticuffsClubScript::CFisticuffsClubRing::OnPredicateFail() -- the entity is gone: put the club script back to its start values
// Leaf: ?OnPredicateFail@CFisticuffsClubRing@CV_FisticuffsClubScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E82940, 8 bytes: `mov ecx,[ecx+14h] ; jmp 0x00E82650` (a void call in tail position).
// Name: slot 5 of the entity's vftable 0x012EB02C (its only reference), OnPredicateFail in every entity class (engine/CEntityScriptBase.h); Ego_r.pdb and
//   FableWin.pdb list the override for this class. The jump goes to the landed CV_FisticuffsClubScript::InitialiseVariables on ParentClass (+0x14).
// Model: the shared bases, and the entity as in the landed rows of this class.
class CGameScriptInterfaceBase;
class CScriptDataBase;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CLevelScriptBase.h"

namespace NScript {
class CQ_SunnyvaleMasterData;
class CV_FisticuffsClubScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    void InitialiseVariables();                             // 0x00E82650
    class CFisticuffsClubRing : public CEntityScriptBase {
        CV_FisticuffsClubScript* ParentClass;               // +0x14
        CQ_SunnyvaleMasterData* PMasterData;            // +0x18
        virtual void OnPredicateFail();
    };
};

void CV_FisticuffsClubScript::CFisticuffsClubRing::OnPredicateFail()
{
    ParentClass->InitialiseVariables();
}
}
