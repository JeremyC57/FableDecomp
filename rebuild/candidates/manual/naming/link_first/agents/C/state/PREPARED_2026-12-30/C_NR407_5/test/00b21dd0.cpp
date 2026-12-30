// Behaviour test for 0x00B21DD0: CSplineRandomOffsetData(initialSpline) -- the spline is kept and copied, the previous one is empty, and there is a limit and a speed for each of its points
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
static int g_resized; extern "C" void __fastcall ResizePoints(Points* self, void*, unsigned int count, const Point* value) { CHECK(self->First == 0 && self->Last == 0 && self->End == 0); if (count > 16) { CHECK(count == 170000000); ++g_resized; self->First = (Point*)0x200; self->Last = self->First + count; return; } static Point store[2][16]; self->First = store[g_resized++ & 1]; self->Last = self->First + count; self->End = self->Last + 3; }
#pragma comment(linker, "/alternatename:?resize@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXIABVC3DVector@@@Z=@ResizePoints@16")
static int g_assigned; extern "C" Points* __fastcall Assign(Points* self, void*, const Points* other) { CHECK(self->First == 0 && self->Last == 0 && self->End == 0); *self = *other; ++g_assigned; return self; }
#pragma comment(linker, "/alternatename:??4?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEAAV01@ABV01@@Z=@Assign@12")

extern "C" void* __fastcall Function(void* self, void*, const Spline* spline);
#pragma comment(linker, "/alternatename:@Function@12=??0CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z")

int main()
{
    for (int count = 0; count < 24; ++count) {
        static char data[0x50]; Spline spline; int points = count / 2; Make(spline.Control, points, 1, 5); spline.Tension = 0.125f * count; spline.Connected = count & 1; memset(data, 0x5A, sizeof data); g_assigned = g_resized = 0; CHECK(Function(data, 0, &spline) == data);
        CHECK(g_assigned == 1 && g_resized == 2 && At<const Spline*>(data, 0) == &spline); Spline& now = At<Spline>(data, 4); CHECK(now.Control.First == spline.Control.First && now.Control.Last == spline.Control.Last && now.Tension == spline.Tension && now.Connected == spline.Connected);
        Spline& was = At<Spline>(data, 0x18); CHECK(was.Control.First == 0 && was.Control.Last == 0 && was.Control.End == 0 && was.Tension == 0.5f && !was.Connected); CHECK(data[0x2C] == 0 && data[0x2D] == 0 && data[0x2E] == 0x5A && data[0x48] == 0x5A);
        Points& limits = At<Points>(data, 0x30); Points& speed = At<Points>(data, 0x3C); CHECK(limits.Last - limits.First == points && speed.Last - speed.First == points && limits.First != speed.First);
    }
    { static char data[0x50]; Spline spline; memset(&spline, 0, sizeof spline); spline.Control.First = (Point*)0x100; spline.Control.Last = spline.Control.First + 170000000; g_resized = 0; Function(data, 0, &spline); CHECK(g_resized == 2); }        // only the counts are looked at
    printf(g_fails ? "00b21dd0_TEST FAIL\n" : "00b21dd0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
