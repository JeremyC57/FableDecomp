// CAIStateGroup_TavernKeeper::Update() -- marks the keeper's shop as stocked, walks back into the pub when outside, then goes on for ever: serves payment requests, fills empty jug slots of the bar, idles or leans on the bar at random
// Leaf: ?Update@CAIStateGroup_TavernKeeper@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00969470, 698 bytes, slot 12.
// Callees: CVectorMap::LowerBound 0x0040F020 (GetTC expanded: 0x90, 0x23, 0xB9), CTCShopKeeper::GetShopTC 0x00798F50 (twice), CTCShop::SetStockState 0x00773C00, CTCVillageMember::GetPVillage 0x007EE540, CThingBuilding::IsPointInside
//   0x0082D000, CThing::GetPos 0x004C73D0 and GetPhysPos 0x004C7950, AIAction_MoveToPosProximity 0x0097E890, GetPaymentRequest 0x009683A0, GetPaymentPoint 0x00968860, ReceivePayment 0x009692C0, the brain's slot 2, IsStopping 0x008FD010,
//   Terminate 0x008FCF40, CTCTavernBar::GetEmptyJugSlot 0x007BA1D0 and GetJug 0x007B9F60, WalkToPoint 0x00968230, FillJug 0x00968FA0, FreeBarPoint 0x00968950, GetPWorldSeed 0x008FCFD0, GFROR13 0x00497890, AIAction_DoNothing 0x0097E200,
//   LeanOnBar 0x009689C0, CBaseIntelligentPointer.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCPHYSICSBASE_RADIUS_ACCESS
#define FABLE_RETAIL_CTCSHOP_STOCKSTATE
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCTAVERNBAR_JUGS
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_GETPAYMENTREQUEST
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_RECEIVEPAYMENT
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_UPDATE
#define FABLE_RETAIL_TAVERN_FILL_JUG_PASS30
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingObject.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCShop.h"
#include "engine/CTCShopKeeper.h"
#include "engine/CTCVillageMember.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCTavernBar.h"
#include "engine/CAIStateGroup_TavernKeeper.h"
long __fastcall GFROR13(unsigned long value);                     // 0x00497890
void CAIStateGroup_TavernKeeper::Update()
{
    CTCShopKeeper* shop_keeper;
    if (GetCreature().GetTC(&shop_keeper) && shop_keeper->GetShopTC())
        shop_keeper->GetShopTC()->SetStockState(CTCShop::STOCKED_YES);
    CTCVillageMember* member;
    GetCreature().GetTC(TCI_VILLAGE_MEMBER, &member);
    member->GetPVillage();
    const CThingAICreature& creature = GetCreature();
    CThingBuilding* pub = PPub.Get();
    if (!pub->IsPointInside(creature.GetPos())) {
        bool arrived;
        CTCPhysicsBase* physics = PPub->GetPhysicsTC();
        CThingBuilding* pub = PPub.Get();
        if (AIAction_MoveToPosProximity(ACTION_REPEAT_UNTIL_FINISHED, pub->GetPhysPos(), physics->Radius, arrived, AI_MOVEMENT_WALKING, true, false, true, 0, true, 0.0f) != AI_ACTION_FINISHED) {
            Terminate();
            return;
        }
    }
    CTCTavernBar* bar;
    PBar->GetTC(TCI_TAVERN_BAR, &bar);
    for (;;) {
        if (GetPaymentRequest()) {
            if (!GetPaymentPoint()) {
                PBrain->SuspendSuspendableProcess();
                if (IsStopping()) {
                    Terminate();
                    return;
                }
                continue;
            }
            if (!ReceivePayment()) {
                if (IsStopping()) {
                    Terminate();
                    return;
                }
                PBrain->SuspendSuspendableProcess();
                if (IsStopping()) {
                    Terminate();
                    return;
                }
                continue;
            }
        }
        if (bar->GetEmptyJugSlot(GetCreature(), JugPos, JugRHSet, JugActionPointIndex, JugSlot)) {
            PJug = bar->GetJug(JugSlot);
            if (!WalkToPoint(JugPos, JugRHSet)) {
                FreeBarPoint();
                Terminate();
                return;
            }
            if (!FillJug()) {
                FreeBarPoint();
                Terminate();
                return;
            }
            FreeBarPoint();
            continue;
        }
        unsigned long* seed = GetPWorldSeed();
        unsigned long next = *seed * 0x24A1U + 0x24DFU;
        *seed = next;
        unsigned long rotated = GFROR13(next);
        *seed = rotated;
        switch (rotated % 2) {
        case 0:
            if (AIAction_DoNothing() == AI_ACTION_TERMINATE_PROCESS) {
                Terminate();
                return;
            }
            break;
        case 1:
            if (!LeanOnBar()) {
                Terminate();
                return;
            }
            break;
        }
    }
}
