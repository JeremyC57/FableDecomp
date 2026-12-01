// Leaf: ?UpdateDynamicHitThings@CTCDExplosion@@AAEXMM@Z
// Flags: /Gr
// Inline-budget: 0080ECC0 and 0080EB80 both call the 82-byte 0080E480 filter; without its out-of-line boundary the rough-area body grows from 643 to 712 bytes. /Ob1 also leaves 712; /d2inlS50 loses one indexed copy, and /d2inlS200 makes the primary 862 bytes.
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_EXPLOSION_HITS_PASS29
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_TRANSFORM_PASS30
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_CTOR
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
#define FABLE_RETAIL_CHITPARAMETERS_SPECIALABILITY
#define FABLE_RETAIL_CFILTER_BIND5_ONLY_PASS30
#define FABLE_RETAIL_CTCDEXPLOSION_DYNAMIC_HITS_PASS30
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#define FABLE_RETAIL_C3DVECTOR_TOCOORDI
#include "engine/CThing.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CTCMapwho.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_IsNotList.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/TargetingPlayerSupport.h"
#include "engine/CThingCreatureBase.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCDExplosion.h"
#include "engine/tcd_explosion_filters.h"
#include "stlport/fable_algorithm.h"
#include "engine/CHitParameters.h"
#include "engine/EDamageAttribute.h"

void CTCDExplosion::UpdateDynamicHitThings(float inner_rad, float outer_rad)
{
    const C3DVector& base_pos = GetParentThing().GetPos();
    C2DBoxI area(base_pos.ToC2DCoordI(), (long)outer_rad);

    std::vector<const CThing*> things_to_ignore;
    std::transform(ImmuneThings.begin(), ImmuneThings.end(),
                   std::back_inserter(things_to_ignore), CGetThingFromIntelligentPointer());
    std::vector<const CThing*> specified_things_to_hit;
    std::transform(SpecifiedThingsToHit.begin(), SpecifiedThingsToHit.end(),
                   std::back_inserter(specified_things_to_hit), CGetThingFromIntelligentPointer());

    std::list<CThingCreatureBase*> creature_list;
    GetThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(
        area, GFFilter_Bind5(CThingFilter_IsNot(GetParentThing()), CThingFilter_IsNotList(things_to_ignore),
                             CThingFilter_In2DRange(base_pos, outer_rad),
                             std::not1(CThingFilter_In2DRange(base_pos, inner_rad)),
                             CThingFilter_IsAffectedByExplosions()), creature_list);

    for (std::list<CThingCreatureBase*>::iterator it = creature_list.begin(); it != creature_list.end(); ++it) {
        CThingCreatureBase* pcreature = *it;
        if (specified_things_to_hit.empty() ||
            std::find(specified_things_to_hit.begin(), specified_things_to_hit.end(), pcreature) != specified_things_to_hit.end()) {
            C3DVector hit_position(base_pos);
            C3DVector hit_direction = pcreature->GetPos() - base_pos;
            hit_direction.Z = 0.0f;
            if (hit_direction.IsNonZero())
                hit_direction.AccurateNormalise();
            CHitParameters hit_parameters(0, &GetParentThing(), 0, hit_position, hit_direction, false, false, false, false);
            hit_parameters.AddDamageWithAttribute(DAMAGE_EXPLOSION, MaxDamage);
            pcreature->OnHit(hit_parameters);
            HitThings.push_back(CIntelligentPointer<CThing>(pcreature));
        }
    }
}
