// Behaviour test for 0x00761B50, CTCShapeManager::GetBestTrack: the first shape of the list whose type is 1 (a track), found in lists of every length; false and nothing written without one; the count of every shape is unchanged. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
struct Shape { void** Table; int Type; }; struct Pointer { Shape* Data; int* Info; }; static int g_asked; static Shape g_shapes[40]; static Pointer g_list[41]; static int g_info[40][3];
extern "C" long __fastcall TypeOf(const Shape* s) { ++g_asked; return s->Type; } extern "C" void __fastcall Never(void*) { CHECK(!"a shape was deleted"); }
extern "C" bool __fastcall Function(const void* self, void*, const Shape** out);
#pragma comment(linker, "/alternatename:@Function@12=?GetBestTrack@CTCShapeManager@@QBE_NPAPBVCTrack@NShape@@@Z")
int main()
{
    static void* table[2] = { (void*)Never, (void*)TypeOf }; static Pointer* self[8]; int found = 0;
    for (int turn = 0; turn < 6000; ++turn) {
        int n = turn % 41, want = -1, odds = 1 + Random(40), i; for (i = 0; i < n; ++i) { g_shapes[i].Table = table; g_shapes[i].Type = Random(odds) ? Random(2) * 2 : 1; if (g_shapes[i].Type == 1 && want < 0) want = i; g_info[i][0] = 1 + Random(3); g_info[i][1] = (int)Never; g_info[i][2] = g_info[i][0]; g_list[i].Data = &g_shapes[i]; g_list[i].Info = g_info[i]; }
        self[3] = g_list; self[4] = g_list + n; self[5] = g_list + 41; const Shape *mark = (const Shape*)0x77, *out = mark; g_asked = 0;
        bool got = Function(self, 0, &out); CHECK(got == (want >= 0) && out == (want >= 0 ? &g_shapes[want] : mark) && g_asked == (want >= 0 ? want + 1 : n)); found += got; for (i = 0; i < n; ++i) CHECK(g_info[i][0] == g_info[i][2]);
    }
    CHECK(found > 1500);
    printf(g_fails ? "00761b50_TEST FAIL\n" : "00761b50_TEST PASS\n");
    return g_fails ? 1 : 0;
}
