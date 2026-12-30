from b3 import *
from b17 import JD
t=ro('00969470'); body=t[t.index('    for (;;) {\n        if (GetPaymentRequest())'):]
body=body.replace('PBrain->WaitForNextUpdate()','PBrain->WaitForNextUpdate()')
wr('00969470','''// CAIStateGroup_TavernKeeper::Update() -- marks the keeper's shop as stocked, walks back into the pub when outside, then goes on for ever: serves payment requests, fills empty jug slots of the bar, idles or leans on the bar at random
// Leaf: ?Update@CAIStateGroup_TavernKeeper@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00969470, 698 bytes, slot 12.
// Callees: CVectorMap::LowerBound 0x0040F020 (GetTC expanded: 0x90, 0x23, 0xB9), CTCShopKeeper::GetShopTC 0x00798F50 (twice), CTCShop::SetStockState 0x00773C00, CTCVillageMember::GetPVillage 0x007EE540, CThingBuilding::IsPointInside
//   0x0082D000, CThing::GetPos 0x004C73D0 and GetPhysPos 0x004C7950, AIAction_MoveToPosProximity 0x0097E890, GetPaymentRequest 0x009683A0, GetPaymentPoint 0x00968860, ReceivePayment 0x009692C0, the brain's slot 2, IsStopping 0x008FD010,
//   Terminate 0x008FCF40, CTCTavernBar::GetEmptyJugSlot 0x007BA1D0 and GetJug 0x007B9F60, WalkToPoint 0x00968230, FillJug 0x00968FA0, FreeBarPoint 0x00968950, GetPWorldSeed 0x008FCFD0, GFROR13 0x00497890, AIAction_DoNothing 0x0097E200,
//   LeanOnBar 0x009689C0, CBaseIntelligentPointer.
// Classes: the shared headers. Written here: CTCTavernBar and the state group, because their headers do not declare the functions that are called; CAIBrain, whose header has no virtual slots.
'''+JD.replace('#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON\n','').replace('#include "engine/CAIStateGroup_JackDragon.h"\n','').replace('#include "engine/CAIBrain.h"\n','').replace('#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE\n#define FABLE_RETAIL_CAIBRAIN_GETCREATURE\n','')%'''#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCPHYSICSBASE_RADIUS_ACCESS
#define FABLE_RETAIL_CTCSHOP_STOCKSTATE
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
'''+'''#include "engine/CThingBuilding.h"
#include "engine/CThingObject.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCShop.h"
#include "engine/CTCShopKeeper.h"
#include "engine/CTCVillageMember.h"
class CAIBrain { public:
    virtual void v00(); virtual void v01();
    virtual void WaitForNextUpdate();                             // slot 2
    unsigned char _pad[0x18 - 4];
    CThingAICreature* Creature;                                   // +0x18
};
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"
inline CThingAICreature& CAIStateGroupBase::GetCreature() const { return *PBrain->Creature; }

long __fastcall GFROR13(unsigned long value);                     // 0x00497890
class CTCTavernBar { public:                                      // component 0xB9
    bool GetEmptyJugSlot(CThing& creature, C3DVector& pos, CRightHandedSet& rh_set, long& action_point, long& slot);   // 0x007BA1D0
    CIntelligentPointer<CThingObject> GetJug(long slot);          // 0x007B9F60
};
class CAIStateGroup_TavernKeeper : public CAIStateGroupBase { public:
    bool WalkToPoint(const C3DVector& pos, const CRightHandedSet& rh_set);   // 0x00968230
    bool GetPaymentRequest();                                     // 0x009683A0
    bool GetPaymentPoint();                                       // 0x00968860
    void FreeBarPoint();                                          // 0x00968950
    bool LeanOnBar();                                             // 0x009689C0
    bool FillJug();                                               // 0x00968FA0
    bool ReceivePayment();                                        // 0x009692C0
protected:
    virtual void Update();
    CIntelligentPointer<CThingObject> PJug, PBar;                 // +0x14
    CIntelligentPointer<CThingBuilding> PPub;                     // +0x24
    CIntelligentPointer<CThingAICreature> PPayee;                 // +0x2c
    long JugActionPointIndex;                                     // +0x34
    C3DVector JugPos;                                             // +0x38
    CRightHandedSet JugRHSet;                                     // +0x44
    long JugSlot;                                                 // +0x5c
};

void CAIStateGroup_TavernKeeper::Update()
{
    CTCShopKeeper* shop_keeper;
    if (GetCreature().GetTC(&shop_keeper) && shop_keeper->GetShopTC())
        shop_keeper->GetShopTC()->SetStockState(CTCShop::STOCKED_YES);
    CTCVillageMember* member;
    GetCreature().GetTC(&member);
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
'''+body.replace('AIAction_DoNothing() == 1','AIAction_DoNothing() == AI_ACTION_TERMINATE_PROCESS').replace('*GetCreature()','GetCreature()'))
