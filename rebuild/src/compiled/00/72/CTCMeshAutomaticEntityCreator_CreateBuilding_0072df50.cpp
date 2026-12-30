// Leaf: ?CreateBuilding@CTCMeshAutomaticEntityCreator@@AAEXABVCCharString@@0PAVCTCGraphicAppearance@NGraphicAppearance@@@Z
// CTCMeshAutomaticEntityCreator::CreateBuilding(const CCharString& dummyName, const CCharString& buildingName, CTCGraphicAppearance* appearance) -- create the named building at every dummy of that name
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0072DF50, length 471 bytes (+ int3 padding), esp frame, `ret 0Ch`.
// Callees: as CreateObject 0x0072DDB0, plus the `__fastcall` building factory Create @ 0x0082D920, the CTCBase accessor
// GetThingManager @ 0x00686AE0 (`mov eax,[0x013B8A1C] ; ret`; label "GFGetPreMainMemoryUsed" is propagated) and the
// CTCPhysicsBase virtuals slot 32 (+0x80, ResetRHSet), slot 93 (+0x174, GetPhysicsMeshInfo) and slot 85 (+0x154, SetPhysicsMeshBankIndex,
// the mesh info's first word zero-extended).
// Strings: "" @ 0x0122D70E, "CTCCreatedEntity" @ 0x0123AA60.
// Shape: the sibling of CreateObject. A failed lookup / factory call / dead building falls through to the thing manager's
// failure flag (+0xC8); success ends with `continue` (the `jmp` to the loop increment).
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
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_CREATE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHINGPHYSICSMESHINFO
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_SETERRORFLAG
#define FABLE_RETAIL_IS_THING_ALIVE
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
#include "engine/ThingAlive.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingPhysicsMeshInfo.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingManager.h"
#include "engine/CTCMeshAutomaticEntityCreator.h"

void CTCMeshAutomaticEntityCreator::CreateBuilding(const CCharString& dummy_name, const CCharString& def_name,
                                                   NGraphicAppearance::CTCGraphicAppearance* appearance)
{
    for (long i = 0; i < appearance->GetNoDummyObjects(dummy_name, 1.0f); ++i) {
        C3DVector position;
        CRightHandedSet orientation;
        appearance->GetDummyObject(dummy_name, i, 0, position, orientation, 1.0f);
        if (PeekWorldMap().IsPosInMap(position)) {
            long def_index = GetDefinitionManager().GetDefGlobalIndexFromName(def_name);
            if (def_index) {
                CThingBuilding* building;
                {
                    CCharString script_name("");
                    building = CThingBuilding::Create(def_index, position, -1, script_name);
                }
                if (IS_THING_ALIVE(building)) {
                    float scale = ParentThing->GetTCGraphicAppearance()->GetScale();
                    if (scale != 1.0f)
                        building->GetTCGraphicAppearance()->SetScale(scale);
                    building->GetPhysicsTC()->ResetRHSet(orientation);
                    const CThingPhysicsMeshInfo* mesh_info = building->GetPhysicsTC()->GetPhysicsMeshInfo();
                    if (mesh_info)
                        building->GetPhysicsTC()->SetPhysicsMeshBankIndex(mesh_info->BankIndex);
                    building->SetAsCreatedByOwnerThingCreation(true);
                    building->AddTC("CTCCreatedEntity", false, 0);
                    CTCCreatedEntity* created_entity;
                    building->GetTC(&created_entity);
                    created_entity->SetPCreator(*ParentThing);
                    AddThingToOwnerTC(*building);
                    continue;
                }
            }
            GetThingManager().SetErrorFlag(true);
        }
    }
}
