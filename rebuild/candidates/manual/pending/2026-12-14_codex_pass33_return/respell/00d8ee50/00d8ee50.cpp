// Leaf: ?WatchForHavingKey@CQ_HobbeCaveScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_HobbeCaveScript.h"

void NScript::CQ_HobbeCaveScript::WatchForHavingKey()
{
    while (!IsActiveThreadTerminating()) {
        while (!Game->IsRegionLoaded("HobbeCaveMainChamber")) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            CScriptThing door = Game->GetThingWithScriptName("HexagonDoor");
            if (Game->IsObjectInThingsPossession("OBJECT_HEXAGON_DOOR_KEY", Game->GetHero())) {
                if (IsActiveThreadTerminating())
                    return;
                Game->SetThingAsUsable(door, true);
            } else {
                if (IsActiveThreadTerminating())
                    return;
                Game->SetThingAsUsable(door, false);
            }
            while (!(!Game->IsRegionLoaded("HobbeCaveMainChamber"))) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        }
        Game->NewScriptFrame();
    }
}
