// Behaviour test for 0x00B22670: CPSCSplineBase::DatabaseSerialise(context, info) -- tension, connected ends and points go through the context; when it reads, offsets and parameters are made new
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
// malloc and free of the row and the test: each block has twelve more bytes behind it, and free looks whether something wrote there.
extern "C" { __declspec(dllimport) void* __stdcall HeapAlloc(void* heap, unsigned long flags, unsigned long size); __declspec(dllimport) int __stdcall HeapFree(void* heap, unsigned long flags, void* place); __declspec(dllimport) unsigned long __stdcall HeapSize(void* heap, unsigned long flags, const void* place); }
static int g_behind;
extern "C" void* __cdecl malloc(size_t size) { char* place = (char*)HeapAlloc((void*)_get_heap_handle(), 0, size + 12); memset(place + size, 0x7E, 12); return place; }
extern "C" void __cdecl free(void* place) { if (!place) return; void* heap = (void*)_get_heap_handle(); char* end = (char*)place + HeapSize(heap, 0, place); for (int i = 1; i <= 12; ++i) g_behind += end[-i] != 0x7E; HeapFree(heap, 0, place); }
// The blocks of the heap that are in use, and a heap that is not clean where new blocks come from.
static int Used() { _HEAPINFO at; at._pentry = 0; int n = 0; while (_heapwalk(&at) == _HEAPOK) n += at._useflag == _USEDENTRY; return n; }
static void Soil() { void* place[24]; int i; for (i = 0; i < 24; ++i) place[i] = memset(malloc(12 + i * 12), 0x5A, 12 + i * 12); for (i = 0; i < 24; ++i) free(place[i]); }
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// Leaves a value where the next call has its locals: Fable.exe reads some of them before it has written them.
static void Spread(void** place, int count, void* value) { while (count--) place[count] = value; } static void (*g_spread)(void**, int, void*) = Spread;
static void PrimeBelow(void* value) { void* below[128]; g_spread(below, 128, value); } static void (*g_prime)(void*) = PrimeBelow;
struct Point { float X, Y, Z; }; struct Points { Point* First; Point* Last; Point* End; };
struct Spline { Points Control; float Tension; bool Connected; char Rest[3]; };
static void Make(Points& points, int count, int room, float value) { points.First = count + room ? (Point*)malloc((count + room) * sizeof(Point)) : 0; points.Last = points.First + count; points.End = points.Last + room; for (int i = 0; i < count; ++i) { points.First[i].X = value + i; points.First[i].Y = value + i + 0.25f; points.First[i].Z = value + i + 0.5f; } }
static bool Holds(const Points& points, int count, float value) { if (points.Last - points.First != count) return false; for (int i = 0; i < count; ++i) if (points.First[i].X != value + i || points.First[i].Y != value + i + 0.25f || points.First[i].Z != value + i + 0.5f) return false; return true; }
// The stream: position +4, current source +0xC, bytes left in the chunk +0x14. What does not fit into the chunk goes through the other reader.
static unsigned char g_bytes[256]; static char g_stream[0x18]; static int g_over; static int g_vectors;
extern "C" void __fastcall ReadOver(void* self, void*, unsigned char* to, long size) { CHECK(self == g_stream && At<long>(g_stream, 0x14) < size); memcpy(to, g_bytes + At<long>(g_stream, 4), size); At<long>(g_stream, 4) += size; At<unsigned char*>(g_stream, 0xC) = g_bytes + At<long>(g_stream, 4); At<long>(g_stream, 0x14) = g_over; }
extern "C" Point* __fastcall Read3D(void* self, void*, Point* out) { CHECK(self == g_stream); out->X = 30.0f + g_vectors; out->Y = 30.25f + g_vectors; out->Z = 30.5f + g_vectors; ++g_vectors; return out; }
static void Open(int left, int next) { At<long>(g_stream, 4) = 0; At<long>(g_stream, 8) = 0x100; At<unsigned char*>(g_stream, 0xC) = g_bytes; At<long>(g_stream, 0x14) = left; g_over = next; g_vectors = 0; }
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@ReadOver@16")
#pragma comment(linker, "/alternatename:?Read3DVector@CDataInputStream@@QAE?AVC3DVector@@XZ=@Read3D@12")

