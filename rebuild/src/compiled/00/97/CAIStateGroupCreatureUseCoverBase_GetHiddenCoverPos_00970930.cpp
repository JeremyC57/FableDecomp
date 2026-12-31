// CAIStateGroup_CreatureUseCoverBase::GetHiddenCoverPos(C3DVector&, CThing*) -- with a live enemy, aim behind the cover (away from the enemy, 0.75 of twice the cover radius, at least 1.5) and ask the creature's navigation for a nearby wander position it can reach
// Leaf: ?GetHiddenCoverPos@CAIStateGroup_CreatureUseCoverBase@@IAE_NAAVC3DVector@@ABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00970930, length 384 bytes (`ret 8`).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound const @ 0x004365B0 (interface 7 =
//          CTCCreatureNavigation, bit 7 of +0x20), CThing::GetPos @ 0x004C73D0, C3DVector::AccurateNormalise @ 0x00A14440
//          (manifest "GetScaled" is wrong: in place, no args), CTCCreatureNavigation::GetNearbyWanderPosition @ 0x006CB6E0,
//          CTCCreatureNavigation::IsAbleToNavigateFromPosToPos @ 0x006CB620.
// Globals: 1.5f @ 0x0125AADC, 0.75f @ 0x01238174, 0.15f @ 0x012786A8.
// Shape: the navigation component comes from the masked-dword HasTC test (byte sign test) + one-ternary GetTC; the offset
//          is spelled per component with the repeated (radius * 0.75f) so the CSE dies on the Z multiply (; an
//          inline operator*(float) keeps its parameter live: fld z / fmul st(1) / fstp st(0)).
// Layout: engine/CAIStateGroup_CreatureUseCoverBase.h (enemy CIntelligentPointer at +0x14); the cover's +0x60 pointee's
//          +0x34 float is its radius (descriptive).
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CTCCREATURENAVIGATION_ONEPOINTLOS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_COVERLIST
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_ADVANCE
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_TYPED_COVERLIST
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_TAKECOVER
#define FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOCCUPIED
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CThingAICreature.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_CreatureUseCoverBase.h"
#include "engine/CTCSinglePersonOccupiable.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CTCPhysicsBase.h"

bool CAIStateGroup_CreatureUseCoverBase::GetHiddenCoverPos(C3DVector& result, const CThing& cover)
{
    if (!IS_THING_ALIVE(PTargetThing))
        return false;
    const CTCCreatureNavigation* navigation;
    GetCreature().PeekTC(&navigation);
    const C3DVector& enemy_pos = PTargetThing->GetPos();
    const C3DVector& cover_pos = cover.GetPos();
    C3DVector away(cover_pos.X - enemy_pos.X, cover_pos.Y - enemy_pos.Y, 0.0f);
    away.AccurateNormalise();
    float radius = cover.GetPhysicsTC()->GetRadius() * 2.0f;
    if (radius < 1.5f)
        radius = 1.5f;
    C3DVector offset(away.X * (radius * 0.75f), away.Y * (radius * 0.75f), away.Z * (radius * 0.75f));
    C3DVector target = cover.GetPos() + offset;
    if (navigation->GetNearbyWanderPosition(target, radius * 0.15f, result, false)
        && navigation->IsAbleToNavigateFromPosToPos(GetCreature().GetPos(), result, 2.0f))
        return true;
    return false;
}
