// Behaviour test for 0x00B22B40: CPSCSplineBase::ReadBinary(stream) -- count and points of the spline, then the offsets and the parameters behind a flag each
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <malloc.h>
// The blocks of the heap that are in use, and a heap that is not clean where new blocks come from.
static int Used() { _HEAPINFO at; at._pentry = 0; int n = 0; while (_heapwalk(&at) == _HEAPOK) n += at._useflag == _USEDENTRY; return n; }
static void Soil() { void* place[24]; int i; for (i = 0; i < 24; ++i) place[i] = memset(malloc(12 + i * 12), 0x5A, 12 + i * 12); for (i = 0; i < 24; ++i) free(place[i]); }
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Point { float X, Y, Z; }; struct Points { Point* First; Point* Last; Point* End; };
struct Spline { Points Control; float Tension; bool Connected; char Rest[3]; };
static void Make(Points& points, int count, int room, float value) { points.First = count + room ? (Point*)malloc((count + room) * sizeof(Point)) : 0; points.Last = points.First + count; points.End = points.Last + room; for (int i = 0; i < count; ++i) { points.First[i].X = value + i; points.First[i].Y = value + i + 0.25f; points.First[i].Z = value + i + 0.5f; } }
static bool Holds(const Points& points, int count, float value) { if (points.Last - points.First != count) return false; for (int i = 0; i < count; ++i) if (points.First[i].X != value + i || points.First[i].Y != value + i + 0.25f || points.First[i].Z != value + i + 0.5f) return false; return true; }
// The object: spline at +0x10, counted pointers to the random offsets (+0x24) and to the position parameters (+0x2C).
#include <new>
static void* g_new[4]; static int g_news; void* __cdecl operator new(size_t size) { CHECK(size == 0x48 || size == 0x18 || size == 0xC); Log(size == 0x48 ? "new48" : size == 0x18 ? "new18" : "new12"); return g_new[g_news++] = memset(malloc(size), 0x5A, size); }
struct Block { long Count; void* Delete; void* Data; }; static Block g_block[2]; static char g_mine[0x34], g_other[0x34]; static char g_data[2][0x48], g_from[2][0x48];
void __cdecl operator delete(void* block) { CHECK(block == &g_block[0] || block == &g_block[1]); Log(block == &g_block[0] ? "delete0" : "delete1"); }
static void __fastcall DeleteData(void* data) { CHECK(data == g_data[0] || data == g_data[1]); Log(data == g_data[0] ? "gone0" : "gone1"); }
// vector<C3DVector>(count): count points with 0 in them.
extern "C" Points* __fastcall MakePoints(Points* self, void*, unsigned int count) { self->First = count ? (Point*)malloc(count * sizeof(Point)) : 0; self->Last = self->End = self->First + count; if (count) memset(self->First, 0, count * sizeof(Point)); return self; }
#pragma comment(linker, "/alternatename:??0?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAE@I@Z=@MakePoints@12")
// A new count block: one holder and the object.
static bool Counted(int offset, bool there) { Block* block = At<Block*>(g_mine, offset + 4); return there ? block && block->Count == 1 && block->Delete && block->Data == At<void*>(g_mine, offset) : block == 0; }
static void Hold(int which, long holders) { g_block[which].Count = holders; g_block[which].Delete = (void*)DeleteData; g_block[which].Data = g_data[which]; At<void*>(g_mine, 0x24 + which * 8) = holders ? g_data[which] : 0; At<void*>(g_mine, 0x28 + which * 8) = holders ? &g_block[which] : 0; }
extern "C" void* __fastcall MakeOffsets(void* self, void*, void* spline) { CHECK(self == g_new[g_news - 1] && spline == g_mine + 0x10); Log("make0"); return self; }
#pragma comment(linker, "/alternatename:??0CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z=@MakeOffsets@12")
// The stream: position +4, current source +0xC, bytes left in the chunk +0x14. What does not fit into the chunk goes through the other reader.
static unsigned char g_bytes[256]; static char g_stream[0x18]; static int g_over; static int g_vectors; static long g_start; static jmp_buf g_stop; static bool g_stops;
extern "C" void __fastcall ReadOver(void* self, void*, unsigned char* to, long size) { CHECK(self == g_stream && At<long>(g_stream, 0x14) < size); memcpy(to, g_bytes + (At<long>(g_stream, 4) - g_start), size); At<long>(g_stream, 4) += size; At<unsigned char*>(g_stream, 0xC) = g_bytes + (At<long>(g_stream, 4) - g_start); At<long>(g_stream, 0x14) = g_over; }
extern "C" Point* __fastcall Read3D(void* self, void*, Point* out) { if (g_stops) longjmp(g_stop, 1); CHECK(self == g_stream); out->X = 30.0f + g_vectors; out->Y = 30.25f + g_vectors; out->Z = 30.5f + g_vectors; ++g_vectors; return out; }
static void Open(int left, int next, long start = 0) { At<long>(g_stream, 4) = g_start = start; At<long>(g_stream, 8) = 0x100; At<unsigned char*>(g_stream, 0xC) = g_bytes; At<long>(g_stream, 0x14) = left; g_over = next; g_vectors = 0; }
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@ReadOver@16")
#pragma comment(linker, "/alternatename:?Read3DVector@CDataInputStream@@QAE?AVC3DVector@@XZ=@Read3D@12")
struct Words { unsigned long* First; unsigned long* Last; unsigned long* End; };
extern "C" void __fastcall ResizeWords(Words* self, void*, unsigned int count, const unsigned long* value) { CHECK(self->First == 0 && self->Last == 0 && self->End == 0 && *value == 0); static unsigned long store[24]; self->First = store; self->Last = self->End = store + count; Log("words"); }
#pragma comment(linker, "/alternatename:?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z=@ResizeWords@16")
extern "C" void __fastcall ReadOffsets(void* self, void*, void* in) { CHECK(self == g_new[0] && self == At<void*>(g_mine, 0x24) && in == g_stream); Log("read0"); }
extern "C" void __fastcall ReadParams(void* self, void*, void* in) { CHECK(self == g_new[g_news - 2] && self == At<void*>(g_mine, 0x2C) && in == g_stream && At<void*>(self, 4) == g_mine + 0x10 && At<Words>(self, 0xC).Last - At<Words>(self, 0xC).First == At<Points>(g_mine, 0x10).Last - At<Points>(g_mine, 0x10).First); Log("read1"); }
#pragma comment(linker, "/alternatename:?ReadBinary@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXAAVCDataInputStream@@@Z=@ReadOffsets@12")
#pragma comment(linker, "/alternatename:?ReadBinary@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAEXAAVCDataInputStream@@@Z=@ReadParams@12")
extern "C" void __fastcall Function(void* self, void*, void* in);
#pragma comment(linker, "/alternatename:@Function@12=?ReadBinary@CPSCSplineBase@NParticleEngine@@UAEXAAVCDataInputStream@@@Z")

