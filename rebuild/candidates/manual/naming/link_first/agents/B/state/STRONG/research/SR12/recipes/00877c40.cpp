// Leaf: ?IsLineOfSight@CTools@NCameraModes@@QBE_NABVC3DVector@@0AAV3@1AAMPAPBVCThing@@W4ELOSTest@12@_N@Z
// 00877840 NCameraModes::CTools::IsLineOfSight -- Tests the camera ray and returns the nearest blocking hit.
// Retail: 0x00877840, 1023 bytes, thiscall.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_LANDSCAPEFROMTO
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_LINEOFSIGHT_PASS24
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_PASS22_LOS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_SCAN_THINGS_PASS30
#define FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCCameraCollision.h"
#include "engine/CTCHitLocations.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CMeshIntersectionData.h"
extern const float DELTA_NOTIONAL_ZERO;

namespace NCameraModes {
#pragma auto_inline(off)
bool CTools::GetThingPointIntersectionFromTo(const std::vector<const CThing*>& things, const C3DVector& from, const C3DVector& to,
    C3DVector& hitPos, C3DVector& hitNormal, const CThing** hitThing, bool useCameraMeshes, ELOSTest test) const
{
    const CThing* closestThing = 0;
    float closestDistanceSquared = (to - from).GetSquaredMagnitude();
    C3DVector direction = to - from;
    direction.AccurateNormalise();
    C3DVector closestPos;
    C3DVector closestNormal;
    for (std::vector<const CThing*>::const_iterator it = things.begin(); it != things.end(); ++it) {
        const CThing* thing = *it;
        if (thing && !thing->IsDead()) {
            unsigned long flags = thing->GetTypeFlags();
            if ((!(flags & 8) || (test & 8)) && (flags & 2)) {
                C3DVector pos;
                C3DVector normal;
                bool hit = false;
                if (useCameraMeshes) {
                    const CTCCameraCollision* cameraCollision;
                    if (!thing->PeekTC(&cameraCollision) || !cameraCollision->HasCameraPhysicsMeshObject())
                        cameraCollision = 0;
                    if (cameraCollision) {
                        CPhysicsMeshObject mesh = cameraCollision->GetCameraPhysicsMeshObject();
                        CMeshIntersectionData data;
                        if (mesh.GetPointIntersectionFromTo(from, to, data)) {
                            hit = true;
                            pos = data.IntersectionPosition;
                            normal = data.Normal * -1.0f;

                        }
                    }
                    if (!hit) {
                        const CTCHitLocations* hitLocations;
                        if (thing->PeekTC(&hitLocations)) {
                            C3DVector locationPos;
                            C3DVector locationNormal;
                            if (hitLocations->GetPCombatFirstHitLocationIntersectionWithFiniteLine(from, to, locationPos, locationNormal, 0.25f)) {
                                if (cameraCollision || static_cast<const CThingPhysical*>(thing)->IsThingAbleToComeBetweenCameraAndObservedThing()) {
                                    C3DVector centre;
                                    float radius;
                                    hitLocations->GetBoundingSphere(centre, radius, true);
                                    C3DVector testPos;
                                    C3DVector testNormal;
                                    C3DVector start = direction * radius * 2.5f + to;
                                    if (hitLocations->GetPCombatFirstHitLocationIntersectionWithFiniteLine(start, to - direction * 0.2f, testPos, testNormal, 0.25f)) {
                                        pos = locationPos;
                                        normal = locationNormal;
                                        hit = true;
                                    }
                                } else {
                                    pos = locationPos;
                                    normal = locationNormal;
                                    hit = true;
                                }
                            }
                        }
                    }
                } else {
                    const CTCHitLocations* hitLocations;
                    if (thing->PeekTC(&hitLocations) &&
                        hitLocations->GetPCombatFirstHitLocationIntersectionWithFiniteLine(from, to, pos, normal, 0.25f))
                        hit = true;
                }
                if (hit) {
                    float distanceSquared = (pos - from).GetSquaredMagnitude();
                    if (distanceSquared < closestDistanceSquared) {
                        closestDistanceSquared = distanceSquared;
                        closestPos = pos;
                        closestNormal = normal;
                        closestThing = thing;
                    }
                }
            }
        }
    }
    if (closestThing) {
        *hitThing = closestThing;
        hitPos = closestPos;
        hitNormal = closestNormal;
        return true;
    }
    return false;
}

bool CTools::IsLineOfSight(const std::vector<const CThing*>& thing_list, const C3DVector& from, const C3DVector& to, C3DVector& collision_pos,
                           C3DVector& normal_vector, float& cam_radius, const CThing** pphit_thing, ELOSTest test_flags, bool camera_test) const
{
    if (!((from - to).GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO))
        return true;
    bool intersection_occured = false;
    float best_cam_rad = 0.0f;
    const CThing* pbest_thing = 0;
    C3DVector best_pos;
    C3DVector best_normal;
    {
        C3DVector test_pos, test_normal;
        const CThing* ptest_thing;
        if ((test_flags & 9) && GetThingPointIntersectionFromTo(thing_list, from, to, test_pos, test_normal, &ptest_thing, camera_test, test_flags)) {
            float test_cam_rad = CameraMeshOffsetDistance;
            if ((ptest_thing->GetTypeFlags() & 8) && (test_flags & 8))
                test_cam_rad = CameraCreatureOffsetDistance;
            best_cam_rad = test_cam_rad;
            best_pos = test_pos;
            best_normal = test_normal;
            pbest_thing = ptest_thing;
            intersection_occured = true;
        }
    }
    if (test_flags & 4) {
        C3DVector test_pos, test_normal;
        if (GetThemePointIntersectionFromTo(from, to, test_pos, test_normal, true)) {
            float test_cam_rad = CameraThemeOffsetDistance;
            if (!intersection_occured || (test_pos - from).GetSquaredMagnitude() < (best_pos - from).GetSquaredMagnitude()) {
                best_pos = test_pos;
                best_normal = test_normal;
                best_cam_rad = test_cam_rad;
            }
            intersection_occured = true;
        }
    }
    if (test_flags & 0x10) {
        C3DVector test_pos, test_normal;
        if (GetThemePointIntersectionFromTo(from, to, test_pos, test_normal, false)) {
            float test_cam_rad = CameraThemeOffsetDistance;
            if (!intersection_occured || (test_pos - from).GetSquaredMagnitude() < (best_pos - from).GetSquaredMagnitude()) {
                best_pos = test_pos;
                best_normal = test_normal;
                best_cam_rad = test_cam_rad;
            }
            intersection_occured = true;
        }
    }
    if (test_flags & 2) {
        C3DVector test_pos, test_normal;
        if (GetLandscapePointIntersectionFromTo(from, to, test_pos, test_normal, camera_test)) {
            float test_cam_rad = CameraLandscapeOffsetDistance;
            if (!intersection_occured || (test_pos - from).GetSquaredMagnitude() < (best_pos - from).GetSquaredMagnitude()) {
                best_pos = test_pos;
                best_normal = test_normal;
                best_cam_rad = test_cam_rad;
            }
            intersection_occured = true;
        }
    }
    if (intersection_occured) {
        collision_pos = best_pos;
        normal_vector = best_normal;
        cam_radius = best_cam_rad;
        *pphit_thing = pbest_thing;
        return false;
    }
    return true;
}
#pragma auto_inline(on)

bool CTools::IsLineOfSight(const C3DVector& from, const C3DVector& to, C3DVector& collision_pos, C3DVector& normal_vector, float& cam_radius,
                           const CThing** pphit_thing, ELOSTest test_flags, bool camera_test) const                        // 0x00877C40
{
    std::vector<const CThing*> thing_list;
    for (std::vector<CIntelligentPointer<const CThing> >::const_iterator it = ScanThings.begin(); it != ScanThings.end(); ++it) {
        if (it->GetPItem() && !((const CThing*)it->GetPItem())->IsDead())
            thing_list.push_back((const CThing*)it->GetPItem());
    }
    return IsLineOfSight(thing_list, from, to, collision_pos, normal_vector, cam_radius, pphit_thing, test_flags, camera_test);
}
}
