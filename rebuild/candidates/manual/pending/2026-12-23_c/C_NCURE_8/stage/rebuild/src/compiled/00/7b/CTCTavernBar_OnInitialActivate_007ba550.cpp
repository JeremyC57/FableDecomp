// Leaf: ?OnInitialActivate@CTCTavernBar@@UAEXXZ
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29   // the pointer-constructor copy 0x0065E133 is size code
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33   // ??_G 0x0065D7BA is size code
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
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
#include "engine/CTCTavernBar.h"
#include "engine/CTCNamedUserActionPoints.h"
#include "engine/CTCTavernJug.h"
#include "engine/CTCCreatedEntity.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"


void CTCTavernBar::OnInitialActivate()
{
    CTCNamedUserActionPoints* points;
    ParentThing->GetTC(TCI_NAMED_USER_ACTION_POINTS, &points);
    C3DVector pos;
    CRightHandedSet orientation;
    long index;
    while(points->GetFreeNamedActionPoint(GetParentThing(), pos, orientation, "ACTION_POINT_JUGEMPTY", index, 0, true)) {
        long def = GetWorld().PeekDefinitionManager().GetDefGlobalIndexFromName("OBJECT_VILLAGE_TAVERN_JUG");
        long player = PeekPlayerManager().GetMainPlayer().GetNumber();
        CThingObject* jug = CThingObject::Create(def, pos, player, 0, 0, "");
        Jugs.push_back(CIntelligentPointer<CThingObject>(jug));
        jug->GetPhysicsTC()->SetRHSet(orientation);
        CTCTavernJug* component;
        jug->GetTC(TCI_TAVERN_JUG, &component);
        component->RHSet = orientation;
        component->Pos = pos;
        jug->SetAsCreatedByOwnerThingCreation(true);
        jug->AddTC("CTCCreatedEntity", false, 0);
        CTCCreatedEntity* created;
        jug->GetTC(TCI_CREATED_ENTITY, &created);
        created->SetPCreator(*ParentThing);
        jug->AddTC("CTCOwnedEntity", false, 0);
        CTCOwnedEntity* owned;
        jug->GetTC(TCI_OWNED_ENTITY, &owned);
        owned->SetPOwner(ParentThing);
    }
}
