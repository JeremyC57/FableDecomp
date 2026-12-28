// Behaviour test for 0x00761B90, NShape::CSubdivisionTriangle::CSubdivisionTriangle(owner, points). It links the row's object.
// The owner is noted, the points are copied to a block of their own, the selected points are empty; then the up direction is worked out once, on the finished object.
// Every block of the program: nothing is reused, so a second free shows.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@16=??0CSubdivisionTriangle@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z")
#pragma comment(linker, "/alternatename:_TriangleTable=??_7CSubdivisionTriangle@NShape@@6B@")
#pragma comment(linker, "/alternatename:?GetUpDirection@CSubdivisionTriangle@NShape@@AAEXXZ=@GetUpDirection@4")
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
#pragma comment(linker, "/alternatename:??_GCSubdivisionTriangle@NShape@@UAEPAXI@Z=_Unexpected")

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
extern "C" Triangle* __fastcall Construct(Triangle* triangle, int, void* owner, const Vector* points);
extern "C" const void* const TriangleTable[];
static Triangle* g_triangle; static const Vector* g_points; static int g_owner, g_size, g_ups;
static bool Finished() // all but the up direction
{
    const Triangle& t = *g_triangle; const Vector &to = t.Points, &from = *g_points;
    if (t.Table != TriangleTable || t.Owner != &g_owner || t.Selected.First || t.Selected.Last || t.Selected.End) return false;
    if (static_cast<char*>(to.Last) - static_cast<char*>(to.First) != g_size || (g_size && (to.First == from.First || std::memcmp(to.First, from.First, g_size)))) return false;
    return Live(1) == (to.First != 0) && Live(2) == 0 && !g_bad;
}
extern "C" void __fastcall GetUpDirection(Triangle* t) { if (t != g_triangle || !Finished()) g_bad = 1; ++g_ups; t->Up[0] = 1.0f; t->Up[1] = 2.0f; t->Up[2] = 3.0f; }
#define CHECK(x) if (!(x)) { std::printf("00761b90_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    float points[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 }, before[12]; std::memcpy(before, points, sizeof before);
    for (int n = 0; n < 5; ++n) {
        unsigned long memory[13]; std::memset(memory, 0xCD, sizeof memory); Triangle* t = reinterpret_cast<Triangle*>(memory + 1);
        Vector from = { points, points + 3 * n, points + 12 }, same = from; Fresh(); g_triangle = t; g_points = &from; g_size = 12 * n; g_ups = 0;
        CHECK(Construct(t, 0, &g_owner, &from) == t && g_ups == 1 && Finished());
        CHECK(t->Up[0] == 1.0f && t->Up[1] == 2.0f && t->Up[2] == 3.0f && memory[0] == 0xCDCDCDCD && memory[12] == 0xCDCDCDCD);
        CHECK(!std::memcmp(points, before, sizeof points) && !std::memcmp(&from, &same, sizeof from));
    }
    std::printf("00761b90_TEST PASS\n");
    return 0;
}
