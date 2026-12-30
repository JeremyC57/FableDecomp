// Behaviour test for 0x0075F6A0: CArray<C3DVector>(other) -- the new array has its own storage with the same points
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Point { float X, Y, Z; }; struct Points { Point* First; Point* Last; Point* End; };
static void Make(Points& points, int count, int room, float value) { points.First = count + room ? (Point*)malloc((count + room) * sizeof(Point)) : 0; points.Last = points.First + count; points.End = points.Last + room; for (int i = 0; i < count; ++i) { points.First[i].X = value + i; points.First[i].Y = value + i + 0.25f; points.First[i].Z = value + i + 0.5f; } }
static bool Holds(const Points& points, int count, float value) { if (points.Last - points.First != count) return false; for (int i = 0; i < count; ++i) if (points.First[i].X != value + i || points.First[i].Y != value + i + 0.25f || points.First[i].Z != value + i + 0.5f) return false; return true; }

extern "C" void* __fastcall Function(void* self, void*, const Points* other);
#pragma comment(linker, "/alternatename:@Function@12=??0?$CArray@VC3DVector@@@@QAE@ABV0@@Z")

// Named by other functions of the object, never called here.
extern "C" void Unexpected() { printf("unexpected call\n"); exit(1); }
#pragma comment(linker, "/alternatename:?EstimateKeyIndex@CTCCameraPointScriptedSpline@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCCardinalSpline@@@@QAEXPAVCCardinalSpline@@@Z=_Unexpected")

int main()
{
    for (int count = 0; count < 24; ++count) {
        Points from[2], to[3]; Make(from[0], count, count % 3, 5); Make(from[1], 30, 1, 900); const Points was = from[0]; memset(to, 0x5A, sizeof to);
        CHECK(Function(to + 1, 0, from) == to + 1); CHECK(Holds(to[1], count, 5) && to[1].End == to[1].Last && (count == 0 || to[1].First != from[0].First));
        CHECK(memcmp(&was, from, sizeof was) == 0 && Holds(from[0], count, 5)); for (unsigned i = 0; i < sizeof(Points); ++i) CHECK(((char*)to)[i] == 0x5A && ((char*)(to + 2))[i] == 0x5A);
    }
    printf(g_fails ? "0075f6a0_TEST FAIL\n" : "0075f6a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
