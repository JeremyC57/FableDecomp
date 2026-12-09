// Behaviour test for CNavigatorAStar::GetRandomNavigablePos(pos, distance, direction, spread) const (0x00A1BA10): the row body over a
// model of its callees. Kills: no start node -> pos; a blocked start node -> the (pos, distance, true) overload; a reachable ahead point
// (same / equal / neighbouring node) -> ahead with Z from FindPosZAt(ahead + ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM); otherwise the farthest
// of straight / left (+spread/2) / right (-spread/2), straight winning ties, left only when strictly farther than both.
#include <stdio.h>
#include <math.h>
class C2DVector { public:
    float X, Y;
    C2DVector(float x = 0, float y = 0) : X(x), Y(y) {}
    C2DVector operator*(float s) const { return C2DVector(X * s, Y * s); }
    void Normalise() { float l = (float)sqrt(X * X + Y * Y); X /= l; Y /= l; }
    void Rotate(float a) { float c = (float)cos(a), s = (float)sin(a), x = X * c - Y * s; Y = X * s + Y * c; X = x; }
    float GetSquaredMagnitude() const { return X * X + Y * Y; }
};
class C3DVector { public:
    float X, Y, Z;
    C3DVector(float x = 0, float y = 0, float z = 0) : X(x), Y(y), Z(z) {}
    C3DVector operator+(const C3DVector& o) const { return C3DVector(X + o.X, Y + o.Y, Z + o.Z); }
    C3DVector operator+(const C2DVector& o) const { return C3DVector(X + o.X, Y + o.Y, Z); }
};
static C3DVector ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM(0, 0, 2);
class CANavQuadTreeNode { public:
    int id; bool blocked; int neighbour;
    bool IsNavigable() const { return !blocked; }
    bool operator==(const CANavQuadTreeNode& o) const { return id == o.id; }
    bool IsNeighbourOf(const CANavQuadTreeNode* o) const { return neighbour == o->id; }
};
class CNavigatorAStar { public:
    const CANavQuadTreeNode* start; const CANavQuadTreeNode* aheadNode; float kStraight, kLeft, kRight; mutable float zQueryZ; mutable int fallbackCalls;
    const CANavQuadTreeNode* GetMyNodeAt(const C3DVector&) const { return start; }
    const CANavQuadTreeNode* GetNodeAtAhead(const C2DVector&) const { return aheadNode; }
    float FindPosZAt(const C3DVector& p, bool) const { zQueryZ = p.Z; return p.X + 100.0f; }
    C3DVector GetRandomNavigablePos(const C3DVector& p, float, bool) const { ++fallbackCalls; return C3DVector(p.X, p.Y, -1); }
    C3DVector GetPosInDirection(const C3DVector& p, const C2DVector& d, float dist) const
    {   // how far the route gets: by heading (+Y side = left of an +X heading, -Y side = right), never past dist
        float k = d.Y > 0.01f ? kLeft : d.Y < -0.01f ? kRight : kStraight;
        return p + d * (k < dist ? k : dist);
    }
    C3DVector Rnp(const C3DVector& pos, float distance, const C2DVector& direction, float spread) const
    {
        const CANavQuadTreeNode* node = GetMyNodeAt(pos);
        if (!node)
            return pos;
        if (!node->IsNavigable())
            return GetRandomNavigablePos(pos, distance, true);
        C2DVector dir(direction);
        dir.Normalise();
        C3DVector ahead = pos + dir * distance;
        const CANavQuadTreeNode* ahead_node = GetNodeAtAhead(C2DVector(ahead.X, ahead.Y));
        if (ahead_node && (ahead_node == node || *ahead_node == *node || ahead_node->IsNeighbourOf(node))) {
            ahead.Z = FindPosZAt(ahead + ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM, true);
            return ahead;
        } else {
            C3DVector straight = GetPosInDirection(pos, dir, distance);
            dir.Rotate(spread * 0.5);
            C3DVector left = GetPosInDirection(pos, dir, distance);
            dir.Rotate(-spread);
            C3DVector right = GetPosInDirection(pos, dir, distance);
            float straight_dist = C2DVector(straight.X - pos.X, straight.Y - pos.Y).GetSquaredMagnitude();
            float left_dist = C2DVector(left.X - pos.X, left.Y - pos.Y).GetSquaredMagnitude();
            float right_dist = C2DVector(right.X - pos.X, right.Y - pos.Y).GetSquaredMagnitude();
            if (straight_dist >= left_dist && straight_dist >= right_dist)
                return straight;
            if (left_dist > straight_dist && left_dist > right_dist)
                return left;
            return right;
        }
    }
};
static bool Near(float a, float b) { return fabs(a - b) < 1e-3f; }
int main()
{
    CANavQuadTreeNode a = { 1, false, 0 }, a2 = { 1, false, 0 }, b = { 2, false, 1 }, c = { 3, false, 9 }, blk = { 4, true, 0 };
    C3DVector pos(10, 20, 5); bool ok = true;
    CNavigatorAStar n = { 0, 0, 9, 9, 9, 0, 0 };
    C3DVector r = n.Rnp(pos, 4, C2DVector(1, 0), 1.0f); ok = ok && r.X == 10 && r.Y == 20 && r.Z == 5;          // no node
    n.start = &blk; r = n.Rnp(pos, 4, C2DVector(1, 0), 1.0f); ok = ok && n.fallbackCalls == 1 && r.Z == -1;   // blocked
    n.start = &a; n.aheadNode = &a2; r = n.Rnp(pos, 4, C2DVector(2, 0), 1.0f);                                // equal node
    ok = ok && Near(r.X, 14) && Near(r.Y, 20) && Near(r.Z, 114) && Near(n.zQueryZ, 7);
    n.aheadNode = &a; r = n.Rnp(pos, 4, C2DVector(2, 0), 1.0f); ok = ok && Near(r.Z, 114);                    // same node
    n.aheadNode = &b; r = n.Rnp(pos, 3, C2DVector(0, 5), 1.0f); ok = ok && Near(r.X, 10) && Near(r.Y, 23) && Near(r.Z, 110); // neighbour
    n.aheadNode = &c;                                // not reachable: the farthest of the three headings
    n.kStraight = 4; n.kLeft = 1; n.kRight = 3; r = n.Rnp(pos, 4, C2DVector(1, 0), 2.0f); ok = ok && Near(r.X, 14) && Near(r.Y, 20) && r.Z == 5;
    n.kStraight = 1; n.kLeft = 3; n.kRight = 2; r = n.Rnp(pos, 4, C2DVector(1, 0), 2.0f); ok = ok && r.Y > 20 && Near((r.X - 10) * (r.X - 10) + (r.Y - 20) * (r.Y - 20), 9);
    n.kStraight = 1; n.kLeft = 2; n.kRight = 3; r = n.Rnp(pos, 4, C2DVector(1, 0), 2.0f); ok = ok && r.Y < 20 && Near((r.X - 10) * (r.X - 10) + (r.Y - 20) * (r.Y - 20), 9);
    n.aheadNode = 0; r = n.Rnp(pos, 4, C2DVector(1, 0), 2.0f); ok = ok && r.Y < 20;                          // no ahead node
    printf(ok ? "00a1ba10_TEST PASS\n" : "00a1ba10_TEST FAIL\n");
    return ok ? 0 : 1;
}