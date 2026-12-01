// Leaf: ?DealWithCreatureGeneration@CQ_HeroSoulsNostroScript@NScript@@QAEXXZ
// Flags: /d2inlT64
// Inline-budget: /d2inlT64 -- keeps the second minion temporary expanded and the retail deleting destructor. Smallest N that matches: 64. The leaf alone matches
//   from T56 (T55: 903 v 960), but T56..T63 emit a 30-byte ??_GCScriptThing where retail 0x004AB170 is 87 bytes; T64 and T65 emit the retail one. T66..T73 and the
//   default T74 do not match (1264 v 960). Measured by wfm2 P2.
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#define FABLE_RETAIL_HANGING_TIMER_INLINES_PASS30
#define FABLE_RETAIL_SCYTHE_INFO_PASS30
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include <stdlib.h>
#include "engine/TRetVoid.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_HeroSoulsNostroScript.h"

void NScript::CQ_HeroSoulsNostroScript::DealWithCreatureGeneration()
{
    TRetVoid _Fail_Val;
    while (!KickedOffQuestStartScreen) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    CScriptThing Generator = Game.GetThingWithScriptName("HS_UndeadGenerator");
    CScriptThing Nostro = Game.CreateCreature("CREATURE_NOSTRO_01", Generator.GetPos(), "Nostro", true);
    Game.DisplayQuestInfo(true);
    Game.AddQuestInfoBarHealth(Nostro, CRGBColour(0, 255, 0), "HUD_QUEST_ICON_UNDEAD_GENERAL", 1.0f);
    std::vector<CScriptThing> Graves;
    Game.GetAllThingsWithScriptName("HSUndeadHere", Graves);
    for (long i = 0; i < 8; ++i) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        Game.CreateCreature("CREATURE_UNDEAD_NOSTRO_MINION", Graves[rand() % Graves.size()].GetPos(), "SUMMONED_CREATURE", true);
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    CTimer CreateMoreUndeadDelay;
    while (Nostro.IsAlive()) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        if (CreateMoreUndeadDelay == 0 && UndeadAlive < 8) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.CreateCreature("CREATURE_UNDEAD_NOSTRO_MINION", Graves[rand() % Graves.size()].GetPos(), "SUMMONED_CREATURE", true);
            CreateMoreUndeadDelay = 3;
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
}
