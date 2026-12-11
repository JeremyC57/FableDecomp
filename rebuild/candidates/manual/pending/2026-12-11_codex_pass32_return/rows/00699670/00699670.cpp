// Leaf: ?UpdateHeightLimits@CGameCameraManager@@AAEXXZ
// Flags: /Gr
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
// Retail: 0x00699670, 761 bytes.

#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CAMERA_HEIGHT_GETTERS_PASS32
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDCONTROL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_EARTHQUAKE_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GROUNDFACENORMAL
#define FABLE_RETAIL_CWORLDMAP_PASS22_WATERHEIGHT
#define FABLE_RETAIL_CWORLDMAP_THEMEMINCAMERASIZEZOFFSET
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_PASS22_LOS
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_string.h"
#include "engine/CThingGameObject.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CGameCameraManager.h"
#include "engine/CCameraManagerDef.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/ThingAlive.h"
#include "engine/GFCos.h"
#include "fable_assert.h"

void CGameCameraManager::UpdateHeightLimits()
{
    FABLE_RETAIL_ASSERT(IS_THING_ALIVE(PObservedThing));
    const float WATER_OFFSET = PDef->BaseHeightToKeepAboveWater;
    const float GROUND_OFFSET = PDef->BaseHeightToKeepAboveFlatLandscape;
    const float MAX_HEIGHT_RELATIVE_TO_GROUND = PDef->MaxHeightRelativeToGround;
    const float MAX_ANGLE_BETWEEN_GROUND_NORMAL_AND_UPWARD_VERTICAL_FOR_CONSIDERATION =
        (PDef->AngleBetweenGroundNormalAndVerticalForLandscapeToBeConsideredNotFlat / 360.0f);
    const float MAX_HEIGHT_STEP_FOR_POINT_ACCEPTANCE = PDef->MaxHeightStepForPointAcceptance;
    const float SCAN_LENGTH = 0.0f;
    const int NUM_STEPS = 1;
    // Recorded by both debug builds, optimized out of the original retail body.
    const float stretch = 2.0f;
    const float scale = 0.5f;
    const C3DVector& player_pos = GetObservedThing()->GetPos();
    const CWorldMap& wmap = GetWorld().PeekWorldMap();
    const CThing* pmesh_to_check = GetObservedThing()->GetThingStandingOn();
    std::vector<const CThing*> standing_on_things;
    if (IS_THING_ALIVE(pmesh_to_check))
        standing_on_things.push_back(pmesh_to_check);
    C3DVector cam_pos = player_pos;
    if (GetCameraMode())
        cam_pos = GetCameraMode()->GetPosition();
    float min_max_absolute_height = player_pos.Z + MAX_HEIGHT_RELATIVE_TO_GROUND;
    float max_min_absolute_height = player_pos.Z;
    int count = 0;
    std::vector<C3DVector> posns_to_check;
    posns_to_check.push_back(player_pos);
    while (count < NUM_STEPS * NUM_STEPS) {
        int c_x = count % NUM_STEPS;
        int c_y = count / NUM_STEPS;
        float r_x = (static_cast<float>(c_x) / NUM_STEPS) * SCAN_LENGTH + cam_pos.X - SCAN_LENGTH / 2.0;
        float r_y = (static_cast<float>(c_y) / NUM_STEPS) * SCAN_LENGTH + cam_pos.Y - SCAN_LENGTH / 2.0;
        posns_to_check.push_back(C3DVector(r_x, r_y, cam_pos.Z));
        ++count;
    }
    for (std::vector<C3DVector>::iterator it = posns_to_check.begin(); it != posns_to_check.end(); ++it) {
        const C3DVector& r_pos = *it;
        C3DVector normal = wmap.GetGroundFaceNormalAt(r_pos);
        float cos_thet = normal.Dot(C3DVector(0.0f, 0.0f, 1.0f));
        if (cos_thet > GFCos(MAX_ANGLE_BETWEEN_GROUND_NORMAL_AND_UPWARD_VERTICAL_FOR_CONSIDERATION)) {
            float ground_height = wmap.GetGroundSizeZAt(r_pos);
            float theme_height = wmap.GetThemeMinCameraSizeZOffsetAt(r_pos) + ground_height;
            float water_height = wmap.GetWaterSizeZAt(r_pos);
            float mesh_height = ground_height;
            {
                C3DVector coll_pos;
                C3DVector coll_normal;
                float cam_rad;
                const CThing* phit_thing;
                if (!GetCameraTools().IsLineOfSight(standing_on_things, r_pos, C3DVector(r_pos.X, r_pos.Y, 0.0f),
                    coll_pos, coll_normal, cam_rad, &phit_thing, NCameraModes::CTools::TEST_THINGS, false))
                    mesh_height = coll_pos.Z;
            }
            float min_absolute_height;
            if (mesh_height > theme_height) {
                if (mesh_height > water_height)
                    min_absolute_height = mesh_height + GROUND_OFFSET;
                else
                    min_absolute_height = water_height + WATER_OFFSET;
            } else if (theme_height > water_height)
                min_absolute_height = theme_height + GROUND_OFFSET;
            else
                min_absolute_height = water_height + WATER_OFFSET;
            float max_absolute_height = min_absolute_height + MAX_HEIGHT_RELATIVE_TO_GROUND;
            if (min_absolute_height > max_min_absolute_height)
                max_min_absolute_height = min_absolute_height;
            if (max_absolute_height > min_max_absolute_height)
                min_max_absolute_height = max_absolute_height;
        }
    }
    FABLE_RETAIL_ASSERT(min_max_absolute_height > max_min_absolute_height);
    MinWorldHeight = max_min_absolute_height;
    MaxWorldHeight = min_max_absolute_height;
}
