// Leaf: ?OnInitialActivate@CTCTavernTable@@UAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHING_CREATEDBYOWNER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCTAVERNTABLE_FULL_LAYOUT
#define FABLE_RETAIL_CTAVERNTABLEDEF
#define FABLE_RETAIL_CTCNAMEDUSERACTIONPOINTS_FREEPOINT
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_GETNUMBER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTavernTableDef.h"
#include "engine/CTCTavernTable.h"
#include "engine/CTCNamedUserActionPoints.h"
#include "engine/CTCTavernTankard.h"
#include "engine/CTCCreatedEntity.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"

namespace std {
extern template void vector<CIntelligentPointer<CThingObject> >::resize(size_type count);
}

long __fastcall GFCharStringToInt(const CCharString& text);              // 0x0099E7F0 ?GFCharStringToInt@@YIJABVCCharString@@@Z

// GetSubDef<CTavernTableDef> 0x007B9700 (landed, same body): defined in this TU as in retail's, so VC7.1 sees that it does not
// capture the def slot.
template <>
bool CDefClassBase::GetSubDef<CTavernTableDef>(CDefPointer<const CTavernTableDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CTavernTableDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}

void CTCTavernTable::OnInitialActivate()
{
    CTCNamedUserActionPoints* action_points = 0;
    ParentThing->GetTC(TCI_NAMED_USER_ACTION_POINTS, &action_points);
    Tankards.clear();
    C3DVector pos;
    CRightHandedSet rh_set;
    long index;
    while (action_points->GetFreeNamedActionPoint(GetParentThing(), pos, rh_set, "DUMMY_POINT_TANKARD_", index, 0, false)) {
        CCharString name;
        action_points->GetName(index, name);
        long seat = GFCharStringToInt(name.GetSubString(ActionPointTankardStrlen, name.GetLength())) - 1;
        if (SeatsCurrentlyUsed.size() < (unsigned long)(seat + 1)) {
            Tankards.resize(seat + 1);
            Food.resize(seat + 1);
            SeatsCurrentlyUsed.resize(seat + 1);
            Occupants.resize(seat + 1);
        }
        bool add_tankards;
        {
            CDefPointer<const CTavernTableDef> def;
            ParentThing->PeekBaseDef().GetSubDef(&def);
            add_tankards = def->AddTankards;
        }
        if (add_tankards) {
            long def_index = GetWorld().PeekDefinitionManager().GetDefGlobalIndexFromName(GetTankardName());
            long player = PeekPlayerManager().GetMainPlayer().GetNumber();
            CThingObject* tankard = CThingObject::Create(def_index, pos, player, 0, 0, "");
            CTCTavernTankard* tankard_tc = 0;
            ((CThing*)tankard)->GetTC(TCI_TAVERN_TANKARD, &tankard_tc);
            if (tankard_tc) {
                tankard_tc->RHSet = rh_set;
                tankard_tc->Pos = pos;
            }
            Tankards[seat] = tankard;
            ((CThing*)tankard)->GetPhysicsTC()->SetRHSet(rh_set);
            ((CThing*)tankard)->SetAsCreatedByOwnerThingCreation(true);
            ((CThing*)tankard)->AddTC("CTCCreatedEntity", false, 0);
            CTCCreatedEntity* created;
            ((CThing*)tankard)->GetTC(TCI_CREATED_ENTITY, &created);
            created->SetPCreator(*ParentThing);
            CTCOwnedEntity* owned = (CTCOwnedEntity*)((CThing*)tankard)->AddTC("CTCOwnedEntity", false, 0);
            owned->SetPOwner(ParentThing);
        } else {
            Tankards[seat] = 0;
        }
        Food[seat] = 0;
        SeatsCurrentlyUsed[seat] = false;
        Occupants[seat] = 0;
    }
    NumPeopleSeated = 0;
    BeingServed = false;
}