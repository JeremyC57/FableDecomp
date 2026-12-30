// COracleTablet::RemoveCursedTablets() -- takes the first of the eight cursed expression tablets that the hero has from him
// Leaf: ?RemoveCursedTablets@COracleTablet@CQ_AwakeningTheOracleScript@NScript@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CFEE30, 733 bytes.
// Name: Ego_r.pdb and FableWin.pdb. The statements are those of the debug build (FableWin 0x03679E00).
// Caller: COracleTablet::Main 0x00CFED8A. The compiler joins the eight arms into one tail, as in Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CORACLETABLET
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CQ_AwakeningTheOracleScript.h"

void NScript::CQ_AwakeningTheOracleScript::COracleTablet::RemoveCursedTablets()
{
    if (Game->IsObjectInThingsPossession("OBJECT_SS_EXPRESSION_TABLET_CURSED_1", Game->GetHero())) {
        if (IsActiveThreadTerminating()) return;
        Game->TakeObjectFromHero("OBJECT_SS_EXPRESSION_TABLET_CURSED_1");
    } else if (Game->IsObjectInThingsPossession("OBJECT_SS_EXPRESSION_TABLET_CURSED_2", Game->GetHero())) {
        if (IsActiveThreadTerminating()) return;
        Game->TakeObjectFromHero("OBJECT_SS_EXPRESSION_TABLET_CURSED_2");
    } else if (Game->IsObjectInThingsPossession("OBJECT_SS_EXPRESSION_TABLET_CURSED_3", Game->GetHero())) {
        if (IsActiveThreadTerminating()) return;
        Game->TakeObjectFromHero("OBJECT_SS_EXPRESSION_TABLET_CURSED_3");
    } else if (Game->IsObjectInThingsPossession("OBJECT_SS_EXPRESSION_TABLET_CURSED_4", Game->GetHero())) {
        if (IsActiveThreadTerminating()) return;
        Game->TakeObjectFromHero("OBJECT_SS_EXPRESSION_TABLET_CURSED_4");
    } else if (Game->IsObjectInThingsPossession("OBJECT_SS_EXPRESSION_TABLET_CURSED_5", Game->GetHero())) {
        if (IsActiveThreadTerminating()) return;
        Game->TakeObjectFromHero("OBJECT_SS_EXPRESSION_TABLET_CURSED_5");
    } else if (Game->IsObjectInThingsPossession("OBJECT_SS_EXPRESSION_TABLET_CURSED_6", Game->GetHero())) {
        if (IsActiveThreadTerminating()) return;
        Game->TakeObjectFromHero("OBJECT_SS_EXPRESSION_TABLET_CURSED_6");
    } else if (Game->IsObjectInThingsPossession("OBJECT_SS_EXPRESSION_TABLET_CURSED_7", Game->GetHero())) {
        if (IsActiveThreadTerminating()) return;
        Game->TakeObjectFromHero("OBJECT_SS_EXPRESSION_TABLET_CURSED_7");
    } else if (Game->IsObjectInThingsPossession("OBJECT_SS_EXPRESSION_TABLET_CURSED_8", Game->GetHero())) {
        if (IsActiveThreadTerminating()) return;
        Game->TakeObjectFromHero("OBJECT_SS_EXPRESSION_TABLET_CURSED_8");
    }
}