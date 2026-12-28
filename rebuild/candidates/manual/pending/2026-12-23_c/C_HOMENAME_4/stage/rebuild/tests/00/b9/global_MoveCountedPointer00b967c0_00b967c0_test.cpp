// Behaviour test for 0x00B967C0, std::__copy of counted pointers. It links the row's object.
// Every range of six pointers is copied over three others, and down over itself as erase does it. The pointers there let go of what they held (the object is deleted
// with its counter when nobody else holds it), no other pointer changes, and the end is returned. An equal counter is left alone.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Copy@20=??$__copy@PAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z")

struct Info { unsigned long References; void (__fastcall* Delete)(void* data); void* Data; };
struct Pointer { void* Data; Info* Count; };
extern "C" Pointer* __fastcall Copy(const Pointer* first, const Pointer* last, Pointer* result, const char* tag, int* distance);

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
int main()
{
    static const int start[10] = { 6, 0, -1, 1, 3, 3, 7, 2, -1, 3 };       // the source, then the place that is written
    for (int first = 0; first <= 6; ++first) for (int last = first; last <= 6; ++last) for (int to = 0; to <= 6; ++to) {
        int count = last - first; if ((to > first && to < last) || to + count > 10) continue;       // forward copy: the result may not lie inside the range
        Pointer pointers[10]; int ids[10]; char tag = 0;
        Start();
        for (int i = 0; i < 10; ++i) { Set(pointers[i], start[i]); ids[i] = start[i]; }
        for (int i = 0; i < count; ++i) ids[to + i] = ids[first + i];
        if (Copy(pointers + first, pointers + last, pointers + to, &tag, 0) != pointers + to + count) { std::printf("00b967c0_TEST FAIL line %d\n", __LINE__); return 1; }
        if (!Right(pointers, ids, 10, start, 10, -1)) { std::printf("00b967c0_TEST FAIL line %d: %d %d %d\n", __LINE__, first, last, to); return 1; }
    }
    std::printf("00b967c0_TEST PASS\n");
    return 0;
}
