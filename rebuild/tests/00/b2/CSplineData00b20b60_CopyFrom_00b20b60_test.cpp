// Behaviour test for 0x00B20B60: CSplineRandomOffsetData::Copy(other) -- the two flags and the two arrays of points are taken over, the splines are not
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Point { float X, Y, Z; }; struct Points { Point* First; Point* Last; Point* End; };
struct Spline { Points Control; float Tension; bool Connected; char Rest[3]; };
static void Make(Points& points, int count, int room, float value) { points.First = count + room ? (Point*)malloc((count + room) * sizeof(Point)) : 0; points.Last = points.First + count; points.End = points.Last + room; for (int i = 0; i < count; ++i) { points.First[i].X = value + i; points.First[i].Y = value + i + 0.25f; points.First[i].Z = value + i + 0.5f; } }
static bool Holds(const Points& points, int count, float value) { if (points.Last - points.First != count) return false; for (int i = 0; i < count; ++i) if (points.First[i].X != value + i || points.First[i].Y != value + i + 0.25f || points.First[i].Z != value + i + 0.5f) return false; return true; }

extern "C" void __fastcall Function(void* self, void*, const void* other);
#pragma comment(linker, "/alternatename:@Function@12=?Copy@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXABV123@@Z")

// Named by other functions of the object, never called here.
extern "C" void Unexpected() { printf("unexpected call\n"); exit(1); }
#pragma comment(linker, "/alternatename:??4?$vector@KV?$allocator@K@std@@@std@@QAEAAV01@ABV01@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCSplinePosParamData@CPSCSplineBase@NParticleEngine@@@@QAEXPAVCSplinePosParamData@CPSCSplineBase@NParticleEngine@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@@QAEXPAVCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z=_Unexpected")
class C3DVector { public: float X, Y, Z; };
namespace std { template<class T> class allocator; template<class T, class A> class vector { protected: template<class I> T* _M_allocate_and_copy(unsigned int count, I first, I last); };
template<> template<> C3DVector* vector<C3DVector, allocator<C3DVector> >::_M_allocate_and_copy<const C3DVector*>(unsigned int count, const C3DVector* first, const C3DVector* last) { C3DVector* place = count ? (C3DVector*)malloc(count * sizeof(C3DVector)) : 0; if (first != last) memcpy(place, first, (char*)last - (char*)first); return place; } }
int main()
{
    for (int k = 0; k < 4 * 3 * 3 * 3; ++k) {
        static char mine[0x48], other[0x48]; int count = k / 4 % 3 * 2, had = k / 12 % 3 * 2, room = k / 36 * 2; memset(mine, 0x5A, sizeof mine); memset(other, 0x33, sizeof other);
        other[0x2C] = k & 1; other[0x2D] = k >> 1 & 1; Make(At<Points>(other, 0x30), count, 0, 10); Make(At<Points>(other, 0x3C), count + 1, 1, 50); Make(At<Points>(mine, 0x30), had, room, 100); Make(At<Points>(mine, 0x3C), had, room, 200);
        char before[0x48]; memcpy(before, other, sizeof before); Function(mine, 0, other); CHECK(!memcmp(before, other, sizeof before));
        CHECK(mine[0x2C] == (k & 1) && mine[0x2D] == (k >> 1 & 1)); CHECK(Holds(At<Points>(mine, 0x30), count, 10) && Holds(At<Points>(mine, 0x3C), count + 1, 50) && At<Point*>(mine, 0x30) != At<Point*>(other, 0x30) || !count);
        for (int i = 0; i < 0x30; ++i) CHECK(i == 0x2C || i == 0x2D || mine[i] == 0x5A);
    }
    printf(g_fails ? "00b20b60_TEST FAIL\n" : "00b20b60_TEST PASS\n");
    return g_fails ? 1 : 0;
}
