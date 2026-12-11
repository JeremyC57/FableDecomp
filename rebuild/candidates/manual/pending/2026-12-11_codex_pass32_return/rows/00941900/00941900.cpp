// Leaf: ?IsRunnable@CAIStateGroup_KidPlayHopscotch@@MAE_NXZ
// Inline-budget: keep the 91-byte board predicate callable inside the 116-byte search while exposing its body to the VC7.1 compiler.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY_MASK_PASS26
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_ACTIONPOINTFREE_PASS26
#define FABLE_RETAIL_HOPSCOTCH_FILTER_BODY
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_CTHINGOBJECT_STATGETTYPE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_HOPSCOTCH_FILTER_CALLED
#include "fable_assert.h"
#include "engine/C3DVector.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CAIBrain.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CThingSearchTools.h"
#include "engine/CIsFreeHopscotchBoard.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_KidPlayHopscotch.h"

bool CAIStateGroup_KidPlayHopscotch::IsRunnable()
{
    if (CWorld::GetFrame() > CreationFrame) {
        ActivationFrequency = float(ActivationCount)*FramesPerMin / float(CWorld::GetFrame()-CreationFrame);
        if (Fatigued) {
            if (ActivationFrequency < 6.0f)
                Fatigued=false;
        } else if (ActivationFrequency > 6.5f) {
            Fatigued=true;
        }
    }
    if (!Fatigued) {
        CThingObject* phopscotch;
        if (PeekThingSearchTools().GetPBestLeafThing(CIsFreeHopscotchBoard(), CThingCompare_Nearest(GetCreature().PeekPos()), &phopscotch)) {
            CTCSingleUserActionPoints* ptc_hopscotch;
            // The release success assertion still evaluates GetTC. The editor reports failures at line 89.
            if (!phopscotch->GetTC(&ptc_hopscotch)) {
                FABLE_RETAIL_ASSERT(false);
            }
            CRightHandedSet rhset;
            if (ptc_hopscotch->GetFreeActionPoint(GetCreature(),StartPos,rhset,HopscotchStartIndex)) {
                HopscotchForwardVec=rhset.GetForward();
                HopscotchRightVec=rhset.GetRight();
                FABLE_RETAIL_ASSERT(HopscotchForwardVec.IsNonZero());
                FacePos=StartPos+HopscotchForwardVec*10.0f;
                PHopscotchBoard=phopscotch;
                return true;
            }
        }
    }
    return false;
}
