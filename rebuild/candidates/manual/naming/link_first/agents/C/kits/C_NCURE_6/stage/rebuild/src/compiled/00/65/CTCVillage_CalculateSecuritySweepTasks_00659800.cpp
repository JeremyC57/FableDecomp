// 00659800 CTCVillage::CalculateSecuritySweepTasks
// Leaf: ?CalculateSecuritySweepTasks@CTCVillage@@AAEXXZ
// Caller edit (LF6_CPCALL_1, ruling R4b): FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR declares the counted-pointer (T*) constructor only, so this
//   TU calls the home row 0x0065E2E0 (as retail does) and no longer emits its own pick-any copy of it (65 bytes: this frame-pointer
//   TU's `optimize("y", off)` gave the copy a push ebp / mov ebp,esp frame; retail's home is the 62-byte FPO body). The leaf is unchanged.
// GetTC / PeekTC test UsingComponents themselves (bitset test 0x00410DE0): no copy of HasTC 0x004118C0 in this unit.
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_STLP_FIND_IF_GUARD_BODY_PASS23

#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ORIGINAL_SUM_PASS23
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_STLP_BINARY_COMPOSE
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_COUNT_IF_CALLED_FASTCALL_PASS23
#define FABLE_RETAIL_STLP_FIND_IF_CALLED_PASS23
#define FABLE_RETAIL_SECURITY_SWEEP_LIFETIMES_PASS23
#define FABLE_RETAIL_KID_EVADE_LIFETIMES_PASS23
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ORIGINAL_SETPTR_PASS22
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBASICSTRING_EQ_OUTOFLINE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_GETSTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR   // R4b: the (T*) constructor is its own row 0x0065E2E0 (retail calls it); no copy here
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_VILLAGE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_PROPERTY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCTHINGOWNER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_MEMBERS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_TYPED_MEMBERS
#define FABLE_RETAIL_CWORLD_DEFINITION_REFERENCE_PASS23
#define FABLE_RETAIL_CWORLD_GAMETIME
#define FABLE_RETAIL_CTCBASE_GETWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY_NULLTEST   // NF115: the same-TU GetPBestThing<HasTC,Nearest,CThingAICreature> COMDAT = the 0x0065F744 owner body
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE                // NF115: retail 0x0065F744 calls ??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z 0x006A80A0
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_C3DVECTOR_NORMALISE
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CVILLAGETASKPATROL_CTOR
#define FABLE_RETAIL_CVILLAGETASKPICKCROPS_CTOR
#define FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL   // 0x00410DE0 as in Fable.exe
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE   // 0x0048BC40 as in Fable.exe
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 as in Fable.exe
#include "fable_string.h"
// Name fix (NF202, 2026-11-20, q12231): the element release this row calls is CCountedPointer<CVillageTaskSecuritySweep>::ReleaseData (FableWin.pdb
//   ?ReleaseData@?$CCountedPointer@VCVillageTaskSecuritySweep@@@@QAEXXZ + the body: the destructor is the 5-byte `jmp` COMDAT(s) 0x0065E31E / 0x0065F939);
//   FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY: the destructor stays inline and expands to that out-of-line call.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CDefClassBase.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingMarker.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCThingOwner.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CWorld.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CVillageTaskSecuritySweep.h"
#include "engine/CMainGameComponent.h"
#include <math.h>
#include "engine/CThingCompare_Nearest.h"
#include "engine/HasGuardProperty.h"
#include "stlport/fable_count_if.h"
#include "stlport/fable_algorithm.h"
// Two template members whose homes are speed code (0x004A8D80, 0x004AA6C0) while this unit ends in size mode: the text of the shared headers as
// explicit specializations, compiled here in the command-line mode.
template<> inline CThing* CThingCompare_Nearest::operator()(CThing* a, CThing* b) const
{
    if (!a)
        return b;
    if (!b)
        return a;
    return (a->GetPos() - Pos).GetSquaredMagnitude() < (b->GetPos() - Pos).GetSquaredMagnitude() ? a : b;
}
namespace std {
template<> inline bool binary_compose<logical_or<bool>, CThingFilter_HasTC, CThingFilter_HasTC>::operator()(const CThing& x) const
{
    return _M_fn1(_M_fn2(x), _M_fn3(x));
}
}
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)
#endif
void CTCVillage::CalculateSecuritySweepTasks()
{
    long num_guards;
    CThing* pguard;
    {
                num_guards = std::count_if(VillagePeople.begin(), VillagePeople.end(), HasGuardProperty());
        std::list<CIntelligentPointer<CThingAICreature> >::iterator guard_it =
            std::find_if(VillagePeople.begin(), VillagePeople.end(), HasGuardProperty());
        if (guard_it == VillagePeople.end())
            return;
        pguard = guard_it->Get();
    }
    CTCCreatureNavigation* ptc_navigation = 0;
    pguard->GetTC(&ptc_navigation);
    CThingPlayerCreature* pplayer = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (!pplayer)
        return;
    float radius_of_catchment_circle;
    const C3DVector* exit_position;
    {
    const C3DVector& player_position = pplayer->GetPos();
    CThing* nearest_exit = 0;
    PositionPlayerWasInWhenSecuritySweepCalculated = player_position;
    CMainGameComponent::Get()->GetWorld().PeekMyPlayer()->GetPControlledCreature();
    GetWorld().PeekThingSearchTools().GetPBestThing(
        std::compose2(std::logical_or<bool>(), CThingFilter_HasTC(TCI_REGION_EXIT), CThingFilter_HasTC(TCI_TELEPORTER)),
        CThingCompare_Nearest(PositionPlayerWasInWhenSecuritySweepCalculated), &nearest_exit);
    if (!nearest_exit)
        return;
    radius_of_catchment_circle = InitialSecuritySweepRadius -
        (float)((PeekWorld().GetFrame() - FrameStartedSecuritySweep) / CMainGameComponent::GetConstantFPS()) * 0.4f;
    {
    CThingAICreature* nearest_guard;
    if (GetWorld().PeekThingSearchTools().GetPBestThing(CThingFilter_HasTC(TCI_GUARD),
            CThingCompare_Nearest(PositionPlayerWasInWhenSecuritySweepCalculated), &nearest_guard)) {
        float guard_dist = (PositionPlayerWasInWhenSecuritySweepCalculated - nearest_guard->GetPos()).GetMagnitude2D();
        if (radius_of_catchment_circle > guard_dist) {
            InitialSecuritySweepRadius -= radius_of_catchment_circle - guard_dist;
            radius_of_catchment_circle = guard_dist;
        }
    }
    }
    const float minimumRadius = 2.0f;
    if (SecuritySweepUrgent)
        radius_of_catchment_circle = minimumRadius;
    if (radius_of_catchment_circle < minimumRadius)
        radius_of_catchment_circle = minimumRadius;
    exit_position = &nearest_exit->GetPos();
    }
    C3DVector guard_vector = *exit_position - PositionPlayerWasInWhenSecuritySweepCalculated;
    float distance_to_exit = guard_vector.GetSquaredMagnitude2D();
    if (distance_to_exit < radius_of_catchment_circle * radius_of_catchment_circle)
        radius_of_catchment_circle = (float)sqrt(distance_to_exit) * 0.8f;
    guard_vector.Normalise();
    guard_vector *= radius_of_catchment_circle;
    float angle_per_turn = 1.0f / num_guards;
    for (long c1 = 0; c1 < num_guards; ++c1) {
        float current_angle_mod = 0.0f;
        C3DVector t_guard_vector = guard_vector;
        C3DVector pos_to_go_to;
        while (!ptc_navigation->GetNearestNavigablePosTo(t_guard_vector + PositionPlayerWasInWhenSecuritySweepCalculated, 5.0f, pos_to_go_to)) {
            t_guard_vector = guard_vector;
            if (current_angle_mod >= 0.0f) {
                current_angle_mod += angle_per_turn * 0.2f;
                if (current_angle_mod >= angle_per_turn)
                    goto nextGuard;
            }
            else
                current_angle_mod *= -1.0f;
            t_guard_vector.RotateXY(current_angle_mod);
        }
        SecuritySweepTasks.push_back(CCountedPointer<CVillageTaskSecuritySweep>(
            new CVillageTaskSecuritySweep(pos_to_go_to, 5.0f, PositionPlayerWasInWhenSecuritySweepCalculated, 0.25f)));
    nextGuard:
        guard_vector.RotateXY(angle_per_turn);
    }
}
