// NInventory::CTCInventoryBase::GetInventoryShoppingValidity() -- the shop is valid while the building thing lives; when it does, its shop's keeper (if alive) finishes any action it may, and with the hero alive the keeper is turned to face the hero
// Leaf: ?GetInventoryShoppingValidity@CTCInventoryBase@NInventory@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BE119, 363 bytes, plain `ret`; built for size with a frame pointer (`leave`, `push 53h ; pop edi`).
// Name: Ego_r.pdb 0x00621413, FableWin.pdb 0x0236882F; slot 48 of the class table 0x01253DBC.
// Callees: IS_THING_ALIVE<CThing*> @ 0x0040DCE0 (twice), IS_THING_ALIVE<CThingCreatureBase*> @ 0x005C05C0, IS_THING_ALIVE<CThingPlayerCreature*> @ 0x0043DBD0;
//   std::bitset<274>::test @ 0x00410DE0 and CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (GetTC in place, types 0x53 and 2);
//   CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThingCreatureBase::IsFreeToFinishAction @ 0x006621C0, ::FinishCurrentAction @ 0x00662650,
//   CTCBase::GetPlayerManager @ 0x00686D40, CPlayerManager::GetMainPlayer @ 0x00449970, CPlayer::GetPControlledCreature @ 0x00487DC0, CThing::GetPos
//   @ 0x004C73D0, _CIfmod @ 0x00BFEB28, CTCPhysicsBase::SetFacingAngleXY (slot 66, +0x108).
// Data: 1/(2*pi) @ 0x01237F08, 0.0f @ 0x0122DEDC, 1.0f @ 0x0122DED8.
// Shape: the difference vector is a `const C2DVector&` bound to a temporary; the physics lookup ignores its result; the facing angle is atan2(dx, dy) / 2pi
//   wrapped into [0, 1), as in 0x00751970.
// Classes: all from the shared headers (pBuildingThing +0xB8, CTCShop::PShopKeeper +0x10, CTCPhysicsBase::Position +0x0C).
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

#pragma optimize("", on)   // the compiler's copy of CVectorMap::LowerBound then equals its home 0x0040F020, which is built for speed
