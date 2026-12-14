// Leaf: ?CreateGamePiece@CTCTavernGame@@QAEPAVCThingObject@@J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHING_CREATEDBYOWNER
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPULSE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETFORCERESEND
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CTCCreatedEntity.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPlayerManager.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCTavernGame.h"

CThingObject* CTCTavernGame::CreateGamePiece(long index)
{
    long player = PeekPlayerManager().GetMainPlayerNumber();
    C3DVector position = ParentThing->GetPos();
    CRightHandedSet orientation;
    CThingObject* piece = CThingObject::Create(index, position, player, &orientation, 0, "");
    piece->GetPhysicsTC()->EnablePhysics(false);
    piece->SetAsCreatedByOwnerThingCreation(true);
    piece->AddTC("CTCCreatedEntity", false, 0);
    CTCCreatedEntity* created;
    piece->GetTC(TCI_CREATED_ENTITY, &created);
    created->SetPCreator(*ParentThing);
    piece->AddTC("CTCOwnedEntity", false, 0);
    CTCOwnedEntity* owned;
    piece->GetTC(TCI_OWNED_ENTITY, &owned);
    owned->SetPOwner(ParentThing);
    NGraphicAppearance::CTCGraphicAppearance* appearance;
    piece->GetTC(TCI_GRAPHIC_APPEARANCE_NEW, &appearance);
    appearance->SetForceResendEveryRenderFrame(true);
    piece->SetAsDrawable(false);
    return piece;
}
