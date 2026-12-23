// NScript::CV_FisticuffsClubScript::CFisticuffsClubRing::OnPredicateFail() -- the entity is gone: put the club script back to its start values
// Leaf: ?OnPredicateFail@CFisticuffsClubRing@CV_FisticuffsClubScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E82940, 8 bytes: `mov ecx,[ecx+14h] ; jmp 0x00E82650` (a void call in tail position).
// Name: slot 5 of the entity's vftable 0x012EB02C (its only reference), OnPredicateFail in every entity class (engine/CEntityScriptBase.h); Ego_r.pdb and
//   FableWin.pdb list the override for this class. The jump goes to the landed CV_FisticuffsClubScript::InitialiseVariables on ParentClass (+0x14).
// Model: the owner of engine/NScript_CV_FisticuffsClubScript.h; the header only declares the nested entity, so it is defined here.
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/NScript_CV_FisticuffsClubScript.h"
class NScript::CV_FisticuffsClubScript::CFisticuffsClubRing : public CEntityScriptBase {   // Ego_r.pdb; the header declares it
    CV_FisticuffsClubScript* ParentClass;               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
    virtual void OnPredicateFail();
};
void NScript::CV_FisticuffsClubScript::CFisticuffsClubRing::OnPredicateFail()
{
    ParentClass->InitialiseVariables();
}