// The object: spline at +0x10, counted pointers to the random offsets (+0x24) and to the position parameters (+0x2C).
#include <new>
struct Block { long Count; void* Delete; void* Data; }; static Block g_block[2]; static char g_mine[0x34], g_data[2][0x48]; static struct { void* At; size_t Size; } g_made[4]; static int g_mades; static int g_info;
void* __cdecl operator new(size_t size) { CHECK(g_mades < 4 && (size == 0x48 || size == 0x18 || size == 0xC)); char text[16]; sprintf(text, "new%d", (int)size); Log(text); g_made[g_mades].Size = size; void* place = malloc(size); memset(place, 0x5A, size); return g_made[g_mades++].At = place; }
void __cdecl operator delete(void* place) { for (int i = 0; i < 2; ++i) if (place == &g_block[i]) { Log(i ? "delete1" : "delete0"); return; } for (int j = 0; j < g_mades; ++j) if (g_made[j].At == place) { char text[16]; sprintf(text, "free%d", (int)g_made[j].Size); Log(text); g_made[j].At = 0; free(place); return; } CHECK(!"unknown place"); }
static void __fastcall Gone(void* data) { CHECK(data == g_data[0] || data == g_data[1]); Log(data == g_data[0] ? "gone0" : "gone1"); }
static void Hold(int which, long holders) { g_block[which].Count = holders; g_block[which].Delete = (void*)Gone; g_block[which].Data = g_data[which]; At<void*>(g_mine, 0x24 + which * 8) = holders ? g_data[which] : 0; At<void*>(g_mine, 0x28 + which * 8) = holders ? &g_block[which] : 0; }
// The context: mode +0x18 (0 and 1 text, 2 and 3 binary, odd ones write, 4 gives the defaults), "use defaults" +0x14, the streams +0x24 and +0x28.
static char g_context[0x2C], g_out; static int g_mode; static bool g_defaults, g_empty; static float g_tension; static bool g_ends, g_offset; static long g_legacy, g_fixed; static int g_points, g_flags;
static float g_wroteTension; static bool g_wrote[2]; static long g_wroteSize; static Point g_wrotePoint[24];
extern "C" void __fastcall CheckName(void* self, void*, const char* name) { CHECK(self == g_context); Log(name); }
static bool Is(const char* name, const char* start) { return !strncmp(name, start, strlen(start)); }
static Point Next() { Point point; point.X = 30.0f + g_points; point.Y = 30.25f + g_points; point.Z = 30.5f + g_points; ++g_points; return point; }
struct Part { void* Table; void* Value; };
extern "C" void __fastcall LoadText(void* self, void*, const char* name, Part* part) {
    CHECK(self == g_context && g_mode == 0); void* v = part->Value;
    if (Is(name, "SplineTension")) { CHECK(!g_defaults || *(float*)v == 0); *(float*)v = g_tension; } else if (Is(name, "SplineConnectedEndPoints")) { CHECK(!g_defaults || !*(bool*)v); *(bool*)v = g_ends; } else if (Is(name, "OffsetPos")) { CHECK(!g_defaults || !*(bool*)v); *(bool*)v = g_offset; }
    else if (Is(name, "SplineUserPointsArraySize")) { CHECK(!g_defaults || *(long*)v == 0); *(long*)v = Is(name, "SplineUserPointsArraySize_BugFixed") ? g_fixed : g_legacy; } else { Point* p = (Point*)v; CHECK(!g_defaults || p->X == 0 && p->Y == 0 && p->Z == 0); *p = Next(); }
}
static void Wrote(const Point* p) { CHECK(g_points < 24); g_wrotePoint[g_points++] = *p; }
extern "C" void __fastcall SaveText(void* self, void*, const char* name, Part* part) {
    CHECK(self == g_context && g_mode == 1); void* v = part->Value;
    if (Is(name, "SplineTension")) g_wroteTension = *(float*)v; else if (Is(name, "SplineConnectedEndPoints") || Is(name, "OffsetPos")) g_wrote[g_flags++ & 1] = *(bool*)v; else if (Is(name, "SplineUserPointsArraySize_BugFixed")) g_wroteSize = *(long*)v; else Wrote((Point*)v);
}
extern "C" void __fastcall WriteFloat(void* self, void*, float value) { CHECK(self == &g_out && g_mode == 3); g_wroteTension = value; }
extern "C" void __fastcall WriteBool(void* self, void*, bool value) { CHECK(self == &g_out && g_mode == 3); g_wrote[g_flags++ & 1] = value; }
extern "C" void __fastcall WriteLong(void* self, void*, long value) { CHECK(self == &g_out && g_mode == 3); g_wroteSize = value; }
extern "C" void __fastcall WritePoint(void* self, void*, const Point* value) { CHECK(self == &g_out && g_mode == 3); Wrote(value); }
// Text: a counted object is one pointer here; a freed text loses its letters.
struct Text { const char* Chars; long Length; }; static struct { Text Head; char Letters[48]; } g_text[4]; static int g_next, g_texts; extern "C" char g_null[8] = { 0, 1, 2, 3, 4, 5, 6, 7 }; static bool g_blank;        // g_blank: the joined name is empty
static void* Write(Text** out, const char* a, const char* b) { int i = g_next++ & 3; strcpy(g_text[i].Letters, a); strcat(g_text[i].Letters, b); g_text[i].Head.Chars = g_text[i].Letters; g_text[i].Head.Length = strlen(g_text[i].Letters); *out = &g_text[i].Head; ++g_texts; return out; }
extern "C" void* __fastcall FromInt(Text** out, long number) { char text[16]; sprintf(text, "%ld", number); return Write(out, text, ""); }
extern "C" void* __fastcall MakeText(Text** self, void*, const char* text, long length) { CHECK(length == -1); return Write(self, text, ""); }
extern "C" void* __fastcall Concat(Text** out, Text* const* a, Text* const* b) { if (g_blank) { *out = 0; ++g_texts; return out; } CHECK((*a)->Length > 0 && (*b)->Length > 0); return Write(out, (*a)->Chars, (*b)->Chars); }
extern "C" void __fastcall FreeText(Text** self) { if (g_blank && !*self) { *self = (Text*)4; --g_texts; return; } CHECK((*self)->Length > 0); (*self)->Length = 0; *(char*)(*self)->Chars = 0; --g_texts; }
extern "C" void* __fastcall MakeOffsets(void* self, void*, void* spline) { CHECK(g_mades == 1 && self == g_made[0].At && spline == g_mine + 0x10); Log("make0"); return self; }
struct Words { unsigned long* First; unsigned long* Last; unsigned long* End; };
extern "C" void __fastcall ResizeWords(Words* self, void*, unsigned int count, const unsigned long* value) { CHECK(self->First == 0 && self->Last == 0 && self->End == 0 && *value == 0); self->First = (unsigned long*)malloc(count * 4); self->Last = self->End = self->First + count; Log("words"); }
extern "C" void __fastcall Serialise0(void* self, void*, void* context, void* info) { CHECK(self == At<void*>(g_mine, 0x24) && context == g_context && info == &g_info); Log("go0"); }
extern "C" void __fastcall Serialise1(void* self, void*, void* context, void* info) { CHECK(self == At<void*>(g_mine, 0x2C) && context == g_context && info == &g_info); Words& list = At<Words>(self, 0xC); if (!(g_mode & 1)) CHECK(At<void*>(self, 4) == g_mine + 0x10 && list.Last - list.First == At<Points>(g_mine, 0x10).Last - At<Points>(g_mine, 0x10).First); Log("go1"); if (g_empty) list.Last = list.First; }
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@CheckName@12")
#pragma comment(linker, "/alternatename:?TransferObjectLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableComponentGenericType@@@Z=@LoadText@16")
#pragma comment(linker, "/alternatename:?TransferObjectSaveText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableComponentGenericType@@@Z=@SaveText@16")
#pragma comment(linker, "/alternatename:?WriteFloat@CDataOutputStream@@QAEXM@Z=@WriteFloat@12")
#pragma comment(linker, "/alternatename:?WriteEBOOL@CDataOutputStream@@QAEX_N@Z=@WriteBool@12")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@WriteLong@12")
#pragma comment(linker, "/alternatename:?Write3DVector@CDataOutputStream@@QAEXABVC3DVector@@@Z=@WritePoint@12")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=@FromInt@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=@Concat@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeText@4")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_null")
#pragma comment(linker, "/alternatename:??0CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z=@MakeOffsets@12")
#pragma comment(linker, "/alternatename:?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z=@ResizeWords@16")
#pragma comment(linker, "/alternatename:?DatabaseSerialise@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@3@@Z=@Serialise0@16")
#pragma comment(linker, "/alternatename:?DatabaseSerialise@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@3@@Z=@Serialise1@16")
extern "C" void __fastcall Function(void* self, void*, void* context, const void* info);
#pragma comment(linker, "/alternatename:@Function@16=?DatabaseSerialise@CPSCSplineBase@NParticleEngine@@UAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@2@@Z")

