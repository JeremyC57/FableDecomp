// NCameraModes::CTools::IsLineOfSight(const C3DVector& from, const C3DVector& to, C3DVector& hitPos, C3DVector& hitNormal, float& distance, const CThing** hitThing, ELOSTest test, bool flag) const -- collect the live things of the camera scan list and run the thing-vector IsLineOfSight overload with them
// Leaf: ?IsLineOfSight@CTools@NCameraModes@@QBE_NABVC3DVector@@0AAV3@1AAMPAPBVCThing@@W4ELOSTest@12@_N@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00877C40, length 215 bytes (`ret 20h`; 224 with padding).
// Naming: Ego_r.pdb has two NCameraModes::CTools::IsLineOfSight overloads, in this TU order: the thing-vector one
//   ?IsLineOfSight@CTools@NCameraModes@@QBE_NABV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@ABVC3DVector@@1AAV5@2AAMPAPBVCThing@@W4ELOSTest@12@_N@Z
//   (0x85E280 = retail 0x00877840, called here) and this one without the vector (0x85E770; eight arguments = `ret 20h`).
//   "IsLineOfSightFiltered" is the forge autoname, not a PDB name; the landed AddIncidentalAttractorLookAt 0x0084E2C0 already
//   calls this address as the plain overload. FINDINGS chunk 401.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x3 per element), the vector's _M_insert_overflow(pos, x,
// __true_type, 1, true) @ 0x0049C370 (manifest "Std_Vector_Insert_Range"), CTools::IsLineOfSight(const
// vector<const CThing*>&, ...) const @ 0x00877840, free @ 0x00BFEA14 (the vector storage).
// Layout (Ego_r.pdb, as the landed CTools::FrameUpdate 0x00877D20): CTools ScanThings (vector<CIntelligentPointer<
// CThing const> >, 8-byte elements) +0x04; retail CThing state bits +0x91 (Dead = bit 0).
// Shape: the STLport `_Vector_base` + alloc-proxy local (one zero register), the landed inline push_back (placement
// new under its null test; the empty __true_type temporary homed in a dead argument slot); the end pointer is
// re-read every step; the eight arguments are passed straight through. Retail keeps the vector's finish in edi across the
// GetPItem calls: the local does not escape, because _M_insert_overflow and IsLineOfSight are in retail's TU (VC7.1 escape
// is flow-insensitive) -> same-TU stand-ins for both that pass the bounds by value.
// Copies: the grow function 0x0049C370 is stlport/fable_containers.h's, visible and called; the vector overload 0x00877840 and
//   GetThingPointIntersectionFromTo 0x008771A0 stand here with their own landed text (same TU in both PDB orders and in retail: 0x00877840, 0x00877C40, 0x00877D20), so VC7.1 sees that the local vector does not escape.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_LANDSCAPEFROMTO
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_LINEOFSIGHT_PASS24
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_PASS22_LOS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_SCAN_THINGS_PASS30
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCCameraCollision.h"
#include "engine/CTCHitLocations.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CMeshIntersectionData.h"
// Fidelity: same-TU strong definition of 0x008771A0 (retail TU-mate; 0x00877840 hands it the vector)
namespace NCameraModes {
inline bool CTools::GetThingPointIntersectionFromTo(const std::vector<const CThing*>& things, const C3DVector& from, const C3DVector& to,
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
}
// Fidelity: same-TU strong definition of 0x00877840 (retail TU-mate)
extern const float DELTA_NOTIONAL_ZERO;

namespace NCameraModes {
inline bool CTools::IsLineOfSight(const std::vector<const CThing*>& thing_list, const C3DVector& from, const C3DVector& to, C3DVector& collision_pos,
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

bool CTools::IsLineOfSight(const C3DVector& from, const C3DVector& to, C3DVector& collision_pos, C3DVector& normal_vector,
                           float& cam_radius, const CThing** pphit_thing, ELOSTest test_flags, bool camera_test) const
{
    std::vector<const CThing*> things;
    for (std::vector<CIntelligentPointer<const CThing> >::const_iterator it = ScanThings.begin(); it != ScanThings.end(); ++it) {
        if (it->Get() && !it->Get()->IsDead())
            things.push_back(it->Get());
    }
    return IsLineOfSight(things, from, to, collision_pos, normal_vector, cam_radius, pphit_thing, test_flags, camera_test);
}
}
