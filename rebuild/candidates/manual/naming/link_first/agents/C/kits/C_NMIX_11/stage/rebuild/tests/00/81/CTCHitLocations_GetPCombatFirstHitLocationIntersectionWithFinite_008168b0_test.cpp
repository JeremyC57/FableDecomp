// Behaviour test for 0x008168B0: CTCHitLocations::GetPCombatFirstHitLocationIntersectionWithFiniteLine
// Rows of 0 to 11 hit locations, some switched off and some not met: the met ones, at most eight, are sorted and handed to the search for the best one with their keys, points and normals; its answer comes back.
// The source of the row is compiled here: names of its unnamed namespace hold the path of the file, so no other object can bind them.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "008168b0.cpp"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
typedef THitLocationIntersectionElement E;
static C3DVector g_start(1.0f, 2.0f, 3.0f), g_end(4.0f, 5.0f, 6.0f), g_pos, g_normal; static void* g_triangle[3]; static char g_self[0x40], g_entry[12][0x1C], g_def[12][0x40], g_thing[12]; static void* g_primitive[12]; static void* g_table[16];
static int g_asked, g_sorted, g_wanted[8], g_count; static bool g_meets[12];
static bool __fastcall Meet(void* primitive, void* edx, const void* thing, const C3DVector* start, const C3DVector* end, C3DVector* pos, C3DVector* normal, float radius)
{
    int k = (void**)primitive - g_primitive; CHECK(k >= 0 && k < 12 && thing == g_thing + k && start == &g_start && end == &g_end && radius == 0.75f); ++g_asked; *pos = C3DVector(k + 0.5f, 7.0f, 8.0f); *normal = C3DVector(0.0f, k + 10.0f, 9.0f); return g_meets[k];
}
static void __fastcall Wrong(void*) { printf("unexpected virtual call\n"); exit(1); }
namespace std { template<class I, class C> void __fastcall sort(I first, I last, C comp) { ++g_sorted; CHECK(last - first == g_count); } }
namespace {
NHitLocations::CHitLocation* __fastcall GetPBestHitLocationFromList(const E* elements, unsigned long count, const C3DVector& origin, C3DVector& pos, C3DVector& normal)
{
    CHECK(g_sorted == 1 && (int)count == g_count && &origin == &g_start && &pos == &g_pos && &normal == &g_normal);
    for (int i = 0; i < g_count; ++i) { int k = g_wanted[i]; CHECK(elements[i].key == 50 - k && (char*)elements[i].hit_location == g_entry[k] && elements[i].intersection_pos.X == k + 0.5f && elements[i].intersection_pos.Y == 7.0f && elements[i].intersection_pos.Z == 8.0f && elements[i].outward_normal.X == 0.0f && elements[i].outward_normal.Y == k + 10.0f && elements[i].outward_normal.Z == 9.0f); }
    return (NHitLocations::CHitLocation*)&g_table;
}
}
int main()
{
    int i, k; for (i = 0; i < 16; ++i) g_table[i] = (void*)Wrong; g_table[7] = (void*)Meet; g_triangle[0] = &g_start;
    for (i = 0; i < 12; ++i) { g_primitive[i] = g_table; At<void*>(g_def[i], 0x3C) = &g_primitive[i]; At<void*>(g_entry[i], 0) = g_thing + i; At<void*>(g_entry[i], 4) = g_def[i]; At<long>(g_entry[i], 0x18) = 50 - i; }
    for (int n = 0; n < 12; ++n) for (int way = 0; way < 3; ++way) {
        int asked = 0; g_asked = g_sorted = g_count = 0; At<void*>(g_self, 0x0C) = g_entry[0]; At<void*>(g_self, 0x10) = g_entry[n];
        for (k = 0; k < n; ++k) { bool on = way != 1 || k % 3 != 1; g_meets[k] = way != 2 || k % 4 != 2; At<bool>(g_entry[k], 0x14) = on; asked += on; if (on && g_meets[k] && g_count < 8) g_wanted[g_count++] = k; }
        CHECK(((CTCHitLocations*)g_self)->GetPCombatFirstHitLocationIntersectionWithFiniteLine(g_start, g_end, g_pos, g_normal, 0.75f) == (NHitLocations::CHitLocation*)&g_table); CHECK(g_asked == asked);
    }
    printf(g_fails ? "008168b0_TEST FAIL\n" : "008168b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
