// Behaviour test for 0x00A57140 C2DLineF::GetPointOnInfiniteLine: projects a point onto the infinite line through Point1/Point2
// (beyond both ends as well as between them); a point already on the line comes back unchanged. Self-contained model.
#include <cstdio>
#include <cmath>
struct V { float X, Y; };
struct L {
    V Point1, Point2;
    V GetPointOnInfiniteLine(const V& point) const
    {
        V vector = { Point2.X - Point1.X, Point2.Y - Point1.Y };
        V point2D = point;
        V d = { point2D.X - Point1.X, point2D.Y - Point1.Y };
        float t = (vector.X * d.X + vector.Y * d.Y) / (vector.X * vector.X + vector.Y * vector.Y);
        V r = { Point1.X + vector.X * t, Point1.Y + vector.Y * t };
        return r;
    }
};
static int fails;
static void check(bool c, const char* what) { if (!c) { ++fails; printf("FAIL %s\n", what); } }
static bool near(float a, float b) { return fabs(a - b) < 1e-4f; }
int main()
{
    L h = { { 0.0f, 0.0f }, { 10.0f, 0.0f } };
    V p = { 3.0f, 5.0f };
    V r = h.GetPointOnInfiniteLine(p);
    check(near(r.X, 3.0f) && near(r.Y, 0.0f), "horizontal projection");
    V q = { -4.0f, -2.0f };
    r = h.GetPointOnInfiniteLine(q);
    check(near(r.X, -4.0f) && near(r.Y, 0.0f), "beyond Point1");
    L d = { { 1.0f, 1.0f }, { 3.0f, 3.0f } };
    V s = { 0.0f, 2.0f };
    r = d.GetPointOnInfiniteLine(s);
    check(near(r.X, 1.0f) && near(r.Y, 1.0f), "diagonal projection");
    V on = { 5.0f, 5.0f };
    r = d.GetPointOnInfiniteLine(on);
    check(near(r.X, 5.0f) && near(r.Y, 5.0f), "point on line unchanged");
    if (!fails) printf("00a57140_TEST PASS\n");
    return fails;
}