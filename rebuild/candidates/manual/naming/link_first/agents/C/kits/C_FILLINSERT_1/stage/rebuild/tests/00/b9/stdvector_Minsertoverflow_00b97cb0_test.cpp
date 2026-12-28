// Behaviour test for 0x00B97CB0, vector<CCountedPointer<CEngineSceneGrid> >::_M_insert_overflow. It links the row's object.
// The array moves to a new block with room for twice its size, or for the copies if they are more; the old block is freed once, or not at all when there was none. With `atend` the elements behind the position are not copied.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@InsertOverflow@28=?_M_insert_overflow@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCEngineSceneGrid@@@@ABV3@ABU__false_type@2@I_N@Z")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Info { unsigned long References; void (__fastcall* Delete)(void* data); void* Data; };
struct Pointer { void* Data; Info* Count; };
struct Vector { Pointer* First; Pointer* Last; Pointer* End; };
extern "C" void __fastcall InsertOverflow(Vector* vector, int, Pointer* position, const Pointer* value, const char* tag, unsigned int count, bool atEnd);

static int g_objects[8], g_deleted[8], g_infoFrees[8], g_bad;     // somebody else holds the objects 0 to 5 once; 6 and 7 belong to the pointers of the test alone
static Info g_infos[8];
static void __fastcall DeleteObject(void* data) { for (int i = 0; i < 8; ++i) if (data == &g_objects[i]) { ++g_deleted[i]; return; } g_bad = 1; }
void operator delete(void* block) { for (int i = 0; i < 8; ++i) if (block == &g_infos[i]) { ++g_infoFrees[i]; return; } }
static void Start()
{
    g_bad = 0;
    for (int i = 0; i < 8; ++i) { Info info = { i < 6, DeleteObject, &g_objects[i] }; g_infos[i] = info; g_deleted[i] = g_infoFrees[i] = 0; }
}
static void Set(Pointer& pointer, int id) { pointer.Data = id < 0 ? 0 : &g_objects[id]; pointer.Count = id < 0 ? 0 : &g_infos[id]; if (id >= 0) ++g_infos[id].References; }
static bool Is(const Pointer& pointer, int id) { return id < 0 ? !pointer.Data && !pointer.Count : pointer.Data == &g_objects[id] && pointer.Count == &g_infos[id]; }
// The pointers have the ids given, every count is the number of its holders, and an object nobody holds any more was deleted once, with its counter. `before` are the ids that were held at the start.
static bool Right(const Pointer* pointers, const int* ids, int count, const int* before, int countBefore, int value)
{
    int held[8] = { 1, 1, 1, 1, 1, 1, 0, 0 }, had[8] = { 0 };
    for (int i = 0; i < countBefore; ++i) if (before[i] >= 0) had[before[i]] = 1;
    if (value >= 0) { ++held[value]; had[value] = 1; }
    for (int i = 0; i < count; ++i) { if (!Is(pointers[i], ids[i])) return false; if (ids[i] >= 0) ++held[ids[i]]; }
    for (int i = 0; i < 8; ++i) {
        int gone = had[i] && !held[i];
        if (g_deleted[i] != gone || g_infoFrees[i] != gone || (!gone && g_infos[i].References != (unsigned long)held[i])) return false;
    }
    return !g_bad;
}
static bool Raw(const void* memory, int count) { for (int i = 0; i < count; ++i) if (static_cast<const unsigned char*>(memory)[i] != 0xCD) return false; return true; }

#include <malloc.h>
static Pointer g_block[10];
static int g_blockFrees;
extern "C" void __cdecl free(void* block) { if (block == g_block) ++g_blockFrees; }
int main()
{
    static const int start[5] = { 6, 0, -1, 1, 7 };
    for (int size = 0; size <= 5; ++size) for (int at = 0; at <= size; ++at) for (int count = 1; count <= 6; ++count) for (int end = 0; end < 2; ++end) {
        Pointer value; int ids[11]; char tag = 0;
        Start(); g_blockFrees = 0; std::memset(g_block, 0xCD, sizeof g_block); Set(value, 3);
        for (int i = 0; i < size; ++i) Set(g_block[i], start[i]);
        int total = end ? at + count : size + count, length = size + (size > count ? size : count);
        for (int i = 0; i < total; ++i) ids[i] = i < at ? start[i] : i < at + count ? 3 : start[i - count];
        Pointer* block = size ? g_block : 0;
        Vector vector = { block, block + size, block + size };
        InsertOverflow(&vector, 0, block + at, &value, &tag, count, end != 0);
        if (vector.First == g_block || g_blockFrees != (size != 0) || vector.Last - vector.First != total || vector.End - vector.First != length) { std::printf("00b97cb0_TEST FAIL line %d\n", __LINE__); return 1; }
        if (_msize(vector.First) < length * sizeof(Pointer) || !Right(vector.First, ids, total, start, size, 3)) { std::printf("00b97cb0_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00b97cb0_TEST PASS\n");
    return 0;
}
