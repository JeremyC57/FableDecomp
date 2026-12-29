// Links the row object: CAIStateGroup_BalverineCornered::GetLandPos: 1.2 times both radii past the target, seen from the creature, on the ground.
#include <stdio.h>
#include <string.h>
#include <math.h>
class C3DVector { public: C3DVector& AccurateNormalise(); float X, Y, Z; };
class CThing { public: const C3DVector& GetPos() const; };
class CWorldMap { public: float GetHeightZBelowPos(const C3DVector& pos) const; };
class CWorld;
class CAIStateGroupBase { protected: CWorld& GetWorld() const; };
class CAIStateGroup_BalverineCornered : public CAIStateGroupBase { public: C3DVector Run(const CThing& target) const { return GetLandPos(target); } private: C3DVector GetLandPos(const CThing& target) const; };
struct World { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12();
    virtual void* Map() { return (void*)0x01230000; } };
#define S(n) void World::n() {}
S(s0) S(s1) S(s2) S(s3) S(s4) S(s5) S(s6) S(s7) S(s8) S(s9) S(s10) S(s11) S(s12)
static World g_world; static C3DVector g_mine, g_theirs, g_asked; static unsigned long g_target[32], g_creature[32]; static int g_wrong, g_heights, g_normals; static const void* g_group;
static unsigned char* g_smear;
static void Smear() { unsigned char room[600]; g_smear = room; memset(room, 0xCC, sizeof room); if (g_smear[7] != 0xCC) ++g_wrong; }
C3DVector& C3DVector::AccurateNormalise() { ++g_normals; if (Z != 0.0f) ++g_wrong; float m = (float)sqrt(X * X + Y * Y + Z * Z); X /= m; Y /= m; Z /= m; return *this; }
const C3DVector& CThing::GetPos() const { if (this != (void*)g_target && this != (void*)g_creature) ++g_wrong; return this == (void*)g_target ? g_theirs : g_mine; }
CWorld& CAIStateGroupBase::GetWorld() const { if (this != g_group) ++g_wrong; return *(CWorld*)&g_world; }
float CWorldMap::GetHeightZBelowPos(const C3DVector& pos) const { ++g_heights; g_asked = pos; if (this != (void*)0x01230000) ++g_wrong; return -17.5f; }
#define CHECK(x) if (!(x)) { printf("0094f090_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long group[8], brain[8], mine[16], theirs[16]; g_group = group;
    group[1] = (unsigned long)brain; brain[6] = (unsigned long)g_creature; g_creature[24] = (unsigned long)mine; g_target[24] = (unsigned long)theirs;
    *(float*)&mine[13] = 3.0f; *(float*)&theirs[13] = 2.0f;                    // (3 + 2) * 1.2 = 6
    g_mine.X = 10.0f; g_mine.Y = 20.0f; g_mine.Z = 99.0f; g_theirs.X = 13.0f; g_theirs.Y = 24.0f; g_theirs.Z = 50.0f;     // direction 0.6, 0.8
    Smear();
    C3DVector land = ((const CAIStateGroup_BalverineCornered*)group)->Run(*(const CThing*)g_target);
    CHECK(fabs(land.X - 16.6f) < 1e-4 && fabs(land.Y - 28.8f) < 1e-4 && land.Z == -17.5f)
    CHECK(g_asked.X == land.X && g_asked.Y == land.Y && g_asked.Z == 50.0f)
    CHECK(g_heights == 1 && g_normals == 1 && g_wrong == 0)
    printf("0094f090_TEST PASS\n");
    return 0;
}
