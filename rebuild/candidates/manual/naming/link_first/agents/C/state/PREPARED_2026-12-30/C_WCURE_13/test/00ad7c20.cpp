// Links the row's object: std::vector<QuadricOptimiserInternals::CUniqueVertex>::erase(first, last). The elements behind the range move down (the flag by value, both index sets through their assignment), the ones left over at the end are
// ended in order, `first` comes back. The set's assignment and the vertex's destructor are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Set { unsigned long Words[3]; }; struct Vertex { unsigned char Exists, Rest[3]; Set Indices, Faces; }; struct Vector { Vertex *first, *last, *end; };
static Vertex g_room[9]; static int g_ended = 0, g_sets = 0; static Vertex* g_next = 0;
extern "C" Set* __fastcall AssignSet(Set* self, int, const Set* other) { size_t at = ((char*)self - (char*)g_room) % sizeof(Vertex); ++g_sets; CHECK((at == 4 || at == 0x10) && ((char*)other - (char*)g_room) % sizeof(Vertex) == at); *self = *other; return self; }
extern "C" void __fastcall VertexGone(Vertex* self, int) { CHECK(self == g_next); ++g_next; ++g_ended; }
extern "C" Vertex* __fastcall Row(Vector* self, int, Vertex* first, Vertex* last);
#pragma comment(linker, "/alternatename:@Row@16=?erase@?$vector@VCUniqueVertex@QuadricOptimiserInternals@@V?$allocator@VCUniqueVertex@QuadricOptimiserInternals@@@std@@@std@@QAEPAVCUniqueVertex@QuadricOptimiserInternals@@PAV34@0@Z")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@QAEAAV01@ABV01@@Z=@AssignSet@12")
#pragma comment(linker, "/alternatename:??1CUniqueVertex@QuadricOptimiserInternals@@QAE@XZ=@VertexGone@8")
static void Make(Vertex* v, int s) { int k; v->Exists = (unsigned char)(s * 31 + 1); v->Rest[0] = v->Rest[1] = v->Rest[2] = 0x5A; for (k = 0; k < 3; ++k) { v->Indices.Words[k] = 1000 * s + k; v->Faces.Words[k] = 1000 * s + 500 + k; } }
int main()
{
    int n, a, b, i;
    for (n = 0; n <= 7; ++n) for (a = 0; a <= n; ++a) for (b = a; b <= n; ++b) {
        Vector v = { g_room, g_room + n, g_room + 8 }; Vertex want[9]; std::memset(g_room, 0x5A, sizeof(g_room)); for (i = 0; i < n; ++i) Make(g_room + i, i); std::memcpy(want, g_room, sizeof(want));
        for (i = b; i < n; ++i) Make(want + i - (b - a), i); g_ended = g_sets = 0; g_next = g_room + n - (b - a);
        CHECK(Row(&v, 0, g_room + a, g_room + b) == g_room + a); CHECK(v.first == g_room && v.last == g_room + n - (b - a) && v.end == g_room + 8 && g_ended == b - a && g_sets == 2 * (n - b) && std::memcmp(want, g_room, sizeof(want)) == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ad7c20_TEST PASS\n");
    return 0;
}
