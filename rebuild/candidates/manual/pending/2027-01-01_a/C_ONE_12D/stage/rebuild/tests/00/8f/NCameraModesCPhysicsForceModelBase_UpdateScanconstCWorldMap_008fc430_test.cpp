// Behaviour test of 0x008FC430 NCameraModes::CPhysicsForceModelBase::UpdateScan<const CWorldMap>, which includes the source of the row (it reads a table of an
// unnamed namespace, whose symbol changes with the path): per frame, each latitude from StartTheta to a half whose ring is due (frame % (density / count) == 0,
// count = density * (1 - 14.3 (theta - 1/4)^2)) loses its oldest point when it is full and gets the point of this frame at the end; a latitude without a ring
// goes to the last ring.
#include "008fc430.cpp"
#include <stdio.h>
#include <math.h>
#include <string.h>
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
namespace { extern const C3DVector UnitSet[4] = { C3DVector(0,0,0), C3DVector(1,0,0), C3DVector(0,1,0), C3DVector(0,0,1) }; }
static int g_bad;
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static long g_frame, g_frames;
long FABLE_FASTCALL CWorld::GetFrame() { ++g_frames; return g_frame; }
namespace NCameraModes {
CPhysicsCollisionPointsObject::CPhysicsCollisionPointsObject(long density, float start, float delta, long r, long g, long b)
    : ScanDensity(density), StartTheta(start), DeltaTheta(delta), DebugGraphicsRed(r), DebugGraphicsGreen(g), DebugGraphicsBlue(b) {}
class Probe : public CPhysicsForceModelBase { public: using CPhysicsForceModelBase::UpdateScan; };
}
static unsigned char g_model[0x200], g_map[16];
static const double TWOPI = 6.2831854820251465;
static long Quota(float theta, long density) { double d = (double)theta - 0.25; return (long)((1.0 - 14.300000190734863 * d * d) * density); }
static bool Near(const C3DVector& a, const C3DVector& b) { return fabs(a.X - b.X) < 2e-5 && fabs(a.Y - b.Y) < 2e-5 && fabs(a.Z - b.Z) < 2e-5; }
static C3DVector Old(int ring, int n) { return C3DVector((float)(100 + ring), (float)n, 2); }
typedef std::pair<float, std::list<C3DVector> > Ring;
static void Run(long frame, long density, float radius, int fill, int rings)   // rings: 5 = each latitude has its own, 1 = only one, at a latitude that never comes
{
    NCameraModes::CPhysicsCollisionPointsObject points(density, 0, 0.125f, 1, 2, 3); const C3DVector centre(4, -2, 0.375f);
    int had[5], now[5], lost[5] = { 0 }, more[5] = { 0 }; C3DVector added[5][5]; int b;
    for (b = 0; b < rings; ++b) {
        Ring ring; ring.first = rings == 5 ? b * 0.125f : 7.0f; points.SmartPointList.push_back(ring); std::list<Ring>::iterator at = points.SmartPointList.end(); --at;
        had[b] = now[b] = (int)Quota(b * 0.125f, density) + fill; for (int n = 0; n < had[b]; ++n) at->second.push_back(Old(b, n));
    }
    for (b = 0; b < 5; ++b) {
        float theta = b * 0.125f; long quota = Quota(theta, density); if ((unsigned long)frame % (density / quota)) continue;
        int to = rings == 5 ? b : 0; if (now[to] == quota) { ++lost[to]; --now[to]; }
        double turn = (double)((unsigned long)frame % density) / density * TWOPI, up = theta * TWOPI;
        added[to][more[to]++] = C3DVector((float)(centre.X + radius * sin(turn) * sin(up)), (float)(centre.Y + radius * cos(turn) * sin(up)), (float)(centre.Z + radius * cos(up))); ++now[to];
    }
    memset(g_model, 0x33, sizeof g_model); g_frame = frame; g_frames = 0; NCameraModes::Probe* model = (NCameraModes::Probe*)g_model;
    model->UpdateScan(points, *(const CWorldMap*)g_map, centre, 9, radius);
    WANT(g_frames == 1 && *(long*)(g_model + 0x9c) == frame);
    b = 0;
    for (std::list<Ring>::iterator r = points.SmartPointList.begin(); r != points.SmartPointList.end(); ++r, ++b) {
        int n = 0, old = had[b] - lost[b]; WANT((int)r->second.size() == now[b]); if ((int)r->second.size() != now[b]) return;
        for (std::list<C3DVector>::iterator p = r->second.begin(); p != r->second.end(); ++p, ++n) WANT(Near(*p, n < old ? Old(b, n + lost[b]) : added[b][n - old]));
    }
    WANT(b == rings);
}
int main()
{
    const long frames[] = { 0, 1, 2, 7, 16, 31, 1000003 }; const float radii[] = { 0, -3, 2.5f };
    for (int f = 0; f < 7; ++f) for (long d = 16; d <= 32; d += 16) for (int r = 0; r < 3; ++r) for (int fill = -1; fill <= 1; ++fill) { Run(frames[f], d, radii[r], fill, 5); Run(frames[f], d, radii[r], fill, 1); }
    printf(g_bad ? "008fc430_TEST FAIL\n" : "008fc430_TEST PASS\n");
    return g_bad ? 1 : 0;
}
