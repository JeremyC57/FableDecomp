// CCreatureAction_UseObject::Initialise() -- select the nearest authored action dummy or a bounding approach point.
// FableWin 02212CD0, Ego_d creature_action_use.obj.
// Leaf: ?Initialise@CCreatureAction_UseObject@@UAEXXZ
// Retail: 0x006A03A0, 825 bytes, thiscall.
// Flags: /Gr
#ifndef FABLE_USEOBJECT_FIXTURE
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_PERSONALSPACE_PASS24
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_USEOBJECT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT2
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_USEOBJECT_PASS24
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_UseObject.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

extern const CCharString ACTION_POINT;
float FABLE_FASTCALL GFGet2DDistance(const C2DCoordI& first, const C2DCoordI& second);

#endif

void CCreatureAction_UseObject::Initialise()
{
    CCreatureActionBase::Initialise();
    TotalTime = -9;
    ActionTime = -9;
    bool init_success = false;
    std::vector<CCharString> dummy_object_names;
    NGraphicAppearance::CTCGraphicAppearance* ptc_graph = PUsedThing->GetTCGraphicAppearance();
    if (ptc_graph) {
        ptc_graph->GetDummyObjectNamesStartingWith(dummy_object_names, ACTION_POINT);
        std::sort(dummy_object_names.begin(), dummy_object_names.end());
        long index = 0;
        if (!dummy_object_names.empty()) {
            init_success = true;
            if (!ptc_graph->GetDummyObject(dummy_object_names[0], 0, 0, DummyPos, Dummy, 1.0f)) {
                FABLE_RETAIL_ASSERT_ARM(false);
            }
            for (long c_name = 1; c_name < dummy_object_names.size(); ++c_name) {
                C3DVector pos;
                CRightHandedSet rhset;
                if (dummy_object_names[c_name] == dummy_object_names[c_name - 1])
                    ++index;
                else
                    index = 0;
                if (!ptc_graph->GetDummyObject(dummy_object_names[c_name], index, 0, pos, rhset, 1.0f)) {
                    FABLE_RETAIL_ASSERT_ARM(false);
                }
                if ((pos - PCreature->GetPos()).GetSquaredMagnitude2D() <
                    (DummyPos - PCreature->GetPos()).GetSquaredMagnitude2D()) {
                    DummyPos = pos;
                    Dummy = rhset;
                }
            }
        }
    }
    if (!init_success) {
        PUsedThing->GetPhysicsTC()->GetBoundingInfo(DummyPos, Proximity);
        Proximity += PCreature->GetPersonalSpaceRadius() * 2.0f;
    }
    UsingDummy = true;
    if (GFGet2DDistance(DummyPos.ToC2DCoordI(), PCreature->GetPos().ToC2DCoordI()) <
        PCreature->GetPersonalSpaceRadius() * 2.0f &&
        fabsf(DummyPos.Z - PCreature->GetPos().Z) < 2.5f) {
        MovingToDummy = false;
        if (Proximity == 0.0f)
            TurningToDummy = AllowTurn;
    } else {
        MovingToDummy = true;
        TurningToDummy = false;
    }
    MovingToDummy = false;
    TurningToDummy = false;
    PreviousPhysicsComponent = 0;
}
