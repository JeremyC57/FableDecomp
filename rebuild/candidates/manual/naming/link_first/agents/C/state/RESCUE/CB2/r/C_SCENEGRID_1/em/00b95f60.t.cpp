// Behaviour test for 0x00B95F60, std::__uninitialized_copy of counted pointers. It links the row's object.
// The range is copied into raw memory; it stays as it is, each object has one holder more; the memory behind the copy is not touched; the end is returned.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Copy@16=??$__uninitialized_copy@PAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@@std@@YIPAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@00ABU__false_type@0@@Z")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Info { unsigned long References; void (__fastcall* Delete)(void* data); void* Data; };
struct Pointer { void* Data; Info* Count; };
extern "C" Pointer* __fastcall Copy(const Pointer* first, const Pointer* last, Pointer* result, const char* tag);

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
    static const int start[6] = { 6, 0, -1, 0, 7, 3 };
    for (int first = 0; first <= 6; ++first) for (int last = first; last <= 6; ++last) {
        Pointer both[13]; int ids[12]; char tag = 0;       // the source, then the memory for the copy
        Start(); std::memset(both, 0xCD, sizeof both);
        for (int i = 0; i < 6; ++i) { Set(both[i], start[i]); ids[i] = start[i]; }
        int count = last - first;
        for (int i = 0; i < count; ++i) ids[6 + i] = start[first + i];
        if (Copy(both + first, both + last, both + 6, &tag) != both + 6 + count) { std::printf("00b95f60_TEST FAIL line %d\n", __LINE__); return 1; }
        if (!Right(both, ids, 6 + count, start, 6, -1) || !Raw(both + 6 + count, (7 - count) * sizeof(Pointer))) { std::printf("00b95f60_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00b95f60_TEST PASS\n");
    return 0;
}
