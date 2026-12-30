// Links the row's object: std::__copy_backward(first, last, result, tag, int*) for QuadricOptimiserInternals::COptimisedVertex (0xB8 bytes): the range is assigned to the places that end at `result`, the last one first, also when both overlap; the
// new first place comes back. The assignments of the three trees in a vertex are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Set { unsigned long Words[3]; };
struct Vertex { unsigned long Vectors[9], Pad0; double Error[11]; float Cost; Set Faces; unsigned char Exists, Pad1[3]; unsigned long Unique, Output; Set Groups, Pairs; unsigned long Pad2; };
static Vertex g_room[10]; static int g_sets[3];
static Set* Take(Set* self, const Set* other, size_t at, int which) { ++g_sets[which]; CHECK(((char*)self - (char*)g_room) % sizeof(Vertex) == at && ((char*)other - (char*)g_room) % sizeof(Vertex) == at); *self = *other; return self; }
extern "C" Set* __fastcall AssignFaces(Set* self, int, const Set* other) { return Take(self, other, 0x84, 0); }
extern "C" Set* __fastcall AssignGroups(Set* self, int, const Set* other) { return Take(self, other, 0x9C, 1); }
extern "C" Set* __fastcall AssignPairs(Set* self, int, const Set* other) { return Take(self, other, 0xA8, 2); }
extern "C" Vertex* __fastcall Row(Vertex* first, Vertex* last, Vertex* result, const void* tag, int* distance);
#pragma comment(linker, "/alternatename:@Row@20=??$__copy_backward@PAVCOptimisedVertex@QuadricOptimiserInternals@@PAV12@H@std@@YIPAVCOptimisedVertex@QuadricOptimiserInternals@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@QAEAAV01@ABV01@@Z=@AssignFaces@12")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@KU?$pair@$$CBKM@std@@U?$_Select1st@U?$pair@$$CBKM@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKM@std@@@2@@std@@QAEAAV01@ABV01@@Z=@AssignGroups@12")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@KU?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Select1st@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@std@@QAEAAV01@ABV01@@Z=@AssignPairs@12")
static void Make(Vertex* v, int s, bool pads) { int i; Vertex x; for (i = 0; i < 0xB8; ++i) ((unsigned char*)&x)[i] = (unsigned char)(i * 7 + s * 29 + 1); for (i = 0; i < 11; ++i) x.Error[i] = s * 100 + i + 0.25; x.Cost = s + 0.5f; if (!pads) { x.Pad0 = v->Pad0; x.Pad2 = v->Pad2; std::memcpy(x.Pad1, v->Pad1, 3); } *v = x; }
int main()
{
    int n, a, b, r, i; char tag = 0; CHECK(sizeof(Vertex) == 0xB8);
    for (n = 0; n <= 5; ++n) for (a = 0; a + n <= 8; ++a) for (r = a + n; r <= 9; ++r) {
        b = a + n; static Vertex want[10]; for (i = 0; i < 10; ++i) Make(g_room + i, i, true); std::memcpy(want, g_room, sizeof(want)); for (i = 0; i < n; ++i) Make(want + r - n + i, a + i, false); g_sets[0] = g_sets[1] = g_sets[2] = 0;
        CHECK(Row(g_room + a, g_room + b, g_room + r, &tag, 0) == g_room + r - n); CHECK(std::memcmp(want, g_room, sizeof(want)) == 0 && g_sets[0] == n && g_sets[1] == n && g_sets[2] == n);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ad7120_TEST PASS\n");
    return 0;
}
