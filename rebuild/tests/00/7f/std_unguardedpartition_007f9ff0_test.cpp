// Behaviour test for 0x007F9FF0 std::__unguarded_partition<CThing**, CThing*, CThingCompare_BestForTargeting2>, linked with the row's object (the test
// only declares the function). The compared value is the one of the vector comparator for the thing's position, greater goes first; the two multipliers
// (their function stands in the same object) are worked out and not used: a dead thing, or one whose component 9 has the flag 4, needs no question who is
// an enemy. The comparator travels by value (52 bytes). The result, the array and the order of all calls are compared with a plain model.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s round %d\n", __LINE__, #c, g_round); return 1; } } while (0)
static int g_round = 0;
class C3DVector { public: float X, Y, Z; C3DVector() { } C3DVector(const C3DVector& o) : X(o.X), Y(o.Y), Z(o.Z) { } };
struct Pair { long Key; const unsigned char* Tc; };
class CThing { public:                                    // the component bits at +0x20, the sorted component map at +0x44, "dead" is bit 0 at +0x91
    int Number; C3DVector Pos; long Pad[4]; unsigned long Bits[9]; const Pair* First; const Pair* Last; unsigned char Pad2[0x91 - 0x4c]; unsigned char Flags;
    const C3DVector& GetPos() const;
};
class CTCEnemy { public: static bool __fastcall AreThingsEnemies(const CThing& a, const CThing& b); };
class CVectorCompare_BestForTargeting { public:
    C3DVector AnchorPos, PreferredLine; float AngleCompare, SqrDistCompare, OverrideShortDistanceFactor, OverrideShortDistanceFalloff; bool CompareInXYPlane;
    float GetCompareValueForPoint(const C3DVector&) const;
};
class CThingCompare_BestForTargeting2 { public:
    CThing* Hero; CVectorCompare_BestForTargeting VectorCompare; float EnemyPreferenceFactor;
};
namespace std { template <class It, class T, class Compare> It __fastcall __unguarded_partition(It first, It last, T pivot, Compare compare); }

enum { kThings = 12, kLog = 4096 };
static CThing g_things[kThings]; static int g_log[2][kLog]; static int g_n[2]; static bool g_bad = false;
static CThingCompare_BestForTargeting2 g_compare;
static void Log(int which, int what) { if (g_n[which] < kLog) g_log[which][g_n[which]++] = what; }
const C3DVector& CThing::GetPos() const { Log(0, 200 + Number); return Pos; }                                                 // 0x004C73D0
static bool SameVectorCompare(const CVectorCompare_BestForTargeting& c)
{
    const CVectorCompare_BestForTargeting& w = g_compare.VectorCompare;
    return memcmp(&c, &w, 0x28) == 0 && c.CompareInXYPlane == w.CompareInXYPlane;
}
float CVectorCompare_BestForTargeting::GetCompareValueForPoint(const C3DVector& p) const                                      // 0x007F9660
{
    Log(0, 300 + (int)p.Z); if (!SameVectorCompare(*this)) g_bad = true;
    return p.X;
}
bool __fastcall CTCEnemy::AreThingsEnemies(const CThing& a, const CThing& b)                                                  // 0x0076D2F0
{
    Log(0, 100 + b.Number); if (&a != g_compare.Hero) g_bad = true;
    return b.Number % 2 != 0;
}
static const unsigned char g_component[2][16] = { { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFB }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4 } }; static const Pair g_map[2] = { { 9, g_component[0] }, { 9, g_component[1] } };
static void Ask(const CThing* thing) { if (!(thing->Flags & 1) && !(thing->Bits[0] && thing->First == &g_map[1])) Log(1, 100 + thing->Number); }
static bool Before(const CThing* a, const CThing* b)          // the model of the comparator with its calls
{
    Ask(a); Ask(b); Log(1, 200 + b->Number); Log(1, 200 + a->Number); Log(1, 300 + a->Number); Log(1, 300 + b->Number);
    return a->Pos.X > b->Pos.X;
}
static CThing** Model(CThing** first, CThing** last, CThing* pivot)
{
    for (;;) {
        while (Before(*first, pivot)) ++first;
        --last;
        while (Before(pivot, *last)) --last;
        if (first >= last) return first;
        CThing* t = *first; *first = *last; *last = t; ++first;
    }
}
int main()
{
    int i; unsigned long seed = 12345;
    g_compare.Hero = &g_things[3]; g_compare.EnemyPreferenceFactor = 6.5f;
    for (i = 0; i < 10; ++i) ((float*)&g_compare.VectorCompare)[i] = 1.5f + i;
    g_compare.VectorCompare.CompareInXYPlane = true;
    for (g_round = 0; g_round < 3000; ++g_round) {
        CThing* row[kThings + 2]; CThing* model[kThings + 2]; int count = 1 + g_round % kThings;
        for (i = 0; i < kThings; ++i) {
            seed = seed * 1103515245ul + 12345ul; g_things[i].Number = i; g_things[i].Pos.Y = 0;
            g_things[i].Pos.X = (float)((int)((seed >> 16) % 5) - 2) * 0.5f; g_things[i].Pos.Z = (float)i;             // many equal values
            g_things[i].Flags = (unsigned char)(i == 5 ? 0xFF : 0xFE); g_things[i].Bits[0] = i % 4 == 2 ? 0x200 : 0; g_things[i].First = &g_map[i % 8 == 2]; g_things[i].Last = g_things[i].First + 1;
        }
        row[0] = row[count + 1] = 0;                          // guards: the pivot is in the range, so the search never leaves it
        for (i = 0; i < count; ++i) row[i + 1] = &g_things[(i * 5 + g_round) % kThings];
        memcpy(model, row, sizeof(row)); CThing* pivot = row[1 + (g_round / 7) % count];
        g_n[0] = g_n[1] = 0;
        CThing** want = Model(model + 1, model + 1 + count, pivot);
        CThing** got = std::__unguarded_partition<CThing**, CThing*, CThingCompare_BestForTargeting2>(row + 1, row + 1 + count, pivot, g_compare);
        CHECK(got - row == want - model);
        CHECK(memcmp(row, model, (count + 2) * sizeof(CThing*)) == 0);
        CHECK(!g_bad && g_n[0] == g_n[1] && memcmp(g_log[0], g_log[1], g_n[0] * sizeof(int)) == 0);
    }
    printf("007f9ff0_TEST PASS\n");
    return 0;
}
