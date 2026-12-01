#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

namespace {
void check(bool condition)
{
    if (!condition)
        std::abort();
}

struct FixtureVector {
    float x, y, Z;
    FixtureVector(float x_value = 0, float y_value = 0, float z_value = 0)
        : x(x_value), y(y_value), Z(z_value) {}
    FixtureVector operator-() const { return FixtureVector(-x, -y, -Z); }
    FixtureVector operator-(const FixtureVector& other) const {
        return FixtureVector(x-other.x, y-other.y, Z-other.Z);
    }
    FixtureVector operator*(float f) const { return FixtureVector(x*f, y*f, Z*f); }
    float Dot(const FixtureVector& other) const { return x*other.x + y*other.y + Z*other.Z; }
    float GetSquaredMagnitude() const { return Dot(*this); }
    void Normalise() { *this = *this * (1.0f / std::sqrt(GetSquaredMagnitude())); }
    FixtureVector CrossWithUp() const { return FixtureVector(y, -x, 0.0f); }
    float GetAngleXY() const;
};
float GET_ROUNDED_ANGLE(float angle)
{
    if (angle < 0.0f || angle >= 1.0f) {
        angle = static_cast<float>(std::fmod(angle, 1.0f));
        if (angle < 0.0f)
            angle += 1.0f;
    }
    return angle;
}
float FixtureVector::GetAngleXY() const
{
    return GET_ROUNDED_ANGLE(static_cast<float>(std::atan2(x,y)) * 0.15915494f);
}

struct FixtureBasis {};
enum Helper { Head, Eye, Focal };
const Helper HEAD_POS_HELPER_NAME=Head;
const Helper EYE_LEFT_DUMMY_OBJECT_NAME=Eye;
const Helper MAIN_FOCAL_POSITION_NAME=Focal;
struct FixtureAppearance {
    FixtureAppearance() : available(Head) {}
    unsigned available;
    FixtureVector head;
    std::vector<Helper> requested;
    bool GetHelperPoint(Helper which, long index, unsigned long flags, FixtureVector& point, float scale)
    {
        check(index == 0 && flags == 0 && scale == 1.0f);
        requested.push_back(which);
        if (which != available)
            return false;
        point = head;
        return true;
    }
    bool GetDummyObject(Helper which, long index, unsigned long flags, FixtureVector& point, FixtureBasis&, float scale)
    {
        check(which == Eye);
        return GetHelperPoint(which,index,flags,point,scale);
    }
};
struct FixtureIntersection { FixtureVector Normal; };
struct FixtureMesh {
    bool hit;
    FixtureVector normal;
    unsigned* queries;
    bool GetPointIntersectionFromTo(const FixtureVector& foot, const FixtureVector& head, FixtureIntersection& data)
    {
        check(foot.x == 0.0f && foot.y == 0.0f && foot.Z == 0.0f && head.Z == 1.0f);
        ++*queries;
        data.Normal = normal;
        return hit;
    }
};
struct FixturePhysics {
    FixturePhysics() : impassable(false), overlaps(0), facing_queries(0), impassable_queries(0)
    {
        mesh.queries = &overlaps;
        mesh.hit = false;
    }
    bool impassable;
    unsigned overlaps, facing_queries, impassable_queries;
    FixtureMesh mesh;
    FixtureMesh GetPhysicsMeshObject() { return mesh; }
    float GetFacingAngleXY() { ++facing_queries; return 0.42f; }
    bool IsPhysicsMeshImpassable() { ++impassable_queries; return impassable; }
};
struct FixtureThing {
    FixtureAppearance appearance;
    FixturePhysics physics;
    FixtureVector foot;
    FixtureAppearance* GetTCGraphicAppearance() { return &appearance; }
    FixturePhysics* GetPhysicsTC() { return &physics; }
    const FixtureVector& GetPos() const { return foot; }
};
template<class T> struct FixturePointer {
    explicit FixturePointer(T* p) : item(p) {}
    T* Get() { return item; }
    T* item;
};

struct FixtureReorienter {
    enum Direction { RD_NULL, RD_CLOCKWISE, RD_ANTI_CLOCKWISE };
    explicit FixtureReorienter(FixtureThing& body)
        : BodyReorientationDone(false), HaveFinalReorientationAngle(false),
          FinalReorientationAngleXY(-2.0f), RotationDirection(RD_NULL), Body(&body) {}
    bool BodyReorientationDone, HaveFinalReorientationAngle;
    float FinalReorientationAngleXY;
    Direction RotationDirection;
    std::vector<FixturePointer<FixtureThing> > PossibleIntersectingThings;
    FixtureThing* Body;
    void CheckForNewBodyReorientationAngle();
    void Include(FixtureThing* thing) {
        PossibleIntersectingThings.push_back(FixturePointer<FixtureThing>(thing));
    }
};
}

