//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Naming (NF439 gen, 2026-11-25): callee 0x008648A0 binds its PDB spelling ?IsWillingToAttackTarget@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@@Z (T1 target; was the free stand-in ?cons_construct_008648a0@@YIXPAXPAUPair@@@Z).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006a7570 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??RCThingFilter_IsAICreatureWillingToAttack@@QBE_NABVCThingCreatureBase@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NCREATUREAI_WILLING_TO_ATTACK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NCreatureAI.h"
#include "engine/CThingFilter_IsAICreatureWillingToAttack.h"

bool CThingFilter_IsAICreatureWillingToAttack::operator()(const CThingCreatureBase& thing) const
{
    return NCreatureAI::IsWillingToAttackTarget(&SourceCreature, &thing);
}
