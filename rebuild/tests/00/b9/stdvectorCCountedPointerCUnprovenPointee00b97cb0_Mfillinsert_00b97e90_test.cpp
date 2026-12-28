// Behaviour test for 0x00B97E90, vector<CCountedPointer<CEngineSceneGrid> >::_M_fill_insert. It links the row's object.
// Every size up to five, every position, up to four copies, with room for none to four: the sequence is right, no reference is lost or left over, and the block changes only where the room is too small. The value may stand in the array itself.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@FillInsert@20=?_M_fill_insert@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@QAEXPAV?$CCountedPointer@VCEngineSceneGrid@@@@IABV3@@Z")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Info { unsigned long References; void (__fastcall* Delete)(void* data); void* Data; };
struct Pointer { void* Data; Info* Count; };
struct Vector { Pointer* First; Pointer* Last; Pointer* End; };
extern "C" void __fastcall FillInsert(Vector* vector, int, Pointer* position, unsigned int count, const Pointer* value);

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
    for (int size = 0; size <= 5; ++size) for (int room = 0; room <= 4; ++room) for (int at = 0; at <= size; ++at) for (int count = 0; count <= 4; ++count) for (int v = -2; v < size; ++v) {
        Pointer value; int ids[9], held = v == -2 ? 3 : -1, id = v < 0 ? held : start[v];     // v: an object of its own, an empty pointer, or the element v
        Start(); g_blockFrees = 0; std::memset(g_block, 0xCD, sizeof g_block); Set(value, held);
        for (int i = 0; i < size; ++i) Set(g_block[i], start[i]);
        for (int i = 0; i < size + count; ++i) ids[i] = i < at ? start[i] : i < at + count ? id : start[i - count];
        Vector vector = { g_block, g_block + size, g_block + size + room };
        FillInsert(&vector, 0, g_block + at, count, v < 0 ? &value : g_block + v);
        bool grows = count > room;
        if ((vector.First != g_block) != grows || g_blockFrees != grows || vector.Last - vector.First != size + count) { std::printf("00b97e90_TEST FAIL line %d\n", __LINE__); return 1; }
        if (vector.End - vector.First != (grows ? size + (size > count ? size : count) : size + room)) { std::printf("00b97e90_TEST FAIL line %d\n", __LINE__); return 1; }
        if (!Right(vector.First, ids, size + count, start, size, held)) { std::printf("00b97e90_TEST FAIL line %d\n", __LINE__); return 1; }
        if (!grows && !Raw(g_block + size + count, (10 - size - count) * sizeof(Pointer))) { std::printf("00b97e90_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00b97e90_TEST PASS\n");
    return 0;
}
