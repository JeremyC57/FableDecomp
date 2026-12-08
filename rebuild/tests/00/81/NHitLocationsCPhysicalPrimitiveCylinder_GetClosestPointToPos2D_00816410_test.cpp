// Behaviour test for NHitLocations::CPhysicalPrimitiveCylinder::GetClosestPointToPos2D @ 0x00816410: the cylinder's base-to-top
// axis, flattened to 2D, defines an ellipse round its mid-point (major half-axis = half the flat length along the axis, minor =
// the radius; a near-vertical cylinder is a circle of the radius). The closest of the two stationary points of the distance
// (roots of the derivative functor) is returned; line_out is the flattened, normalised direction from the ellipse centre to it.
// With no clean pair of roots the position itself is returned. The body is the row's, over stand-ins for the thing, the
// base/top/radius accessors and a bisection root finder with the same contract as NMaths::GetRootsNumerically.
#include <stdio.h>
#include <math.h>
#include <vector>

static const float DELTA_NOTIONAL_ZERO = 1e-4f;
static const double TWO_PI = 6.283185482025146484375;
static double GFSin(float a) { return sin(a * TWO_PI); }
static double GFCos(float a) { return cos(a * TWO_PI); }

class C3DVector { public:
    float X, Y, Z;
    C3DVector() {}
    C3DVector(float x, float y, float z) : X(x), Y(y), Z(z) {}
    C3DVector operator+(const C3DVector& o) const { return C3DVector(X + o.X, Y + o.Y, Z + o.Z); }
    C3DVector operator-(const C3DVector& o) const { return C3DVector(X - o.X, Y - o.Y, Z - o.Z); }
    C3DVector operator*(float s) const { return C3DVector(X * s, Y * s, Z * s); }
    C3DVector operator/(float s) const { return C3DVector(X / s, Y / s, Z / s); }
    float Dot(const C3DVector& o) const { return X * o.X + Y * o.Y + Z * o.Z; }
    float GetSquaredMagnitude() const { return X * X + Y * Y + Z * Z; }
    float GetAccurateMagnitude() const { return (float)sqrt(GetSquaredMagnitude()); }
    C3DVector CrossWithUp() const { return C3DVector(Y, -X, 0.0f); }
    bool IsNonZero() const { return GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO; }
    void AccurateNormalise() { float m = GetAccurateMagnitude(); X /= m; Y /= m; Z /= m; }
};

class CVeryRandomFunctionToFindThePointOnAnElipseThatIsClosestToAPoint {
public:
    CVeryRandomFunctionToFindThePointOnAnElipseThatIsClosestToAPoint(float a, float b, float c) : Ca(a), Cb(b), Cc(c) {}
    float GetValue(float x) const { float c = (float)GFCos(x), s = (float)GFSin(x); return Ca * c + Cb * s + Cc * c * s; }
private:
    float Ca, Cb, Cc;
};

namespace NMaths {
template<class F> std::vector<float> GetRootsNumerically(float range_start, float range_end, const F& func, long, long)
{
    std::vector<float> roots;
    const long steps = 64;
    float step = (range_end - range_start) / steps;
    for (long i = 0; i < steps; i++) {                  // one period, offset half a step so a root at the ends counts once
        float a = range_start - step * 0.5f + step * i, b = a + step;
        float va = func.GetValue(a), vb = func.GetValue(b);
        if ((va >= 0.0f) != (vb >= 0.0f)) {
            for (int k = 0; k < 40; k++) {
                float m = (a + b) * 0.5f, vm = func.GetValue(m);
                if ((va >= 0.0f) == (vm >= 0.0f)) { a = m; va = vm; } else b = m;
            }
            roots.push_back((a + b) * 0.5f);
        }
    }
    return roots;
}
}

class CThing { public: C3DVector Base, Top; float Radius; };

class CPhysicalPrimitiveCylinder {
public:
    void GetCylinderBaseAndTop(const CThing& thing, C3DVector& base, C3DVector& top) const { base = thing.Base; top = thing.Top; }
    float GetCylinderRadius(const CThing& thing) const { return thing.Radius; }
    C3DVector GetClosestPointToPos2D(const CThing& owner, const C3DVector& pos, C3DVector& line_out) const;
};

