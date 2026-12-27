// CThingAICreature::Create(def_index, position, creation_type, init) -- allocates and builds an AI creature, gives it its physics and activates it; null when a step
//   fails
// Leaf: ?Create@CThingAICreature@@SIPAV1@JABVC3DVector@@JABVCThingAICreatureInit@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00833800, 197 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CThing::operator new 0x004C7380, CThingAICreature::CThingAICreature 0x00831F80, CThingAICreature::ConstructFromParams 0x00830360,
//   CTCParamsPhysicsBase::CTCParamsPhysicsBase 0x006A06E0, CThing::DoActivationSequence 0x004C9CA0.
// Class table in the object: 0x0125C818 (CTCParamsPhysicsBase), the parameters on the stack.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_CTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGAICREATURE_CONSTRUCT
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_CTOR_BODY
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_RIGHT_COMPONENTS
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCParamsPhysicsBase.h"

CThingAICreature* FABLE_FASTCALL CThingAICreature::Create(long def_index, const C3DVector& position, long creation_type, const CThingAICreatureInit& init)
{
    CThingAICreature* creature = new (false) CThingAICreature;
    CThingAICreature* result = 0;
    if (creature) {
        creature->InitialPos = position;
        if (creature->ConstructFromParams(def_index, position, creation_type, init)) {
            creature->GetPhysicsTC()->ConstructFromParams(CTCParamsPhysicsBase(position, CRightHandedSet()));
            if (creature->DoActivationSequence())
                result = creature;
        }
    }
    return result;
}