void FixtureReorienter::CheckForNewBodyReorientationAngle()
{
    FixtureVector head_pos;
    FixtureBasis rhset;
    if (!Body->GetTCGraphicAppearance()->GetHelperPoint(HEAD_POS_HELPER_NAME, 0, 0, head_pos, 1.0f)) {
        if (!Body->GetTCGraphicAppearance()->GetDummyObject(EYE_LEFT_DUMMY_OBJECT_NAME, 0, 0, head_pos, rhset, 1.0f)) {
            if (!Body->GetTCGraphicAppearance()->GetHelperPoint(MAIN_FOCAL_POSITION_NAME, 0, 0, head_pos, 1.0f)) {
                BodyReorientationDone = true;
                return;
            }
        }
    }

    FixtureVector foot_pos = Body->GetPos();
    FixtureIntersection data;
    float current_xy = Body->GetPhysicsTC()->GetFacingAngleXY();
    (void)current_xy;
    std::vector<float> reorientation_angles;
    std::vector<float> normal_angles;

    if (false) {} else
    for (std::vector<FixturePointer<FixtureThing> >::iterator it = PossibleIntersectingThings.begin();
         it != PossibleIntersectingThings.end(); ++it) {
        FixtureThing* thing = it->Get();
        if (thing) {
            FixtureMesh physics_object = thing->GetPhysicsTC()->GetPhysicsMeshObject();
            if (physics_object.GetPointIntersectionFromTo(foot_pos, head_pos, data)) {
                FixtureVector normal = -data.Normal;
                if (fabs(normal.Z) < 0.3f || thing->GetPhysicsTC()->IsPhysicsMeshImpassable()) {
                    normal.Z = 0.0f;
                    if (normal.GetSquaredMagnitude() > 0.01f) {
                        normal.Normalise();
                        normal_angles.push_back(normal.GetAngleXY());
                        FixtureVector perpendicular = normal.CrossWithUp();
                        if (RotationDirection == RD_NULL) {
                            FixtureVector body_line = head_pos - foot_pos;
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
                            FixtureVector opp_perp = perpendicular * -1.0f;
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

namespace {
void near_angle(float value, float expected)
{
    check(std::fabs(value - expected) < 0.0001f);
}
}

int main()
{
    {
        FixtureThing body;
        body.appearance.available = 99;
        FixtureReorienter reorient(body);
        reorient.CheckForNewBodyReorientationAngle();
        check(reorient.BodyReorientationDone && !reorient.HaveFinalReorientationAngle);
        check(body.physics.facing_queries == 0 && body.appearance.requested.size() == 3);
        check(body.appearance.requested[0] == Head && body.appearance.requested[1] == Eye && body.appearance.requested[2] == Focal);
    }
    {
        FixtureThing body, miss;
        body.appearance.available = Eye;
        body.appearance.head = FixtureVector(0,-1,1);
        FixtureReorienter reorient(body);
        reorient.Include(0);
        reorient.Include(&miss);
        reorient.CheckForNewBodyReorientationAngle();
        check(!reorient.BodyReorientationDone && !reorient.HaveFinalReorientationAngle);
        check(body.appearance.requested.size() == 2 && body.physics.facing_queries == 1);
        check(miss.physics.overlaps == 1 && miss.physics.impassable_queries == 0);
    }
    {
        FixtureThing body, candidate;
        body.appearance.available = Focal;
        body.appearance.head = FixtureVector(0,-1,1);
        candidate.physics.mesh.hit = true;
        candidate.physics.mesh.normal = FixtureVector(-1,0,0.3f);
        FixtureReorienter reorient(body);
        reorient.Include(&candidate);
        reorient.CheckForNewBodyReorientationAngle();
        check(!reorient.HaveFinalReorientationAngle && candidate.physics.impassable_queries == 1);
        check(body.appearance.requested.size() == 3);
        candidate.physics.impassable = true;
        reorient.CheckForNewBodyReorientationAngle();
        check(reorient.HaveFinalReorientationAngle && reorient.RotationDirection == FixtureReorienter::RD_CLOCKWISE);
        near_angle(reorient.FinalReorientationAngleXY,0.5f);
    }
    {
        FixtureThing body, candidate;
        body.appearance.head = FixtureVector(0,1,1);
        candidate.physics.mesh.hit = true;
        candidate.physics.mesh.normal = FixtureVector(-0.05f,0,0);
        FixtureReorienter reorient(body);
        reorient.Include(&candidate);
        reorient.CheckForNewBodyReorientationAngle();
        check(!reorient.HaveFinalReorientationAngle && candidate.physics.impassable_queries == 0);
        candidate.physics.mesh.normal = FixtureVector(-1,0,0);
        reorient.CheckForNewBodyReorientationAngle();
        check(reorient.HaveFinalReorientationAngle && reorient.RotationDirection == FixtureReorienter::RD_ANTI_CLOCKWISE);
        near_angle(reorient.FinalReorientationAngleXY,0.0f);
    }
    {
        FixtureThing body, first, second;
        body.appearance.head = FixtureVector(0,1,1);
        first.physics.mesh.hit = second.physics.mesh.hit = true;
        first.physics.mesh.normal = FixtureVector(-1,0,0);
        second.physics.mesh.normal = FixtureVector(0,-1,0);
        FixtureReorienter reorient(body);
        reorient.RotationDirection = FixtureReorienter::RD_CLOCKWISE;
        reorient.Include(&first);
        reorient.Include(&second);
        reorient.CheckForNewBodyReorientationAngle();
        check(reorient.HaveFinalReorientationAngle && reorient.RotationDirection == FixtureReorienter::RD_CLOCKWISE);
        check(first.physics.overlaps == 1 && second.physics.overlaps == 1);
        near_angle(reorient.FinalReorientationAngleXY,0.125f);
    }
    {
        FixtureThing body, candidate;
        body.appearance.head = FixtureVector(0,1,1);
        candidate.physics.mesh.hit = true;
        candidate.physics.mesh.normal = FixtureVector(0,1,0);
        FixtureReorienter reorient(body);
        reorient.RotationDirection = FixtureReorienter::RD_CLOCKWISE;
        reorient.Include(&candidate);
        reorient.CheckForNewBodyReorientationAngle();
        check(reorient.HaveFinalReorientationAngle);
        near_angle(reorient.FinalReorientationAngleXY,0.75f);
    }
    std::puts("008637d0_TEST PASS");
}
