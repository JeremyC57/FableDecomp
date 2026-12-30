// CTCMeshAutomaticEntityCreator::CreateObject(const CCharString& dummyName, const CCharString& objectName, CTCGraphicAppearance* appearance) -- create the named object at every dummy of that name
// Leaf: ?CreateObject@CTCMeshAutomaticEntityCreator@@AAEXABVCCharString@@0PAVCTCGraphicAppearance@NGraphicAppearance@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0072DDB0, length 403 bytes (+ int3 padding), esp frame, `ret 0Ch`.
// Callees: CTCGraphicAppearance::GetNoDummyObjects @ 0x004BE000 (re-evaluated per pass) / GetDummyObject @ 0x004C08C0 /
// SetScale @ 0x004BFA50, the CTCBase accessors GetWorldMap @ 0x00686D20 and GetDefinitionManager @ 0x006869D0 (manifest
// labels "CViewBase::GetDisplayEngine" / "_Cons_val" are propagated), CWorldMap::IsPosInMap @ 0x004FC600,
// CDefinitionManager::GetDefGlobalIndexFromName @ 0x009AD410, the `__fastcall` thing factory Create @ 0x00703210,
// CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CThing::AddTC @ 0x004C9D60,
// CVectorMap::LowerBound @ 0x0040F020 (inline GetInterface 0x32 = CTCCreatedEntity, bitset word +0x24 bit 18),
// CTCCreatedEntity::SetPCreator @ 0x005ED440 (label "CVillageTaskCarryCrate::AssignCreatureToTask" is propagated), and the
// same-TU AddThingToOwnerTC @ 0x0072DD60 (landed; called here, inlined in CreateParticle 0x0072E130).
// Strings: "" @ 0x0122D70E, "CTCCreatedEntity" @ 0x0123AA60.
// Shape: the empty script name is a NAMED CCharString in its own block around the factory call (an unnamed temporary
// argument pushes the ctor's eax and lands in another frame slot); the creator's scale is copied through an inline
// by-value getter (integer move into a frame float, then `fld`); the created-entity lookup is the out-pointer GetInterface
// whose key slot doubles as the result (no zero store when the interface is absent).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_CREATEDBYOWNER
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_NODUMMYOBJECTS
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SCALE
#define FABLE_RETAIL_CTCCREATEDENTITY_SETPCREATOR_ROW
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CRightHandedSet.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCCreatedEntity.h"
#include "engine/CWorldMap.h"
#include "engine/CThingObject.h"
#include "engine/CTCMeshAutomaticEntityCreator.h"

void CTCMeshAutomaticEntityCreator::CreateObject(const CCharString& dummy_name, const CCharString& def_name,
                                                 NGraphicAppearance::CTCGraphicAppearance* appearance)
{
    for (long i = 0; i < appearance->GetNoDummyObjects(dummy_name, 1.0f); ++i) {
        C3DVector position;
        CRightHandedSet orientation;
        appearance->GetDummyObject(dummy_name, i, 0, position, orientation, 1.0f);
        if (PeekWorldMap().IsPosInMap(position)) {
            long def_index = GetDefinitionManager().GetDefGlobalIndexFromName(def_name);
            if (def_index) {
                CThingObject* object;
                {
                    CCharString script_name("");
                    object = CThingObject::Create(def_index, position, -1, &orientation, 0, script_name);
                }
                if (object) {
                    float scale = ParentThing->GetTCGraphicAppearance()->GetScale();
                    if (scale != 1.0f)
                        object->GetTCGraphicAppearance()->SetScale(scale);
                    object->SetAsCreatedByOwnerThingCreation(true);
                    object->AddTC("CTCCreatedEntity", false, 0);
                    CTCCreatedEntity* created_entity;
                    object->GetTC(&created_entity);
                    created_entity->SetPCreator(*ParentThing);
                    AddThingToOwnerTC(*object);
                }
            }
        }
    }
}
