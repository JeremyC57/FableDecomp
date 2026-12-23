// NScript::CV_FisticuffsClubScript::CFisticuffsClubRing::OnPredicateFail() -- the ring entity is gone: set the script up anew
// Leaf: ?OnPredicateFail@CFisticuffsClubRing@CV_FisticuffsClubScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E82940.
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CV_FisticuffsClubScript.h (C_SCRIPTNAMES_1).
// a void member->void member forward, so retail is `mov ecx,[ecx+d]; jmp rel32`.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CFISTICUFFSCLUBRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_FisticuffsClubScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CV_FisticuffsClubScript::CFisticuffsClubRing::OnPredicateFail()
{
    ParentClass.InitialiseVariables();
}
