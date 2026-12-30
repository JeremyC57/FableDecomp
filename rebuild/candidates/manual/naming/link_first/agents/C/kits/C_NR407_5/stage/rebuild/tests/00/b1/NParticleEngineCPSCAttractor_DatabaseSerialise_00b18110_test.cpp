// Behaviour test for 0x00B18110: CPSCAttractor::DatabaseSerialise(context, info) -- each value goes through the context under its name; read as text, the parameter names become checksums
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// Leaves a value where the next call has its locals: Fable.exe reads some of them before it has written them.
static void Spread(void** place, int count, void* value) { while (count--) place[count] = value; } static void (*g_spread)(void**, int, void*) = Spread;
static void __fastcall PrimeBelow(void* value) { void* below[128]; g_spread(below, 128, value); } static void (__fastcall *g_prime)(void*) = PrimeBelow;
struct Point { float X, Y, Z; }; struct Points { Point* First; Point* Last; Point* End; };
struct Spline { Points Control; float Tension; bool Connected; char Rest[3]; };
static void Make(Points& points, int count, int room, float value) { points.First = count + room ? (Point*)malloc((count + room) * sizeof(Point)) : 0; points.Last = points.First + count; points.End = points.Last + room; for (int i = 0; i < count; ++i) { points.First[i].X = value + i; points.First[i].Y = value + i + 0.25f; points.First[i].Z = value + i + 0.5f; } }
static bool Holds(const Points& points, int count, float value) { if (points.Last - points.First != count) return false; for (int i = 0; i < count; ++i) if (points.First[i].X != value + i || points.First[i].Y != value + i + 0.25f || points.First[i].Z != value + i + 0.5f) return false; return true; }
// The context calls: the name, the value and its default are looked at; when the context reads, a new value is given.
static char g_context[0x20], g_object[0x34]; static bool g_reads; static int g_turn; static long g_size; static int g_texts, g_sum; struct Text { const char* Chars; long Length; }; static Text g_text[2] = { { "first", 5 }, { "second", 6 } };
static void Spoil(const void* none) { *(long*)none = 0x5A5A5A5A; }        // the next default has to be written again
static void Name(void* self, const char* name) { CHECK(self == g_context); Log(name); }
extern "C" void __fastcall TransferBool(void* self, void*, const char* name, bool* value, const bool* none) { static int n; Name(self, name); CHECK(!*none && *value == ((At<char>(g_object, 0xC) >> n & 1) != 0)); if (g_reads) *value = (g_turn >> n & 1) != 0; n ^= 1; *(bool*)none = true; }
extern "C" void __fastcall TransferWord(void* self, void*, const char* name, unsigned long* value, const unsigned long* none) { Name(self, name); CHECK(*none == 0 && !g_reads && (value == &At<unsigned long>(g_object, 0x14) || value == &At<unsigned long>(g_object, 0x18))); Log(value == &At<unsigned long>(g_object, 0x14) ? "a" : "b"); Spoil(none); }
extern "C" void __fastcall TransferText(void* self, void*, const char* name, Text** value, Text** none) { Name(self, name); CHECK(*none == 0 && g_reads && g_texts == 2); *value = g_turn >> (2 + g_sum) & 1 ? &g_text[g_sum] : 0; }
extern "C" void __fastcall TransferFloat(void* self, void*, const char* name, float* value, const float* none) { Name(self, name); CHECK(*none == 0 && (value == &At<float>(g_object, 0x1C) || value == &At<float>(g_object, 0x20))); if (g_reads) *value = value == &At<float>(g_object, 0x1C) ? 11.0f : 12.0f; Log(value == &At<float>(g_object, 0x1C) ? "a" : "b"); Spoil(none); }
extern "C" void __fastcall TransferLong(void* self, void*, const char* name, long* value, const long* none) { Name(self, name); CHECK(*none == 0); if (value == &At<long>(g_object, 0x10)) { Log("a"); if (g_reads) *value = 13; } else { CHECK(*value == At<Points>(g_object, 0x24).Last - At<Points>(g_object, 0x24).First); if (g_reads) *value = g_size; } Spoil(none); }
extern "C" void __fastcall TransferPoint(void* self, void*, const char* name, Point* value, const Point* none) { Name(self, name); CHECK(none->X == 0 && none->Y == 0 && none->Z == 0); if (g_reads) { long i = value - At<Point*>(g_object, 0x24); value->X = 60.0f + i; value->Y = 60.25f + i; value->Z = 60.5f + i; } }
static Text** g_alive[8]; static void Alive(Text** text, bool now) { for (int i = 0; i < 8; ++i) if (g_alive[i] == (now ? 0 : text)) { g_alive[i] = now ? text : 0; return; } CHECK(!"a text that is not there"); }
extern "C" void* __fastcall NoText(Text** self) { *self = 0; ++g_texts; Alive(self, true); return self; }
extern "C" void* __fastcall CopyText(Text** self, void*, Text* const* other) { *self = *other; ++g_texts; Alive(self, true); return self; }
extern "C" void __fastcall FreeText(Text** self) { *self = (Text*)1; --g_texts; Alive(self, false); }
extern "C" char g_null = 0; extern "C" unsigned long __fastcall Checksum(unsigned long start, const char* text, unsigned long length) { bool some = (g_turn >> (2 + g_sum) & 1) != 0; CHECK(start == 0 && text == (some ? g_text[g_sum].Chars : &g_null) && length == (unsigned long)(some ? g_text[g_sum].Length : 0)); return 500 + g_sum++; }
extern "C" void __fastcall ResizePoints(Points* self, void*, unsigned int count, const Point* value) { static Point store[8]; CHECK(self == &At<Points>(g_object, 0x24)); if (g_reads) { self->First = store; self->Last = store + count; } else CHECK(count == (unsigned int)(self->Last - self->First)); Log("resize"); }
class CCharString { public: Text* Data; }; class C3DVector { public: float X, Y, Z; };
class CPersistContext { public: template<class T> void Transfer(const char* name, T& value, const T& standard); };
template<> void CPersistContext::Transfer<bool>(const char* name, bool& value, const bool& standard) { TransferBool(this, 0, name, (bool*)&value, (bool*)&standard); }
template<> void CPersistContext::Transfer<unsigned long>(const char* name, unsigned long& value, const unsigned long& standard) { TransferWord(this, 0, name, (unsigned long*)&value, (unsigned long*)&standard); }
template<> void CPersistContext::Transfer<CCharString>(const char* name, CCharString& value, const CCharString& standard) { TransferText(this, 0, name, (Text**)&value, (Text**)&standard); }
template<> void CPersistContext::Transfer<float>(const char* name, float& value, const float& standard) { TransferFloat(this, 0, name, (float*)&value, (float*)&standard); }
template<> void CPersistContext::Transfer<long>(const char* name, long& value, const long& standard) { TransferLong(this, 0, name, (long*)&value, (long*)&standard); }
template<> void CPersistContext::Transfer<C3DVector>(const char* name, C3DVector& value, const C3DVector& standard) { TransferPoint(this, 0, name, (Point*)&value, (Point*)&standard); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@NoText@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeText@4")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_null")
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=@Checksum@12")
#pragma comment(linker, "/alternatename:?resize@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXIABVC3DVector@@@Z=@ResizePoints@16")
extern "C" void __fastcall Function(void* self, void*, void* context, const void* info);
#pragma comment(linker, "/alternatename:@Function@16=?DatabaseSerialise@CPSCAttractor@NParticleEngine@@UAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@2@@Z")

