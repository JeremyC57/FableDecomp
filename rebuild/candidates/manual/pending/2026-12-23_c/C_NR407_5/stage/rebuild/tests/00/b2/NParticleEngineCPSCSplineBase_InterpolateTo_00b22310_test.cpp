// Behaviour test for 0x00B22310: CPSCSplineBase::InterpolateTo(other, t) -- tension and points go between both; offsets and parameters are interpolated, or taken over or given up in the second half
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
// The blocks of the heap that are in use, and a heap that is not clean where new blocks come from.
static int Used() { _HEAPINFO at; at._pentry = 0; int n = 0; while (_heapwalk(&at) == _HEAPOK) n += at._useflag == _USEDENTRY; return n; }
static void Soil() { void* place[24]; int i; for (i = 0; i < 24; ++i) place[i] = memset(malloc(12 + i * 12), 0x5A, 12 + i * 12); for (i = 0; i < 24; ++i) free(place[i]); }
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Point { float X, Y, Z; }; struct Points { Point* First; Point* Last; Point* End; };
struct Spline { Points Control; float Tension; bool Connected; char Rest[3]; };
static void Make(Points& points, int count, int room, float value) { points.First = count + room ? (Point*)malloc((count + room) * sizeof(Point)) : 0; points.Last = points.First + count; points.End = points.Last + room; for (int i = 0; i < count; ++i) { points.First[i].X = value + i; points.First[i].Y = value + i + 0.25f; points.First[i].Z = value + i + 0.5f; } }
static bool Holds(const Points& points, int count, float value) { if (points.Last - points.First != count) return false; for (int i = 0; i < count; ++i) if (points.First[i].X != value + i || points.First[i].Y != value + i + 0.25f || points.First[i].Z != value + i + 0.5f) return false; return true; }
// The object: spline at +0x10, counted pointers to the random offsets (+0x24) and to the position parameters (+0x2C).
#include <new>
static void* g_new[4]; static int g_news; void* __cdecl operator new(size_t size) { CHECK(size == 0x48 || size == 0x18); Log(size == 0x48 ? "new48" : "new18"); return g_new[g_news++] = calloc(1, size); }
struct Block { long Count; void* Delete; void* Data; }; static Block g_block[2]; static char g_mine[0x34], g_other[0x34]; static char g_data[2][0x48], g_from[2][0x48];
void __cdecl operator delete(void* block) { CHECK(block == &g_block[0] || block == &g_block[1]); Log(block == &g_block[0] ? "delete0" : "delete1"); }
static void __fastcall DeleteData(void* data) { CHECK(data == g_data[0] || data == g_data[1]); Log(data == g_data[0] ? "gone0" : "gone1"); }
extern "C" void __fastcall Reset(void** self, void*, void* data) { CHECK(self[0] == 0 && self[1] == 0 && g_news && data == g_new[g_news - 1]); CHECK(self == &At<void*>(g_mine, 0x24) || self == &At<void*>(g_mine, 0x2C)); self[0] = data; Log(self == &At<void*>(g_mine, 0x24) ? "reset0" : "reset1"); }
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@@QAEXPAVCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@Z=@Reset@12")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCSplinePosParamData@CPSCSplineBase@NParticleEngine@@@@QAEXPAVCSplinePosParamData@CPSCSplineBase@NParticleEngine@@@Z=@Reset@12")
static void Hold(int which, long holders) { g_block[which].Count = holders; g_block[which].Delete = (void*)DeleteData; g_block[which].Data = g_data[which]; At<void*>(g_mine, 0x24 + which * 8) = holders ? g_data[which] : 0; At<void*>(g_mine, 0x28 + which * 8) = holders ? &g_block[which] : 0; }
extern "C" void* __fastcall MakeOffsets(void* self, void*, void* spline) { CHECK(self == g_new[g_news - 1] && spline == g_mine + 0x10); Log("make0"); return self; }
#pragma comment(linker, "/alternatename:??0CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z=@MakeOffsets@12")
extern "C" void* __fastcall MakeParams(void* self, void*, void* spline) { CHECK(self == g_new[g_news - 1] && spline == g_mine + 0x10); Log("make1"); return self; }
#pragma comment(linker, "/alternatename:??0CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z=@MakeParams@12")
extern "C" void* __fastcall CopyWords(void* self, void*, const void* other) { CHECK(self == (char*)At<void*>(g_mine, 0x2C) + 0xC && other == g_from[1] + 0xC); Log("words"); return self; }
#pragma comment(linker, "/alternatename:??4?$vector@KV?$allocator@K@std@@@std@@QAEAAV01@ABV01@@Z=@CopyWords@12")
static float g_t; static int g_count;
static void Interpolate(Points* result, const Points* a, const Points* b, float t, const Point* none) { CHECK(Holds(*a, g_count, 10) && Holds(*b, 2, 50) && t == g_t && none->X == 0 && none->Y == 0 && none->Z == 0); CHECK((!g_count || a->First != At<Point*>(g_mine, 0x10)) && b->First != At<Point*>(g_other, 0x10)); Make(*result, 3, 0, 90); Log("points"); }
extern "C" void __fastcall Offsets(void* self, void*, void* other, float t) { CHECK(self == g_data[0] && other == g_from[0] && t == g_t); Log("go0"); }
extern "C" void __fastcall Params(void* self, void*, void* other, float t) { CHECK(self == g_data[1] && other == g_from[1] && t == g_t); Log("go1"); }
extern "C" void __fastcall CopyOffsets(void* self, void*, void* other) { CHECK(self == g_new[0] && other == g_from[0]); Log("copy0"); }
class C3DVector { public: float X, Y, Z; };
template<class T> class CArray { public: T* First; T* Last; T* End; CArray() {} CArray(const CArray& other) { First = other.First; Last = other.Last; End = other.End; } ~CArray() {} };
namespace NParticleEngine { template<class T> CArray<T> __fastcall GFInterpolateArray(const CArray<T>& a, const CArray<T>& b, float t, const T& none);
template<> CArray<C3DVector> __fastcall GFInterpolateArray<C3DVector>(const CArray<C3DVector>& a, const CArray<C3DVector>& b, float t, const C3DVector& none) { CArray<C3DVector> result; Interpolate((Points*)&result, (const Points*)&a, (const Points*)&b, t, (const Point*)&none); return result; } }
#pragma comment(linker, "/alternatename:?InterpolateTo@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXABV123@M@Z=@Offsets@16")
#pragma comment(linker, "/alternatename:?InterpolateTo@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAEXABV123@M@Z=@Params@16")
#pragma comment(linker, "/alternatename:?Copy@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXABV123@@Z=@CopyOffsets@12")
extern "C" void __fastcall Function(void* self, void*, const void* other, float t);
#pragma comment(linker, "/alternatename:@Function@16=?InterpolateTo@CPSCSplineBase@NParticleEngine@@UAEXABVCPSCBase@2@M@Z")

