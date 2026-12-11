// Leaf: ?IsVolumeInViewingFrustrum@CGameCameraManager@@UBE_NABVC3DVector@@M@Z
// Flags: /O2 /Oy /W3
// FableWin 022038E0 and Ego_r 006BEF20 preserve this const virtual member and its original spelling.
// FableWin calls GetCameraMode, GetCameraTools and C3DVector::Cross. Its Cross at 01D8E950 forwards to operator^.
// Bracket: grouping each leading product and the X and Z differences
// preserves the 00698299 first-query schedule and the 00C25875..00C2587F standalone x87 operand order.
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR_CROSS_GROUP_LEADING_PRODUCTS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCAMERA_FOV
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ISPOSINVIEWINGFRUSTRUM
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETOBSERVEDPOS_INLINE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCamera.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CBase.h"
#include <math.h>
extern const float DELTA_NOTIONAL_ZERO;

bool CGameCameraManager::IsVolumeInViewingFrustrum(const C3DVector& origin, float radius) const
{
    FABLE_RETAIL_ASSERT(GetCameraMode() != NULL);
    float fov = GetCamera().GetFOV();
    C3DVector cam_pos = GetCameraMode()->GetPosition();
    C3DVector cam_look_at = GetCameraMode()->GetObservedPos();
    C3DVector line = cam_look_at - cam_pos;
    C3DVector perp;
    if (fabs(line.Y) > DELTA_NOTIONAL_ZERO) {
        perp.X = 1.0f;
        perp.Z = 1.0f;
        perp.Y = -((line.X + line.Z) / line.Y);
    } else if (fabs(line.Z) > DELTA_NOTIONAL_ZERO) {
        perp.X = 1.0f;
        perp.Y = 1.0f;
        perp.Z = -((line.X + line.Y) / line.Z);
    } else {
        return false;
    }
    perp.AccurateNormalise();
    C3DVector other_perp = perp.Cross(line);
    other_perp.AccurateNormalise();
    bool one_line_in =
        GetCameraTools().IsPosInViewingFrustrum(origin + perp * radius, cam_look_at, cam_pos, fov) &&
        GetCameraTools().IsPosInViewingFrustrum(origin - perp * radius, cam_look_at, cam_pos, fov);
    bool other_line_in =
        GetCameraTools().IsPosInViewingFrustrum(origin + other_perp * radius, cam_look_at, cam_pos, fov) &&
        GetCameraTools().IsPosInViewingFrustrum(origin - other_perp * radius, cam_look_at, cam_pos, fov);
    return one_line_in && other_line_in;
}