class C3DVector { public: float X, Y, Z; };
namespace std { template<class T> class allocator; template<class T, class A> class vector { protected: template<class I> T* _M_allocate_and_copy(unsigned int count, I first, I last); };
template<> template<> C3DVector* vector<C3DVector, allocator<C3DVector> >::_M_allocate_and_copy<const C3DVector*>(unsigned int count, const C3DVector* first, const C3DVector* last) { C3DVector* place = count ? (C3DVector*)malloc(count * sizeof(C3DVector)) : 0; if (first != last) memcpy(place, first, (char*)last - (char*)first); return place; } }
extern "C" void Unexpected() { printf("unexpected call\n"); exit(1); }
#pragma comment(linker, "/alternatename:?TransferObjectLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableComponentGenericType@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferObjectSaveText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableComponentGenericType@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DatabaseSerialise@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@3@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?DatabaseSerialise@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@3@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@VC3DVector@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@VC3DVector@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Write3DVector@CDataOutputStream@@QAEXABVC3DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@M@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@M@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@_N@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@J@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@_N@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@J@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteEBOOL@CDataOutputStream@@QAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteFloat@CDataOutputStream@@QAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=_Unexpected")
namespace std { template<class I, class S, class T> I __fastcall uninitialized_fill_n(I first, S count, const T& value); template<> C3DVector* __fastcall uninitialized_fill_n<C3DVector*, unsigned int, C3DVector>(C3DVector*, unsigned int, const C3DVector&) { Unexpected(); return 0; } }
int main()
{
    int used[4]; for (int turn = 0; turn < 4; used[turn++] = Used()) for (int k = 0; k < 3 * 3 * 4 * 3 * 8; ++k) {        // the turns are alike, so a block that is lost in each shows in the count
        int has0 = k % 3, has1 = k / 3 % 3, count = k / 36 % 3 * 5, left = k / 108; bool flag0 = (k / 9 & 1) != 0, flag1 = (k / 18 & 1) != 0; g_news = 0; Open(left, k & 1 ? 0 : 9);      // has: nothing, the last holder, one of two
        memset(g_bytes, 0xEE, sizeof g_bytes); *(long*)g_bytes = count; g_bytes[4] = flag0 ? 3 : 0; g_bytes[5] = flag1; memset(g_mine, 0x5A, sizeof g_mine); Hold(0, has0); Hold(1, has1); Make(At<Points>(g_mine, 0x10), 1, 0, 10);
        char want[300] = ""; if (has0 == 1) strcat(want, "gone0 delete0 "); if (flag0) strcat(want, "new48 make0 new12 read0 "); if (has1 == 1) strcat(want, "gone1 delete1 "); if (flag1) strcat(want, "new18 words new12 read1 ");
        Function(g_mine, 0, g_stream); EXPECT(want); CHECK(g_vectors == count && Holds(At<Points>(g_mine, 0x10), count, 30) && At<long>(g_stream, 4) == 6 && At<unsigned char*>(g_stream, 0xC) == g_bytes + 6); CHECK(At<long>(g_mine, 0xC) == 0x5A5A5A5A && At<long>(g_mine, 0x1C) == 0x5A5A5A5A && At<long>(g_mine, 0x20) == 0x5A5A5A5A);
        CHECK((At<void*>(g_mine, 0x24) != 0) == flag0 && Counted(0x24, flag0) && g_block[0].Count == (has0 ? has0 - 1 : 0) && (At<void*>(g_mine, 0x2C) != 0) == flag1 && Counted(0x2C, flag1) && g_block[1].Count == (has1 ? has1 - 1 : 0));
        if (left == 7) CHECK(At<long>(g_stream, 0x14) == 1); free(At<void*>(g_mine, 0x10)); while (g_news) free(g_new[--g_news]);
    } CHECK(used[3] <= used[1] + 1);
    {
    }
    // A position above 0x7FFFFFFF is not read: the count, the first flag, the second flag. What is not read keeps what was there, so the flags are 0.
    static const int sizes[4] = { 4, 1, 1, 1 };        // the last one: all three fit, up to the last position
    g_stops = true;
    for (int part = 0, before = 0; part < 4; before += sizes[part++]) for (int spare = 0; spare < sizes[part]; ++spare) {
        memset(g_bytes, 0, sizeof g_bytes); memset(g_mine, 0, sizeof g_mine); long start = 0x7FFFFFFF - before - spare; Open(0, 0, start); if (!setjmp(g_stop)) Function(g_mine, 0, g_stream);
        CHECK(At<long>(g_stream, 4) == start + before && At<unsigned char*>(g_stream, 0xC) == g_bytes + before); g_log[0] = 0;
    }
    printf(g_fails ? "00b22b40_TEST FAIL\n" : "00b22b40_TEST PASS\n");
    return g_fails ? 1 : 0;
}