int main()
{
    for (int k = 0; k < 16 * 5 * 4 * 4; ++k) {
        int mode = k / 16 % 5, had = "\0\1\11\24"[k / 80 % 4], i; g_turn = k & 15; g_size = k / 320; g_reads = mode != 1 && mode != 3; g_sum = 0; memset(g_context, 0x11, sizeof g_context); At<long>(g_context, 0x18) = mode; g_texts = 0;
        for (i = 0; i < 0x34; ++i) g_object[i] = (char)(i * 5 + k); static Point points[24]; Points start = { points, points + had, points + 24 }; for (i = 0; i < had; ++i) { points[i].X = 70.0f + i; points[i].Y = 70.25f + i; points[i].Z = 70.5f + i; } At<Points>(g_object, 0x24) = start; At<long>(g_object, 0x10) = 3; At<float>(g_object, 0x1C) = 1; At<float>(g_object, 0x20) = 2;
        char want[0x34]; memcpy(want, g_object, sizeof want); if (g_reads) { want[0xC] = (char)(want[0xC] & ~3 | g_turn & 3); At<long>(want, 0x14) = 500; At<long>(want, 0x18) = 501; At<float>(want, 0x1C) = 11; At<float>(want, 0x20) = 12; At<long>(want, 0x10) = 13; }
        char steps[1600] = "AttractorEnabled AttractorUseParamPosition "; strcat(steps, g_reads ? "AttractorPositionParam AttractorPositionParamName " : "AttractorPositionParam a AttractorPositionParamName b "); strcat(steps, "AttractorInfluenceRadius a AttractorInfluenceForce b AttractorInfluenceFallOffType a AttractorUserPointsArraySize resize ");
        int size = g_reads ? g_size : had; for (i = 0; i < size; ++i) { strcat(steps, "AttractorUserPointsArray" + i); strcat(steps, " "); }        // the name loses a letter at the front for each point
        g_prime((void*)0x5A5A5A5A); Function(g_object, 0, g_context, (void*)0x5A5A5A5A); EXPECT(steps); CHECK(g_texts == 0 && g_sum == (g_reads ? 2 : 0) && !memcmp(want, g_object, 0x24) && !memcmp(want + 0x30, g_object + 0x30, 4) && Holds(At<Points>(g_object, 0x24), size, g_reads ? 60.0f : 70.0f));
    }
    // a count that shows every digit of the division by the size of a point; the points are not looked at when the context reads
    g_reads = true; g_size = 0; g_turn = 0; g_sum = 0; g_texts = 0; At<long>(g_context, 0x18) = 0; { Points far = { (Point*)0x100, (Point*)0x100 + 170000000, 0 }; At<Points>(g_object, 0x24) = far; At<char>(g_object, 0xC) = 0; } Function(g_object, 0, g_context, 0); g_log[0] = 0;
    printf(g_fails ? "00b18110_TEST FAIL\n" : "00b18110_TEST PASS\n");
    return g_fails ? 1 : 0;
}