namespace std { template<class T> class allocator; template<class T, class A> class vector { protected: template<class I> T* _M_allocate_and_copy(unsigned int count, I first, I last); };
template<> template<> C3DVector* vector<C3DVector, allocator<C3DVector> >::_M_allocate_and_copy<const C3DVector*>(unsigned int count, const C3DVector* first, const C3DVector* last) { C3DVector* place = count ? (C3DVector*)malloc(count * sizeof(C3DVector)) : 0; if (first != last) memcpy(place, first, (char*)last - (char*)first); return place; } }
int main()
{
    static const float times[4] = { 0.0f, 0.5f, 0.75f, 1.0f };
    int used[4]; for (int turn = 0; turn < 4; used[turn++] = Used()) for (int k = 0; k < 4 * 3 * 3 * 2 * 2 * 2; ++k) {        // the turns are alike, so a block that is lost in each shows in the count
        g_t = times[k & 3]; int has0 = k / 4 % 3, has1 = k / 12 % 3; bool from0 = (k / 36 & 1) != 0, from1 = (k / 72 & 1) != 0, late = g_t > 0.5f; g_count = k / 144 * 2; g_news = 0;     // has: nothing, the last holder, one of two
        memset(g_mine, 0x5A, sizeof g_mine); memset(g_other, 0x33, sizeof g_other); memset(g_from, 0, sizeof g_from); g_from[1][8] = 1; Hold(0, has0); Hold(1, has1);
        Make(At<Points>(g_mine, 0x10), g_count, 0, 10); Make(At<Points>(g_other, 0x10), 2, 1, 50); At<float>(g_mine, 0x1C) = 0.25f; At<float>(g_other, 0x1C) = 0.75f; At<void*>(g_other, 0x24) = from0 ? g_from[0] : 0; At<void*>(g_other, 0x2C) = from1 ? g_from[1] : 0;
        char want[300] = "points "; if (has0 && from0) strcat(want, "go0 "); else if (late && has0 == 1) strcat(want, "gone0 delete0 "); else if (late && !has0 && from0) strcat(want, "new48 make0 reset0 copy0 ");
        if (has1 && from1) strcat(want, "go1 "); else if (late && has1 == 1) strcat(want, "gone1 delete1 "); else if (late && !has1 && from1) strcat(want, "new18 make1 reset1 words ");
        Function(g_mine, 0, g_other, g_t); EXPECT(want); CHECK(At<float>(g_mine, 0x1C) == (1 - g_t) * 0.25f + g_t * 0.75f && At<float>(g_other, 0x1C) == 0.75f && Holds(At<Points>(g_mine, 0x10), 3, 90) && Holds(At<Points>(g_other, 0x10), 2, 50));
        if (late && has0 && !from0) CHECK(At<void*>(g_mine, 0x24) == 0 && At<void*>(g_mine, 0x28) == 0 && g_block[0].Count == has0 - 1); else CHECK(g_block[0].Count == has0 && (At<void*>(g_mine, 0x24) != 0) == (has0 || late && from0));
        if (late && has1 && !from1) CHECK(At<void*>(g_mine, 0x2C) == 0 && At<void*>(g_mine, 0x30) == 0 && g_block[1].Count == has1 - 1); else CHECK(g_block[1].Count == has1 && (At<void*>(g_mine, 0x2C) != 0) == (has1 || late && from1));
        if (late && !has1 && from1) CHECK(At<char*>(g_mine, 0x2C)[8] == 1); CHECK(At<long>(g_mine, 0xC) == 0x5A5A5A5A); free(At<void*>(g_mine, 0x10)); free(At<void*>(g_other, 0x10)); while (g_news) free(g_new[--g_news]);
    }
    CHECK(used[3] <= used[1] + 1);
    printf(g_fails ? "00b22310_TEST FAIL\n" : "00b22310_TEST PASS\n");
    return g_fails ? 1 : 0;
}