static void Number(char* steps, int i) { if (g_blank) { strcat(steps, " "); return; } char text[40]; sprintf(text, "SplineUserPointsArray_%d ", i); strcat(steps, text); }
// Named by other functions of the object, never called here.
extern "C" void Unexpected() { printf("unexpected call\n"); exit(1); }
#pragma comment(linker, "/alternatename:??0?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAE@I@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ReadBinary@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAEXAAVCDataInputStream@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ReadBinary@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXAAVCDataInputStream@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@VC3DVector@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@VC3DVector@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@J@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@J@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@_N@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@_N@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@M@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@M@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unexpected")
class C3DVector { public: float X, Y, Z; };
namespace std { template<class T> class allocator; template<class T, class A> class vector { protected: template<class I> T* _M_allocate_and_copy(unsigned int count, I first, I last); };
template<> template<> C3DVector* vector<C3DVector, allocator<C3DVector> >::_M_allocate_and_copy<const C3DVector*>(unsigned int count, const C3DVector* first, const C3DVector* last) { C3DVector* place = count ? (C3DVector*)malloc(count * sizeof(C3DVector)) : 0; if (first != last) memcpy(place, first, (char*)last - (char*)first); return place; } }
namespace std { template<class I, class S, class T> I __fastcall uninitialized_fill_n(I first, S count, const T& value); template<> C3DVector* __fastcall uninitialized_fill_n<C3DVector*, unsigned int, C3DVector>(C3DVector*, unsigned int, const C3DVector&) { Unexpected(); return 0; } }
int main()
{
    static const long legacy[6] = { 0, -1, 1, 3, 20, 22 }; static const long fixed[4] = { 0, 1, 2, 9 };
    int used[4]; for (int turn = 0; turn < 4; used[turn++] = Used()) for (int k = 0; k < 6 * 3 * 3 * 2 * 2 * 6 * 4; ++k) {        // the turns are alike, so a block that is lost in each shows in the count
        int kind = k % 6, has0 = k / 6 % 3, has1 = k / 18 % 3, had = "\0\1\2\11"[k / 432 % 4], i; g_mode = kind == 5 ? 0 : kind; g_defaults = kind == 5; g_empty = (k / 54 & 1) != 0; g_offset = (k / 108 & 1) != 0; g_legacy = legacy[k / 216 % 6]; g_fixed = fixed[k / 1296]; g_tension = 0.5f + k; g_ends = (k & 8) != 0; g_blank = k % 11 == 0;     // has: nothing, the last holder, one of two
        bool saves = (g_mode & 1) != 0; if (saves && !has1) continue;     // writing needs the parameters
        memset(g_mine, 0x5A, sizeof g_mine); memset(g_data, 0, sizeof g_data); Hold(0, has0); Hold(1, has1); bool bare = saves && has0 == 1; if (bare) At<void*>(g_mine, 0x28) = 0;        // bare: data without a count block
        static unsigned long word[1]; At<Words>(g_data[1], 0xC).First = word; At<Words>(g_data[1], 0xC).Last = word + 1; Make(At<Points>(g_mine, 0x10), had, 1, 10); At<float>(g_mine, 0x1C) = 0.25f + k; g_mine[0x20] = (char)(k >> 4 & 1); bool ended = g_mine[0x20] != 0;
        memset(g_context, 0x11, sizeof g_context); g_context[0x14] = g_defaults; At<long>(g_context, 0x18) = g_mode; At<void*>(g_context, 0x24) = g_stream; At<void*>(g_context, 0x28) = &g_out; g_points = g_flags = g_mades = g_texts = 0;
        unsigned char* b = g_bytes; *(float*)b = g_tension; b[4] = g_ends; *(long*)(b + 5) = g_legacy; b += 9; if (g_legacy <= 0) { *(long*)b = g_fixed; b += 4; } *b++ = g_offset; int left = k % 20; Open(left, k % 7 ? 0 : 6);
        if (g_mode == 4) { g_tension = 0; g_ends = g_offset = false; g_legacy = g_fixed = 0; }
        char want[1200] = "SplineTension SplineConnectedEndPoints "; int count = saves ? had : g_legacy > 0 ? g_legacy > 20 ? 20 : g_legacy : g_fixed;
        if (!saves) strcat(want, "SplineUserPointsArraySize "); if (saves || g_legacy <= 0) { strcat(want, "SplineUserPointsArraySize_BugFixed "); for (i = 0; i < count; ++i) Number(want, i); } else for (i = 0; i < count; ++i) { strcat(want, "SplineUserPointsArray" + i); strcat(want, " "); }        // the old name loses a letter at the front for each point
        strcat(want, "OffsetPos "); bool offset = saves ? has0 != 0 : g_offset; if (offset) { if (!saves) { strcat(want, "new72 make0 "); if (has0 == 1) strcat(want, "gone0 delete0 "); strcat(want, "new12 "); } strcat(want, "go0 "); }
        if (!saves) { strcat(want, "new24 words "); if (has1 == 1) strcat(want, "gone1 delete1 "); strcat(want, "new12 "); } strcat(want, "go1 "); if (g_empty) strcat(want, !saves ? "free24 free12 " : has1 == 1 ? "gone1 delete1 " : "");
        Soil(); g_prime((void*)0x5A5A5A5A); Function(g_mine, 0, g_context, &g_info); EXPECT(want); CHECK(_heapchk() == _HEAPOK); CHECK(g_texts == 0 && At<long>(g_mine, 0xC) == 0x5A5A5A5A);
        Points& now = At<Points>(g_mine, 0x10); if (saves) { CHECK(g_wroteTension == 0.25f + k && At<float>(g_mine, 0x1C) == 0.25f + k && g_wrote[0] == ended && (g_mine[0x20] != 0) == ended && g_wrote[1] == (has0 != 0) && g_wroteSize == had && g_points == had); Points wrote = { g_wrotePoint, g_wrotePoint + had, 0 }; CHECK(Holds(wrote, had, 10) && Holds(now, had, 10)); }
        else { CHECK(At<float>(g_mine, 0x1C) == g_tension && (g_mine[0x20] != 0) == g_ends && now.Last - now.First == (count < 2 ? 2 : count)); Points read = { now.First, now.First + count, 0 }; CHECK(Holds(read, count, 30)); for (i = count; i < 2; ++i) CHECK(now.First[i].X == 0 && now.First[i].Y == 0 && now.First[i].Z == 0); if (g_mode == 2) CHECK(At<long>(g_stream, 4) == b - g_bytes && At<unsigned char*>(g_stream, 0xC) == b && g_vectors == count); }
        bool made = offset && !saves; CHECK(g_block[0].Count == (made && has0 ? has0 - 1 : has0) && At<void*>(g_mine, 0x24) == (made ? g_made[0].At : has0 ? g_data[0] : 0)); if (made) CHECK(At<Block*>(g_mine, 0x28)->Count == 1 && At<Block*>(g_mine, 0x28)->Data == g_made[0].At); else CHECK(At<void*>(g_mine, 0x28) == (has0 && !bare ? &g_block[0] : 0));
        bool drops = !saves || g_empty; CHECK(g_block[1].Count == (drops && has1 ? has1 - 1 : has1)); if (g_empty) CHECK(At<void*>(g_mine, 0x2C) == 0 && At<void*>(g_mine, 0x30) == 0); else if (saves) CHECK(At<void*>(g_mine, 0x2C) == g_data[1] && At<void*>(g_mine, 0x30) == &g_block[1]); else CHECK(At<Block*>(g_mine, 0x30)->Count == 1 && At<Block*>(g_mine, 0x30)->Data == At<void*>(g_mine, 0x2C) && At<long>(At<void*>(g_mine, 0x2C), 0) == 0x5A5A5A5A);
        if (now.First) free(now.First); if (!saves && !g_empty) free(At<Words>(At<void*>(g_mine, 0x2C), 0xC).First); for (i = 0; i < g_mades; ++i) free(g_made[i].At);
    }
    CHECK(g_behind == 0);
    CHECK(used[3] <= used[1] + 1);
    printf(g_fails ? "00b22670_TEST FAIL\n" : "00b22670_TEST PASS\n");
    return g_fails ? 1 : 0;
}
