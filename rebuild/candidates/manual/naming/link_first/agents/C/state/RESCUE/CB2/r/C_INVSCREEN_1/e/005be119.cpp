#pragma optimize("s", on)
#include <math.h>
#pragma intrinsic(atan2, fmod)
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CTHINGCREATUREBASE_FREETOFINISH
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSHOP_SHOPKEEPER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/C2DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"

// With these three bodies visible VC7.1 sees that the pointers' addresses do not escape, and packs the frame as retail does.
#pragma auto_inline(on)
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_THING_SPEED_OWNER            // 0x0040DCE0
#define FABLE_RETAIL_IS_THING_ALIVE_CREATUREBASE_SPEED_OWNER     // 0x005C05C0
#define FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER   // 0x0043DBD0
#include "engine/ThingAlive.h"
#pragma optimize("s", on)
#include "engine/CTCShop.h"
#include "engine/NInventory_CTCInventoryBase.h"

namespace NInventory {

bool CTCInventoryBase::GetInventoryShoppingValidity()
{
    bool valid = IS_THING_ALIVE(pBuildingThing);
    if (valid && IS_THING_ALIVE(pBuildingThing)) {
        CThing* keeper = pBuildingThing;
        CTCShop* shop;
        if (keeper->GetTC(TCI_SHOP, &shop)) {
            CThingCreatureBase* creature = shop->GetShopKeeper();
            if (IS_THING_ALIVE(creature)) {
                if (creature->IsFreeToFinishAction())
                    creature->FinishCurrentAction();
                CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
                if (IS_THING_ALIVE(hero)) {
                    CTCPhysicsBase* facing;
                    creature->GetTC(TCI_PHYSICS, &facing);
                    const C3DVector& target = hero->GetPos();
                    const C2DVector& difference = C2DVector(target.X - facing->GetPosition().X, target.Y - facing->GetPosition().Y);
                    float angle = atan2(difference.X, difference.Y) * 0.15915494f;
                    if (angle < 0.0f || angle >= 1.0f) {
                        angle = (float)fmod((double)angle, 1.0);
                        if (angle < 0.0f)
                            angle += 1.0f;
                    }
                    facing->SetFacingAngleXY(angle);
                }
            }
        }
    }
    return valid;
}

}
