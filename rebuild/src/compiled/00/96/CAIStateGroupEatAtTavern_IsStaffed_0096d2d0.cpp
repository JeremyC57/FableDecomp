// CAIStateGroup_EatAtTavern::IsStaffed() -- find a live village resident whose WorkBuilding is this tavern.
// Leaf: ?IsStaffed@CAIStateGroup_EatAtTavern@@IBE_NXZ
// Retail 0x0096D2D0, 175 bytes. GetBuilding virtual slot 14; LowerBound 0x004365B0;
// GFGetPVillageInterface 0x007EE540 and intelligent pointer GetPItem 0x00A01B50.
// Retail WorkBuilding is +0x170 (Ego_r.pdb: +0x198), read through engine/CThingAICreature.h GetWorkBuilding().
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEPEOPLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CCountedPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"

class CAIStateGroup_EatAtTavern : public CAIStateGroupBase {
protected:
    virtual CThingBuilding* GetBuilding() const;                         // slot 14 0x0096D260
    bool IsStaffed() const;
};

bool CAIStateGroup_EatAtTavern::IsStaffed() const
{
    CThingBuilding* building = GetBuilding();
    const CTCVillageMember* villager;
    if (GetCreature().PeekTC(TCI_VILLAGE_MEMBER, &villager)) {
        const CTCVillage* village = villager->GetPVillage();
        if (village) {
            const std::list<CIntelligentPointer<CThingAICreature> >& people = village->PeekVillagePeople();
            for (std::list<CIntelligentPointer<CThingAICreature> >::const_iterator it = people.begin(); it != people.end(); ++it) {
                if (IS_THING_ALIVE(*it) && (*it)->GetWorkBuilding() == building)
                    return true;
            }
        }
    }
    return false;
}
