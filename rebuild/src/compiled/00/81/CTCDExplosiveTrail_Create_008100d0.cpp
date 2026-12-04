#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
// Leaf: ?Create@CTCDExplosiveTrail@@SIPAVCThing@@JABVC3DVector@@0PBV2@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_WORLDMAP
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_SERIALISETHINGINFO
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_EXPLOSIVE_TRAIL_UPDATE_PASS28
#define FABLE_RETAIL_EXPLOSIVE_TRAIL_CREATE
#define FABLE_RETAIL_CTCBASE_VIRTUALS
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingManager.h"
#include "engine/CWorldMap.h"
#include "engine/CTCDExplosiveTrail.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCParamsPhysicsBase.h"

CThing* FABLE_FASTCALL CTCDExplosiveTrail::Create(long def_index, const C3DVector& pos,
                                                  const C3DVector& initial_direction, const CThing* ptarget)
{
    CThing* pthing = CThing::Create(def_index, 4, CThing::GetPCurrentThingManager()->GetWorldMap().GetMapNumberAt(pos), true);
    CThing* out_pthing = 0;
    if (pthing) {
        CTCDExplosiveTrail* ptcd_trail;
        if (pthing->GetTCDriver(&ptcd_trail)) {
            ptcd_trail->PTarget = ptarget;
            C3DVector facing_dir(initial_direction);
            facing_dir.Z = 0.0f;
            facing_dir.AccurateNormalise();
            // The native call evaluates the physics receiver before constructing its parameters.
            CTCPhysicsBase* physics = pthing->GetPhysicsTC();
            physics->ConstructFromParams(CTCParamsPhysicsBase(pos, CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), facing_dir)));
            if (pthing->DoActivationSequence())
                out_pthing = pthing;
        } else {
            pthing->Kill(false);
        }
    }
    return out_pthing;
}