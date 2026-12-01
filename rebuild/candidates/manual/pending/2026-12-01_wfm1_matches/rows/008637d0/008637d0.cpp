// CThingBodyReorienter::CheckForNewBodyReorientationAngle()
// Leaf: ?CheckForNewBodyReorientationAngle@CThingBodyReorienter@@AAEXXZ
// Flags: /Gr
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CHECK_BODY_REORIENTATION_PASS30
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_NAMED_SQUARED
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_GFANGLES_GET_ROUNDED_ANGLE_FORCEINLINE
#include "fable_assert.h"
#define FABLE_RETAIL_BODY_REORIENT_SLOPE_PASS29
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_VECTOR
#include <math.h>
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBodyReorienter.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CMeshIntersectionData.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include <math.h>
#include "engine/GFAngles.h"

extern const CCharString HEAD_POS_HELPER_NAME;
extern const CCharString EYE_LEFT_DUMMY_OBJECT_NAME;
extern const CCharString MAIN_FOCAL_POSITION_NAME;

void CThingBodyReorienter::CheckForNewBodyReorientationAngle()
{
    C3DVector head_pos;
    CRightHandedSet rhset;
    if (!Body->GetTCGraphicAppearance()->GetHelperPoint(HEAD_POS_HELPER_NAME, 0, 0, head_pos, 1.0f)) {
        if (!Body->GetTCGraphicAppearance()->GetDummyObject(EYE_LEFT_DUMMY_OBJECT_NAME, 0, 0, head_pos, rhset, 1.0f)) {
            if (!Body->GetTCGraphicAppearance()->GetHelperPoint(MAIN_FOCAL_POSITION_NAME, 0, 0, head_pos, 1.0f)) {
                BodyReorientationDone = true;
                return;
            }
        }
    }

    C3DVector foot_pos = Body->GetPos();
    CMeshIntersectionData data;
    float current_xy = Body->GetPhysicsTC()->GetFacingAngleXY();
    std::vector<float> reorientation_angles;
    std::vector<float> normal_angles;

    if (false) {} else
    for (std::vector<CIntelligentPointer<CThing> >::iterator it = PossibleIntersectingThings.begin();
         it != PossibleIntersectingThings.end(); ++it) {
        CThing* thing = it->Get();
        if (thing) {
            CPhysicsMeshObject physics_object = thing->GetPhysicsTC()->GetPhysicsMeshObject();
            if (physics_object.GetPointIntersectionFromTo(foot_pos, head_pos, data)) {
                C3DVector normal = -data.Normal;
                if (fabs(normal.Z) < 0.3f || thing->GetPhysicsTC()->IsPhysicsMeshImpassable()) {
                    normal.Z = 0.0f;
                    if (normal.GetSquaredMagnitude() > 0.01f) {
                        normal.Normalise();
                        normal_angles.push_back(normal.GetAngleXY());
                        C3DVector perpendicular = normal.CrossWithUp();
                        if (RotationDirection == RD_NULL) {
                            C3DVector body_line = head_pos - foot_pos;
                            body_line.Z = 0.0f;
                            if (perpendicular.Dot(body_line) > 0.0f)
                                RotationDirection = RD_CLOCKWISE;
                            else
                                RotationDirection = RD_ANTI_CLOCKWISE;
                        }
                        float final_xy;
                        if (RotationDirection == RD_CLOCKWISE)
                            final_xy = perpendicular.GetAngleXY();
                        else {
                            C3DVector opp_perp = perpendicular * -1.0f;
                            final_xy = opp_perp.GetAngleXY();
                        }
                        reorientation_angles.push_back(final_xy);
                    }
                }
            }
        }
    }

    long total = reorientation_angles.size();
    if (total > 0) {
        HaveFinalReorientationAngle = true;
        FinalReorientationAngleXY = reorientation_angles[0];
        if (total > 1) {
            FinalReorientationAngleXY = 0.0f;
            for (long c1 = 0; c1 < total; ++c1) {
                float this_angle = normal_angles[c1];
                FinalReorientationAngleXY += this_angle;
            }
            FinalReorientationAngleXY /= total;
        }
        FinalReorientationAngleXY = GET_ROUNDED_ANGLE(FinalReorientationAngleXY);
    }
}
