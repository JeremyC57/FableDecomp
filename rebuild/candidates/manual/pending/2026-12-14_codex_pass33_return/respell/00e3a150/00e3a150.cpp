// Leaf: ?WatchForDeedStatus@CV_BordelloScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CV_BordelloScript.h"

void NScript::CV_BordelloScript::WatchForDeedStatus()
{
    while (!Game->IsRegionLoaded("Bordello")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    if (HeroFoundDeeds) {
        IsActiveThreadTerminating();
        return;
    }
    CScriptThing deeds = Game->GetThingWithScriptName("M_HiddenDeeds");
    Game->EntitySetInLimbo(deeds, true, true);
    while (!HeroFoundDeedsLocation) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->EntitySetInLimbo(deeds, false, true);
    while (!Game->IsObjectInThingsPossession("OBJECT_DEEDS_BORDELLO", Game->GetHero())) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    HeroFoundDeeds = true;
}
