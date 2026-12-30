// Behaviour test for 0x00765370, the scalar deleting destructor of NShape::CSubdivisionTriangle. It links the row's object.
// The blocks of the selected points and of the points are freed, once each, and an empty list frees nothing. With flag 1 the object is deleted too, without it the object stays; the object is returned.
// Every block of the program: nothing is reused, so a second free shows.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=??_GCSubdivisionTriangle@NShape@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??RCIsPointFinalLinkInTriangleWithMatchingCirculation@NShape@@QBE_NABVC3DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IntersectsWith@C2DLineF@@QBE_NABV1@AAVC2DVector@@M@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateSubdivisions@CShape@NShape@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnSerialise@CShape@NShape@@UAEXAAVCPersistContext@@JABVC2DCoordI@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCShape@NShape@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?EditorDrawPreparePrimitivesForRendering@CClosedShapeBase@NShape@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCWorldMap@@ABVC3DVector@@ABVCRGBColour@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetType@CClosedShapeBase@NShape@@UBE?AW4EShape@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCClosedShapeBase@NShape@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsPosInShape@CSubdivisionTriangle@NShape@@UBE_NABVC3DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetUpDirection@CSubdivisionTriangle@NShape@@AAEXXZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
static char g_heap[1 << 20]; static size_t g_used; static void* g_block[8192]; static char g_state[8192]; static int g_blocks, g_bad;
static void* Take(size_t size, char kind) { if (g_blocks == 8192 || g_used + size > sizeof g_heap) { std::printf("FAIL no memory\n"); std::exit(2); } void* p = g_heap + g_used; g_used += (size + 7) & ~7; std::memset(p, 0xCD, size); g_state[g_blocks] = kind; g_block[g_blocks++] = p; return p; }
static void Give(void* p, char kind) { if (!p) return; for (int i = g_blocks; i-- > 0;) if (g_block[i] == p) { if (g_state[i] != kind) g_bad = 1; g_state[i] = 0; return; } g_bad = 1; }
static int Live(char kind) { int n = 0; for (int i = 0; i < g_blocks; ++i) n += g_state[i] == kind; return n; }
static void Fresh() { static size_t floor = g_used; g_blocks = g_bad = 0; g_used = floor; }      // what the C library took before main stays
extern "C" void* __cdecl malloc(size_t size) { return Take(size, 1); }
extern "C" void __cdecl free(void* p) { Give(p, 1); }
void* operator new(size_t size) { return Take(size, 2); }
void operator delete(void* p) { Give(p, 2); }
struct Vector { void *First, *Last, *End; };
struct Triangle { const void* Table; void* Owner; Vector Points, Selected; float Up[3]; };
extern "C" Triangle* __fastcall Run(Triangle* t, int, unsigned int flags);
#define CHECK(x) if (!(x)) { std::printf("00765370_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    for (int points = 0; points < 2; ++points) for (int selected = 0; selected < 2; ++selected) for (int flag = 0; flag < 2; ++flag) {
        Fresh(); Triangle* t = static_cast<Triangle*>(operator new(sizeof(Triangle))); int owner; t->Owner = &owner; void* other = malloc(12);
        t->Points.First = points ? malloc(36) : 0; t->Selected.First = selected ? malloc(8) : 0; t->Points.Last = t->Points.End = t->Points.First; t->Selected.Last = t->Selected.End = t->Selected.First;
        CHECK(Run(t, 0, flag) == t);
        CHECK(!g_bad && Live(1) == 1 && g_state[1] == 1 && Live(2) == 1 - flag);
    }
    std::printf("00765370_TEST PASS\n");
    return 0;
}
