// Behaviour test of 0x0074E140 CTCContainerRewardHero::GeneratePopoutVectorFromVars, run on the row's own object.
// The object calls four functions; the test supplies them and records what they get: GetFacingAngleXY through slot 63 of the physics component's class
// table, CTCBase::PeekWorld, CWorld::GetWorldSeed, GFFloatRandom and AdjustTrajectoryVector. Expected values come from the formula written here in double.
#include <stdio.h>
#include <string.h>
#include <math.h>
class C3DVector { public: float X, Y, Z; C3DVector() {} C3DVector(const C3DVector& v) : X(v.X), Y(v.Y), Z(v.Z) {} };
class CWorld { public: unsigned long* GetWorldSeed() const; };
class CTCBase { public: void* Table; unsigned char* ParentThing; protected: const CWorld& PeekWorld() const; };
class CTCContainerRewardHero : public CTCBase {
protected:
    void AdjustTrajectoryVector(long row, C3DVector& direction) const;
private:
    C3DVector GeneratePopoutVectorFromVars(long index, long count, long row, float spread) const;
    friend C3DVector Call(const CTCContainerRewardHero& c, long index, long count, long row, float spread);
};
C3DVector Call(const CTCContainerRewardHero& c, long index, long count, long row, float spread) { return c.GeneratePopoutVectorFromVars(index, count, row, spread); }

static int g_fail, g_order, g_atFacing, g_atWorld, g_atRandom, g_atAdjust;
static float g_facing, g_random, g_range;
static long g_row;
static C3DVector g_seen;
static const void* g_who[3];
static unsigned char g_physics[16], g_thing[0x80], g_worldObject[16];
static unsigned long g_seed = 77;
static void Check(bool ok, const char* what) { if (!ok) { ++g_fail; printf("FAIL %s\n", what); } }

struct Physics { float Facing() { g_atFacing = ++g_order; g_who[0] = this; return g_facing; } };
const CWorld& CTCBase::PeekWorld() const { g_atWorld = ++g_order; g_who[1] = this; return *(const CWorld*)g_worldObject; }
unsigned long* CWorld::GetWorldSeed() const { g_who[2] = this; return &g_seed; }
float __fastcall GFFloatRandom(float range, unsigned long* seed) { g_atRandom = ++g_order; g_range = range; Check(seed == &g_seed, "the seed of the world"); return g_random; }
void CTCContainerRewardHero::AdjustTrajectoryVector(long row, C3DVector& direction) const
{
    g_atAdjust = ++g_order; g_row = row; g_seen = direction; direction.Z += 10.0f + row;
}

static void* g_table[80];
static void Case(const CTCContainerRewardHero& c, long index, long count, long row, float spread, float facing, float random)
{
    g_order = 0; g_facing = facing; g_random = random;
    C3DVector r = Call(c, index, count, row, spread);
    double step = 1.0 / count; if (step > 1.0 / 24.0) step = 1.0 / 24.0;
    double angle = random - step * 0.5 + facing + ((double)index / count * 2.0 - 1.0) * (spread * 0.5), turn = 6.283185307179586 * angle;
    Check(fabs(g_range - step) < 1e-7, "range of the random part");
    Check(fabs(g_seen.X - sin(turn)) < 1e-5 && fabs(g_seen.Y - cos(turn)) < 1e-5 && g_seen.Z == 0.0f, "direction handed to AdjustTrajectoryVector");
    Check(r.X == g_seen.X && r.Y == g_seen.Y && r.Z == 10.0f + row, "the adjusted direction is returned");
    Check(g_row == row, "row");
    Check(g_atFacing == 1 && g_atWorld == 2 && g_atRandom == 3 && g_atAdjust == 4 && g_order == 4, "order of the calls");
    Check(g_who[0] == g_physics && g_who[1] == &c && g_who[2] == g_worldObject, "objects of the calls");
}

int main()
{
    float (Physics::*f)() = &Physics::Facing; memcpy(&g_table[63], &f, 4);           // +0xFC
    *(void**)g_physics = g_table; *(void**)(g_thing + 0x60) = g_physics;
    CTCContainerRewardHero c; c.Table = 0; c.ParentThing = g_thing;
    Case(c, 0, 8, 3, 0.0f, 0.0f, 0.0f);
    Case(c, 0, 8, 1, 0.5f, 0.0f, 0.02f);          // the left end of the arc
    Case(c, 8, 8, 0, 0.5f, 0.0f, 0.02f);          // the right end
    Case(c, 2, 8, 2, 0.25f, 0.3f, 0.01f);
    Case(c, 5, 24, 4, 1.0f, 0.75f, 0.04f);        // 1/24 exactly
    Case(c, 11, 32, 5, 0.6f, 0.1f, 0.03f);        // a step below 1/24
    Case(c, 31, 100, 6, 0.9f, 0.9f, 0.005f);
    Case(c, 1, 3, 7, -0.4f, 0.5f, 0.0f);
    printf(g_fail ? "0074e140_TEST FAIL\n" : "0074e140_TEST PASS\n"); return g_fail != 0;
}
