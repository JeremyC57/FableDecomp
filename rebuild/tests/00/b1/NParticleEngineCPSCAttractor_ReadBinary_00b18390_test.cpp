// Behaviour test for 0x00B18390: CPSCAttractor::ReadBinary(stream) -- two flags, the falling off, the parameter, one word that is passed over, radius, force and the points
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Point { float X, Y, Z; }; struct Points { Point* First; Point* Last; Point* End; };
struct Spline { Points Control; float Tension; bool Connected; char Rest[3]; };
static void Make(Points& points, int count, int room, float value) { points.First = count + room ? (Point*)malloc((count + room) * sizeof(Point)) : 0; points.Last = points.First + count; points.End = points.Last + room; for (int i = 0; i < count; ++i) { points.First[i].X = value + i; points.First[i].Y = value + i + 0.25f; points.First[i].Z = value + i + 0.5f; } }
static bool Holds(const Points& points, int count, float value) { if (points.Last - points.First != count) return false; for (int i = 0; i < count; ++i) if (points.First[i].X != value + i || points.First[i].Y != value + i + 0.25f || points.First[i].Z != value + i + 0.5f) return false; return true; }
static int g_resized; extern jmp_buf& g_leave; extern bool& g_leaves; extern "C" void __fastcall ResizePoints(Points* self, void*, unsigned int count, const Point* value) { if (g_leaves) longjmp(g_leave, 1); CHECK(self->First == 0 && self->Last == 0 && self->End == 0); static Point store[2][16]; self->First = store[g_resized++ & 1]; self->Last = self->First + count; self->End = self->Last + 3; }
#pragma comment(linker, "/alternatename:?resize@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXIABVC3DVector@@@Z=@ResizePoints@16")
// The stream: position +4, current source +0xC, bytes left in the chunk +0x14. What does not fit into the chunk goes through the other reader.
static unsigned char g_bytes[256]; static char g_stream[0x18]; static int g_over; static int g_vectors; static long g_start; static jmp_buf g_stop; static bool g_stops;
extern "C" void __fastcall ReadOver(void* self, void*, unsigned char* to, long size) { CHECK(self == g_stream && At<long>(g_stream, 0x14) < size); memcpy(to, g_bytes + (At<long>(g_stream, 4) - g_start), size); At<long>(g_stream, 4) += size; At<unsigned char*>(g_stream, 0xC) = g_bytes + (At<long>(g_stream, 4) - g_start); At<long>(g_stream, 0x14) = g_over; }
extern "C" Point* __fastcall Read3D(void* self, void*, Point* out) { CHECK(self == g_stream); out->X = 30.0f + g_vectors; out->Y = 30.25f + g_vectors; out->Z = 30.5f + g_vectors; ++g_vectors; return out; }
jmp_buf& g_leave = g_stop; bool& g_leaves = g_stops;
static void Open(int left, int next, long start = 0) { At<long>(g_stream, 4) = g_start = start; At<long>(g_stream, 8) = 0x100; At<unsigned char*>(g_stream, 0xC) = g_bytes; At<long>(g_stream, 0x14) = left; g_over = next; g_vectors = 0; }
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@ReadOver@16")
#pragma comment(linker, "/alternatename:?Read3DVector@CDataInputStream@@QAE?AVC3DVector@@XZ=@Read3D@12")
extern "C" void __fastcall Function(void* self, void*, void* in);
#pragma comment(linker, "/alternatename:@Function@12=?ReadBinary@CPSCAttractor@NParticleEngine@@UAEXAAVCDataInputStream@@@Z")

int main()
{
    for (int k = 0; k < 4 * 2 * 3 * 28; ++k) {
        static char object[0x34]; int count = k / 8 % 3 * 2, left = k / 24, i; bool other = (k & 4) != 0; memset(object, other ? 0x5A : 0xA5, sizeof object); memset(object + 0x24, 0, 12); char want[sizeof object]; memcpy(want, object, sizeof want);
        g_bytes[0] = k & 1 ? 4 : 0; g_bytes[1] = k & 2 ? 1 : 0; for (i = 0; i < 6; ++i) { long word = i == 5 ? count : 0x01020304 * (i + 1) + k; memcpy(g_bytes + 2 + i * 4, &word, 4); } Open(left, k & 1 ? 0 : 5); g_resized = 0;
        want[0xC] = (char)(want[0xC] & ~3 | k & 3); memcpy(want + 0x10, g_bytes + 2, 8); memcpy(want + 0x1C, g_bytes + 14, 8); Function(object, 0, g_stream);
        CHECK(!memcmp(want, object, 0x24) && !memcmp(want + 0x30, object + 0x30, 4) && g_resized == 1 && g_vectors == count && Holds(At<Points>(object, 0x24), count, 30)); CHECK(At<long>(g_stream, 4) == 26 && At<unsigned char*>(g_stream, 0xC) == g_bytes + 26); if (left >= 26) CHECK(At<long>(g_stream, 0x14) == left - 26);
    }
    // A position above 0x7FFFFFFF is not read: the first parts stand up to that position, the next one stays where it is.
    static const int sizes[9] = { 1, 1, 4, 4, 4, 4, 4, 4, 1 };        // the last one: all parts fit, up to the last position
    g_stops = true;
    for (int part = 0, before = 0; part < 9; before += sizes[part++]) for (int chunk = 0; chunk < 2; ++chunk) for (int spare = 0; spare < (sizes[part] == 4 ? 4 : 1); ++spare) {
        static char object[0x34]; memset(object, 0, sizeof object); memset(g_bytes, 0, sizeof g_bytes); long start = 0x7FFFFFFF - before - spare; Open(chunk ? 64 : 0, 0, start);
        if (!setjmp(g_stop)) Function(object, 0, g_stream); CHECK(At<long>(g_stream, 4) == start + before && At<unsigned char*>(g_stream, 0xC) == g_bytes + before && At<long>(g_stream, 0x14) == (chunk ? 64 - before : 0));
    }
    printf(g_fails ? "00b18390_TEST FAIL\n" : "00b18390_TEST PASS\n");
    return g_fails ? 1 : 0;
}
