// CAIStateGroup_MinionPutOutFires::IsRunnable() -- with perception: clear the fire target, find the nearest burning thing within the creature's extended sight radius (2D) and latch it; runnable when that fire is alive
// Leaf: ?IsRunnable@CAIStateGroup_MinionPutOutFires@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00935AD0, length 368 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x34 = CTCPerceiveThing, bit 20 of +0x24),
//          CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (temporary CIntelligentPointer<CThing>, vtable 0x01244344),
//          CTCPerceiveThing::GetSightRadius @ 0x007448F0 (respelled 2026-11-16: it reads SightRadius +0x40; GetExtendedSightRadius is 0x00744950), CThing::GetPos @ 0x004C73D0,
//          CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000, CThingSearchTools::GetPBestLeafThing<CFilter_Bind2<
//          burning, CThingFilter_In2DRange>, CThingCompare_Nearest, CThing> @ 0x00936070 (the manifest instance name is
//          propagated from an identical body).
// Shape: the radius is a named float read before the search; arguments right to left: the nearest comparator copies
//          the position first, then the 2D range filter copies it again with the radius; the bind holds both filters
//          by reference; the target pointer is assigned through frame temporaries.
// Name fix (agentNF23): SetPItem takes the PDB CBaseObject* (Ego_r.pdb / FableWin.pdb ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z, 0x00A01B90); the argument is cast to CBaseObject* as CIntelligentPointer<T>::SetPointer does.
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#define FABLE_RETAIL_CAISTATEGROUP_MINIONPUTOUTFIRES_ISRUNNABLE
#define FABLE_RETAIL_MINIONPUTOUTFIRES_PASS27
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_GETSIGHTRADIUS
#define FABLE_RETAIL_THINGFILTERS_AND
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CAIStateGroup_MinionPutOutFires.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/CThingFilter_IsOnFire.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingSearchTools.h"

bool CAIStateGroup_MinionPutOutFires::IsRunnable()
{
    CTCPerceiveThing* ptc_perceive;
    if (GetCreature().GetTC(&ptc_perceive)) {
        CThingBuilding* pbuilding = 0;
        PBuildingOnFire = CIntelligentPointer<CThingBuilding>(0);
        float radius = ptc_perceive->GetSightRadius();
        if (PeekThingSearchTools().GetPBestLeafThing(GFFilter_Bind2(CThingFilter_IsOnFire(), CThingFilter_In2DRange(GetCreature().GetPos(), radius)),
                CThingCompare_Nearest(GetCreature().GetPos()), &pbuilding)) {
            PBuildingOnFire = CIntelligentPointer<CThingBuilding>(pbuilding);
            if (IS_THING_ALIVE(PBuildingOnFire))
                return true;
        }
    }
    return false;
}