C3DVector CPhysicalPrimitiveCylinder::GetClosestPointToPos2D(const CThing& owner, const C3DVector& pos, C3DVector& line_out) const
{
    C3DVector base;
    C3DVector top;
    GetCylinderBaseAndTop(owner, base, top);
    float rad = GetCylinderRadius(owner);
    C3DVector axis = top - base;
    axis.Z = 0.0f;
    float mag = axis.GetAccurateMagnitude();
    C3DVector ellipse_centre = base + axis / 2.0f;
    float min_amp = rad;
    float max_amp;
    C3DVector ax_maj;
    C3DVector ax_min;
    if (mag > rad) {
        ax_maj = axis / mag;
        ax_min = ax_maj.CrossWithUp();
        max_amp = mag / 2.0f;
    } else {
        ax_maj = C3DVector(1.0f, 0.0f, 0.0f);
        ax_min = C3DVector(0.0f, 1.0f, 0.0f);
        max_amp = rad;
    }
    C3DVector vec_x = ax_maj * max_amp;
    C3DVector vec_y = ax_min * min_amp;
    C3DVector out_vector = ellipse_centre - pos;
    out_vector.Z = 0.0f;
    std::vector<float> roots = NMaths::GetRootsNumerically(0.0f, 1.0f,
        CVeryRandomFunctionToFindThePointOnAnElipseThatIsClosestToAPoint(vec_x.Dot(out_vector), -vec_y.Dot(out_vector),
                                                                         vec_x.Dot(vec_x) - (vec_y.Dot(vec_y))), 2, 0);
    C3DVector closest_pos(pos);
    if (roots.size() == 2) {
        float thet1 = roots[0];
        float thet2 = roots[1];
        C3DVector extreme_pos1 = ellipse_centre + vec_x * (float)GFSin(thet1) + vec_y * (float)GFCos(thet1);
        C3DVector extreme_pos2 = ellipse_centre + vec_x * (float)GFSin(thet2) + vec_y * (float)GFCos(thet2);
        if ((extreme_pos1 - pos).GetSquaredMagnitude() < (extreme_pos2 - pos).GetSquaredMagnitude())
            closest_pos = extreme_pos1;
        else
            closest_pos = extreme_pos2;
    }
    line_out = closest_pos - ellipse_centre;
    line_out.Z = 0.0f;
    if (line_out.IsNonZero())
        line_out.AccurateNormalise();
    return closest_pos;
}

static int near(const C3DVector& v, float x, float y, float z) { return fabs(v.X - x) < 1e-3f && fabs(v.Y - y) < 1e-3f && fabs(v.Z - z) < 1e-3f; }

int main()
{
    CPhysicalPrimitiveCylinder cyl;
    int ok = 1;
    // Upright cylinder: a circle of the radius round the flattened mid-point; Z of the result is the base's.
    CThing upright = { C3DVector(0, 0, 0), C3DVector(0, 0, 2), 1.0f };
    C3DVector line;
    C3DVector p = cyl.GetClosestPointToPos2D(upright, C3DVector(3, 0, 5), line);
    ok &= near(p, 1, 0, 0) && near(line, 1, 0, 0);
    // Lying cylinder along X (length 4, radius 1): ellipse half-axes 2 (along X) and 1; a point above its middle.
    CThing lying = { C3DVector(0, 0, 0), C3DVector(4, 0, 0), 1.0f };
    p = cyl.GetClosestPointToPos2D(lying, C3DVector(2, 5, 0), line);
    ok &= near(p, 2, 1, 0) && near(line, 0, 1, 0);
    // Beyond the end along the axis: the far tip of the major axis is not chosen, the near one is.
    p = cyl.GetClosestPointToPos2D(lying, C3DVector(9, 0, 0), line);
    ok &= near(p, 4, 0, 0) && near(line, 1, 0, 0);
    // At the centre of an upright circle there is no clean pair of roots: the position comes back, line_out stays zero.
    p = cyl.GetClosestPointToPos2D(upright, C3DVector(0, 0, 7), line);
    ok &= near(p, 0, 0, 7) && near(line, 0, 0, 0);
    printf(ok ? "00816410_TEST PASS\n" : "00816410_TEST FAIL\n");
    return ok ? 0 : 1;
}