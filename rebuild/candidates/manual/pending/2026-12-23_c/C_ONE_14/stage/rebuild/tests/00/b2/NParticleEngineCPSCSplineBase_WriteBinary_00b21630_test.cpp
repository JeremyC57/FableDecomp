// Behaviour test for 0x00B21630: CPSCSplineBase::WriteBinary(stream) -- the count and the points, then a flag and the body of each of the two optional parts
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
// The blocks of the heap that are in use.
static int Used() { _HEAPINFO at; at._pentry = 0; int n = 0; while (_heapwalk(&at) == _HEAPOK) n += at._useflag == _USEDENTRY; return n; }
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Point { float X, Y, Z; }; struct Points { Point* First; Point* Last; Point* End; };
static void Make(Points& points, int count, int room, float value) { points.First = count + room ? (Point*)malloc((count + room) * sizeof(Point)) : 0; points.Last = points.First + count; points.End = points.Last + room; for (int i = 0; i < count; ++i) { points.First[i].X = value + i; points.First[i].Y = value + i + 0.25f; points.First[i].Z = value + i + 0.5f; } }
static bool Holds(const Points& points, int count, float value) { if (points.Last - points.First != count) return false; for (int i = 0; i < count; ++i) if (points.First[i].X != value + i || points.First[i].Y != value + i + 0.25f || points.First[i].Z != value + i + 0.5f) return false; return true; }
struct Spline { Points Control; float Tension; bool Connected; char Rest[3]; };
struct Base { void* Table; void* System; long Bits; float Speed; Spline Curve; void* Offset; void* OffsetInfo; void* Pos; void* PosInfo; }; static int g_stream; static Base g_base; static int g_n;
extern "C" void __fastcall WriteULONG(void* stream, void*, unsigned long value) { CHECK(stream == &g_stream); char b[32]; sprintf(b, "U%lu", value); Log(b); }
extern "C" void __fastcall WriteEBOOL(void* stream, void*, int value) { CHECK(stream == &g_stream); Log(value & 0xFF ? "yes" : "no"); }
extern "C" void __fastcall Write3DVector(void* stream, void*, const Point* value) { CHECK(stream == &g_stream); char b[64]; sprintf(b, "%g/%g/%g", value->X, value->Y, value->Z); Log(b); CHECK(value < g_base.Curve.Control.First || value >= g_base.Curve.Control.End); }
extern "C" void __fastcall WriteOffset(void* self, void*, void* stream) { CHECK(self == g_base.Offset && stream == &g_stream); Log("offset"); }
extern "C" void __fastcall WritePos(void* self, void*, void* stream) { CHECK(self == g_base.Pos && stream == &g_stream); Log("pos"); }
#pragma comment(linker, "/alternatename:?WriteULONG@CDataOutputStream@@QAEXK@Z=@WriteULONG@12")
#pragma comment(linker, "/alternatename:?WriteEBOOL@CDataOutputStream@@QAEX_N@Z=@WriteEBOOL@12")
#pragma comment(linker, "/alternatename:?Write3DVector@CDataOutputStream@@QAEXABVC3DVector@@@Z=@Write3DVector@12")
#pragma comment(linker, "/alternatename:?WriteBinary@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QBEXAAVCDataOutputStream@@@Z=@WriteOffset@12")
#pragma comment(linker, "/alternatename:?WriteBinary@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QBEXAAVCDataOutputStream@@@Z=@WritePos@12")

extern "C" void __fastcall Function(const void* self, void*, void* stream);
#pragma comment(linker, "/alternatename:@Function@12=?WriteBinary@CPSCSplineBase@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z")

// Named by other functions of the object, never called here.
extern "C" void Unexpected() { printf("unexpected call\n"); exit(1); }
#pragma comment(linker, "/alternatename:?v000@CPSCBase@NParticleEngine@@UAEXXZ=_Unexpected")

int main()
{
    int used[4]; for (int turn = 0; turn < 4; used[turn++] = Used()) for (int again = 0; again < 8; ++again) for (int count = 0; count < 9; ++count) for (int parts = 0; parts < 4; ++parts) {
        char want[2048]; sprintf(want, "U%d ", count); for (int i = 0; i < count; ++i) sprintf(want + strlen(want), "%g/%g/%g ", 5.0 + i, 5.25 + i, 5.5 + i); strcat(want, parts & 1 ? "yes offset " : "no "); strcat(want, parts & 2 ? "yes pos " : "no ");
        memset(&g_base, 0x5A, sizeof g_base); Make(g_base.Curve.Control, count, 1 + count % 2, 5); g_base.Offset = parts & 1 ? &g_fails : 0; g_base.Pos = parts & 2 ? &g_n : 0; const Base was = g_base; Function(&g_base, 0, &g_stream); EXPECT(want); CHECK(memcmp(&was, &g_base, sizeof was) == 0 && Holds(g_base.Curve.Control, count, 5)); free(g_base.Curve.Control.First);
    }
    CHECK(used[3] <= used[1] + 1);        // the turns are alike, so a block that is lost in each shows in the count
    printf(g_fails ? "00b21630_TEST FAIL\n" : "00b21630_TEST PASS\n");
    return g_fails ? 1 : 0;
}
