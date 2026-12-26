// CAIStateGroup_MinionSitAtSchool::GetPOwnerObject(CThing** out) -- return the creature building when it is alive.
// Leaf: ?GetPOwnerObject@CAIStateGroup_MinionSitAtSchool@@MAE_NPAPAVCThing@@@Z
// Identity: proven; own RTTI 0128B674 slot16 and exact protected virtual PDB bool(CThing**) API; PBrain+4->Creature+24->WorkBuilding+0x170; actual inherited CBaseIntelligentPointer::GetPItem00A01B50.
// Visible callee: original landed00A01B50 body with private const ClearData and mutable private PData, unchanged actual object/refcount semantics.
// Layout: shared CAIBrain/CThingAICreature headers included unchanged; typed tracked-pointer projection over named opaque building field. Shared state-group headers flatten CBaseClass polymorphism and omit protected virtual API, so local actual CAIStateGroupBase/UsesSeat/MinionSitOnSeatBase chain models only inherited PBrain+4. Building primary CThing base is+0 from RTTI, no building fields or size used.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroup_MinionSitAtSchool.h"

inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }

bool CAIStateGroup_MinionSitAtSchool::GetPOwnerObject(CThing** out)
{
    CThing* owner = GetCreature().GetWorkBuilding();
    if (owner != 0) {
        *out = owner;
        return true;
    }
    return false;
}
