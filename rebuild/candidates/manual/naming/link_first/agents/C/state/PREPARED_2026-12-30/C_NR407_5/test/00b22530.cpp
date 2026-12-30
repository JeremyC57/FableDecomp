// Behaviour test for 0x00B22530: CPSCSplineBase::DatabaseCopy(other) -- the spline is copied; offsets and parameters are copied when the other has them, made first where there are none, and given up otherwise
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
extern "C" void __fastcall Function(void* self, void*, const void* other);
#pragma comment(linker, "/alternatename:@Function@12=?DatabaseCopy@CPSCSplineBase@NParticleEngine@@UAEXABVCPSCBase@2@@Z")

class C3DVector { public: float X, Y, Z; };
namespace std { template<class T> class allocator; template<class T, class A> class vector { protected: template<class I> T* _M_allocate_and_copy(unsigned int count, I first, I last); };
template<> template<> C3DVector* vector<C3DVector, allocator<C3DVector> >::_M_allocate_and_copy<const C3DVector*>(unsigned int count, const C3DVector* first, const C3DVector* last) { C3DVector* place = count ? (C3DVector*)malloc(count * sizeof(C3DVector)) : 0; if (first != last) memcpy(place, first, (char*)last - (char*)first); return place; } }
int main()
{
    for (int k = 0; k < 3 * 3 * 2 * 2 * 2 * 2; ++k) {
        int has0 = k % 3, has1 = k / 3 % 3; bool from0 = (k / 9 & 1) != 0, from1 = (k / 18 & 1) != 0; int odd = k / 36 & 1; bool bare = k >= 72;  if (bare && !(has0 && from0 && has1 && from1)) continue; g_news = 0;     // has: nothing, the last holder, one of two        // bare: data without a count block, nothing is let go
        memset(g_mine, 0x5A, sizeof g_mine); memset(g_other, 0x33, sizeof g_other); memset(g_from, 0, sizeof g_from); memset(g_data, 0, sizeof g_data); g_data[1][8] = (char)!odd; g_from[1][8] = (char)odd; g_from[0][0x2C] = (char)odd; g_from[0][0x2D] = (char)!odd; Hold(0, has0); Hold(1, has1); if (bare) At<void*>(g_mine, 0x28) = At<void*>(g_mine, 0x30) = 0;
        Make(At<Points>(g_from[0], 0x30), 2, 0, 70); Make(At<Points>(g_from[0], 0x3C), 3, 0, 80); Make(At<Points>(g_mine, 0x10), odd, 0, 10); Make(At<Points>(g_other, 0x10), 2, 1, 50); At<float>(g_other, 0x1C) = 0.75f; g_other[0x20] = (char)odd; At<void*>(g_other, 0x24) = from0 ? g_from[0] : 0; At<void*>(g_other, 0x2C) = from1 ? g_from[1] : 0;
        char want[300] = ""; if (from0) { if (!has0) strcat(want, "new48 make0 reset0 "); } else if (has0 == 1) strcat(want, "gone0 delete0 ");
        if (from1) strcat(want, has1 ? "words " : "new18 make1 reset1 words "); else if (has1 == 1) strcat(want, "gone1 delete1 ");
        Function(g_mine, 0, g_other); EXPECT(want); CHECK(At<float>(g_mine, 0x1C) == 0.75f && g_mine[0x20] == odd && Holds(At<Points>(g_mine, 0x10), 2, 50) && At<Point*>(g_mine, 0x10) != At<Point*>(g_other, 0x10) && At<long>(g_mine, 0xC) == 0x5A5A5A5A);
        if (from0) { char* d = At<char*>(g_mine, 0x24); CHECK(d == (has0 ? g_data[0] : g_new[0]) && d[0x2C] == odd && d[0x2D] == !odd && Holds(At<Points>(d, 0x30), 2, 70) && Holds(At<Points>(d, 0x3C), 3, 80) && g_block[0].Count == has0); }
        else CHECK(At<void*>(g_mine, 0x24) == 0 && At<void*>(g_mine, 0x28) == 0 && g_block[0].Count == (has0 ? has0 - 1 : 0));
        if (from1) CHECK(At<void*>(g_mine, 0x2C) == (has1 ? g_data[1] : g_new[g_news - 1]) && At<char*>(g_mine, 0x2C)[8] == odd && g_block[1].Count == has1); else CHECK(At<void*>(g_mine, 0x2C) == 0 && At<void*>(g_mine, 0x30) == 0 && g_block[1].Count == (has1 ? has1 - 1 : 0));
    }
    printf(g_fails ? "00b22530_TEST FAIL\n" : "00b22530_TEST PASS\n");
    return g_fails ? 1 : 0;
}
