// CAIStateGroup_SeekPerceivedThing::Update() -- alert nearby creatures and run toward the perceived thing.
// FableWin 02BD3740. The non-const typed component query fills the const component local.
// Leaf: ?Update@CAIStateGroup_SeekPerceivedThing@@UAEXXZ
// Retail: 0x0091B570, 498 bytes, public virtual thiscall.
#ifndef FABLE_SEEK_PERCEPTION_FIXTURE
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_OPINIONREACTIONROOT_ISRUNNABLE_PASS27
#define FABLE_RETAIL_CTCPERCEIVETHING_ALERTNEARBY_PASS24
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETTHINGMANAGER_PASS24
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_TARGETFACE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_SEEKPERCEIVEDTHING
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER_ACCESSORS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_TCSINROUGHAREA
#define FABLE_RETAIL_CTHINGFILTER_ISPERCEIVINGTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MEM_FUN_PTR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_TCSINROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#include "fable_string.h"
#include "engine/C2DExtentsI.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_IsPerceivingThing.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingAICreature.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_SeekPerceivedThing.h"
#include "engine/CThingManager.h"
#include "stlport/fable_algorithm.h"
#endif

void CAIStateGroup_SeekPerceivedThing::Update()
{
    const CTCPerceiveThing* tc_perception;
    if (GetCreature().GetTC(&tc_perception)) {
        if (tc_perception->IsAwareOfThing()) {
            if (tc_perception->IsAwarenessOfThingDirect()) {
                std::list<CTCPerceiveThing*> tclist;
                const C3DVector pos = GetCreature().GetPos();
                C2DBoxI area((long)(pos.X - 8.0f), (long)(pos.Y - 8.0f),
                              (long)(pos.X + 8.0f), (long)(pos.Y + 8.0f));
                GetThingManager().GetThingSearchTools().GetAllTCsInRoughArea<CTCPerceiveThing>(area,
                    GFFilter_Bind2(
                        CThingFilter_IsPerceivingThing(*tc_perception->GetPerceivedThing()), CThingFilter_IsNot(GetCreature())),
                    tclist);
                // The debug build prints the list size here. Retail proceeds directly to the notification.
                std::for_each(tclist.begin(), tclist.end(), std::mem_fun(&CTCPerceiveThing::SetAsIndirectlyAwareOfPerceivedThing));
            }
            const CAnimationEntry& anim_entry = GetCreature().GetAnimFromName("ALARM", 0);
            CCreatureAction_PlayAnimation action(GetCreature(), anim_entry, CSoundPair(0), false, true, false, 0, 0);
            AIAction_PerformActionTargetFaceAndWait(action, CIntelligentPointer<const CThing>(tc_perception->GetPerceivedThing()), false);
            RunToPerceivedThingPosition();
        }
    }
}

#ifndef FABLE_SEEK_PERCEPTION_FIXTURE
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
inline bool CTCPerceiveThing::IsAwareOfThing() const
{
    return AwarenessTimer != 0.0f;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
