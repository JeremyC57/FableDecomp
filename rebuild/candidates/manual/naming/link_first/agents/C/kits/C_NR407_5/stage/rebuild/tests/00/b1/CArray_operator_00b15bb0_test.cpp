// Behaviour test for 0x00B15BB0: CArray<C3DVector>::operator=(other) -- the array holds the points of the other one, in its own storage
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
#pragma comment(linker, "/alternatename:@Function@12=??4?$CArray@VC3DVector@@@@QAEAAV0@ABV0@@Z")

// Named by other functions of the object, never called here.
extern "C" void Unexpected() { printf("unexpected call\n"); exit(1); }
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Read3DVector@CDataInputStream@@QAE?AVC3DVector@@XZ=_Unexpected")
class C3DVector { public: float X, Y, Z; };
namespace std { template<class T> class allocator; template<class T, class A> class vector { protected: template<class I> T* _M_allocate_and_copy(unsigned int count, I first, I last); };
template<> template<> C3DVector* vector<C3DVector, allocator<C3DVector> >::_M_allocate_and_copy<const C3DVector*>(unsigned int count, const C3DVector* first, const C3DVector* last) { C3DVector* place = count ? (C3DVector*)malloc(count * sizeof(C3DVector)) : 0; if (first != last) memcpy(place, first, (char*)last - (char*)first); return place; } }
int main()
{
    for (int had = 0; had < 12; ++had) for (int count = 0; count < 12; ++count) {
        Points to[3], from; memset(to, 0x5A, sizeof to); Make(to[1], had, had % 4, 70); Make(from, count, 2, 5); const Points was = from; Point* place = to[1].First; int room = had + had % 4;
        CHECK(Function(to + 1, 0, &from) == to + 1); CHECK(Holds(to[1], count, 5) && to[1].End >= to[1].Last && (count == 0 || to[1].First != from.First)); if (count <= room) CHECK(to[1].First == place && to[1].End == place + room);
        CHECK(memcmp(&was, &from, sizeof was) == 0 && Holds(from, count, 5)); for (unsigned i = 0; i < sizeof(Points); ++i) CHECK(((char*)to)[i] == 0x5A && ((char*)(to + 2))[i] == 0x5A);
        CHECK(Function(to + 1, 0, to + 1) == to + 1 && Holds(to[1], count, 5));
    }
    printf(g_fails ? "00b15bb0_TEST FAIL\n" : "00b15bb0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
