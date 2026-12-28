// Behaviour test for 0x00761B90, NShape::CSubdivisionTriangle::CSubdivisionTriangle(owner, points). It links the row's object.
// The owner is noted, the points are copied, the selected points are empty; then the up direction is worked out, on the finished object.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@16=??0CSubdivisionTriangle@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z")
#pragma comment(linker, "/alternatename:_TriangleTable=??_7CSubdivisionTriangle@NShape@@6B@")
#pragma comment(linker, "/alternatename:??0?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAE@ABV01@@Z=@CopyPoints@12")
#pragma comment(linker, "/alternatename:?GetUpDirection@CSubdivisionTriangle@NShape@@AAEXXZ=@GetUpDirection@4")
#pragma comment(linker, "/alternatename:?UpdateSubdivisions@CShape@NShape@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnSerialise@CShape@NShape@@UAEXAAVCPersistContext@@JABVC2DCoordI@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCShape@NShape@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?EditorDrawPreparePrimitivesForRendering@CClosedShapeBase@NShape@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCWorldMap@@ABVC3DVector@@ABVCRGBColour@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetType@CClosedShapeBase@NShape@@UBE?AW4EShape@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCClosedShapeBase@NShape@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsPosInShape@CSubdivisionTriangle@NShape@@UBE_NABVC3DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCSubdivisionTriangle@NShape@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
struct Vector { void *First, *Last, *End; };
struct Triangle { const void* Table; void* Owner; Vector Points, Selected; float Up[3]; unsigned long Behind; };
extern "C" Triangle* __fastcall Construct(Triangle* triangle, int, void* owner, const Vector* points);
extern "C" const void* const TriangleTable[];

static Triangle* g_triangle;
static const Vector* g_points;
static void* g_owner;
static int g_copies, g_ups, g_bad;
static char g_memory[64];
extern "C" Vector* __fastcall CopyPoints(Vector* to, int, const Vector* from)
{
    if (to != &g_triangle->Points || from != g_points || g_triangle->Owner != g_owner || g_ups) g_bad = 1;
    ++g_copies; to->First = g_memory; to->Last = to->End = g_memory + 36;
    return to;
}
extern "C" void __fastcall GetUpDirection(Triangle* triangle)
{
    if (triangle != g_triangle || g_copies != 1 || triangle->Table != TriangleTable || triangle->Selected.First || triangle->Selected.Last || triangle->Selected.End) g_bad = 1;
    ++g_ups; triangle->Up[0] = 1.0f; triangle->Up[1] = 2.0f; triangle->Up[2] = 3.0f;
}

int main()
{
    Triangle triangle, want; Vector points; int owner;
    std::memset(&triangle, 0xCD, sizeof triangle); std::memset(&points, 0x11, sizeof points); want = triangle;
    want.Table = TriangleTable; want.Owner = &owner; want.Points.First = g_memory; want.Points.Last = want.Points.End = g_memory + 36;
    want.Selected.First = want.Selected.Last = want.Selected.End = 0; want.Up[0] = 1.0f; want.Up[1] = 2.0f; want.Up[2] = 3.0f;
    g_triangle = &triangle; g_points = &points; g_owner = &owner;
    if (Construct(&triangle, 0, &owner, &points) != &triangle || g_bad || g_copies != 1 || g_ups != 1 || std::memcmp(&triangle, &want, sizeof want)) { std::printf("00761b90_TEST FAIL line %d\n", __LINE__); return 1; }
    std::printf("00761b90_TEST PASS\n");
    return 0;
}
