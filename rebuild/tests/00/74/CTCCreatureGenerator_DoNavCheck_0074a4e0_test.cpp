// 0074a4e0 behaviour test: CTCCreatureGenerator::DoNavCheck(const CThingCreatureBase&) on host stand-ins. The generator's open positions
// (a vector of 3D points) are culled: each point the creature's navigation component cannot reach from the generator's position is
// overwritten by the last point and the vector shrinks by one (order not kept); reachable points stay. Expected results by hand. C++03.
#include <stdio.h>
#include <vector>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); g_fail = 1; } } while (0)
struct Vec { float X, Y, Z; };
struct Nav {                                   // stand-in for CTCCreatureNavigation::IsAbleToNavigateFromPosToPos
    float MaxX; int Calls;
    bool IsAbleToNavigateFromPosToPos(const Vec& from, const Vec& to, float) { ++Calls; return to.X - from.X <= MaxX; }
};
struct Generator {
    Vec Pos; std::vector<Vec> OpenPositions;
    void DoNavCheck(Nav* pTCNavigate) {
        const long pointsBeforeCheck = (long)OpenPositions.size();
        if (pointsBeforeCheck > 0) {
            Vec startPos = Pos;
            long i = 0;
            long numPoints = pointsBeforeCheck;
            while (i < numPoints) {
                if (!pTCNavigate->IsAbleToNavigateFromPosToPos(startPos, OpenPositions[i], 0.0f)) {
                    --numPoints;
                    OpenPositions[i] = OpenPositions[numPoints];
                    OpenPositions.pop_back();
                } else {
                    ++i;
                }
            }
        }
    }
};
static Vec V(float x) { Vec v = { x, 0.0f, 0.0f }; return v; }
int main()
{
    Generator g; g.Pos = V(10.0f);
    g.OpenPositions.push_back(V(11.0f)); g.OpenPositions.push_back(V(50.0f)); g.OpenPositions.push_back(V(12.0f));
    g.OpenPositions.push_back(V(60.0f)); g.OpenPositions.push_back(V(13.0f));
    Nav nav = { 5.0f, 0 };
    g.DoNavCheck(&nav);
    // 11 ok; 50 fails -> replaced by 13 (last), size 4; 13 ok; 12 ok; 60 fails -> popped, size 3
    CHECK(g.OpenPositions.size() == 3);
    if (g.OpenPositions.size() == 3) {
        CHECK(g.OpenPositions[0].X == 11.0f); CHECK(g.OpenPositions[1].X == 13.0f); CHECK(g.OpenPositions[2].X == 12.0f);
    }
    CHECK(nav.Calls == 5);
    Nav none = { -1.0f, 0 };
    g.DoNavCheck(&none);                       // nothing reachable: all removed, each point tested once
    CHECK(g.OpenPositions.empty() && none.Calls == 3);
    Nav unused = { 0.0f, 0 };
    g.DoNavCheck(&unused);                     // empty: no navigation query
    CHECK(unused.Calls == 0);
    if (g_fail) { printf("0074a4e0_TEST FAIL\n"); return 1; }
    printf("0074a4e0_TEST PASS\n");
    return 0;
}