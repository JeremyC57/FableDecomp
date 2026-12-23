// NScript::CV_FisticuffsClubScript::CRingFighter::OnPredicateFail() -- a ring fighter that is still alive turns on the hero
// Leaf: ?OnPredicateFail@CRingFighter@CV_FisticuffsClubScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (FableWin); the class body is the shared engine/CV_FisticuffsClubScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E83840, length 64 bytes.
// Callees: virtual slot 75 (+0x12c) of the object at +8 (a bool in al), virtual slots 70 (+0x118) and 451 (+0x70c) of the creature at +4. Shape: the state object's
// address kept in edi, the creature's vtable fetched into ebx BEFORE the slot-70 call and reused for slot 451 (one object expression; the creature is re-read for `this`).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CRINGFIGHTER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_FisticuffsClubScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CV_FisticuffsClubScript::CRingFighter::OnPredicateFail()
{
    if (Me.IsAlive())
        Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
}
