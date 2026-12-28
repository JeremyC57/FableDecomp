// Behaviour test for 0x00B95FA0, std::__uninitialized_fill_n of counted pointers. It links the row's object.
// n pointers in raw memory get the value and count as its holders; the value stays as it is, the memory behind them is not touched, the end is returned.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@FillN@16=??$__uninitialized_fill_n@PAV?$CCountedPointer@VCEngineSceneGrid@@@@IV1@@std@@YIPAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@IABV1@ABU__false_type@0@@Z")

struct Info { unsigned long References; void (__fastcall* Delete)(void* data); void* Data; };
struct Pointer { void* Data; Info* Count; };
extern "C" Pointer* __fastcall FillN(Pointer* first, unsigned int n, const Pointer* value, const char* tag);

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
    static const int values[4] = { -1, 0, 3, 7 };
    for (int v = 0; v < 4; ++v) for (unsigned int n = 0; n <= 5; ++n) {
        Pointer memory[7], value; int ids[5]; char tag = 0;
        Start(); std::memset(memory, 0xCD, sizeof memory); Set(value, values[v]);
        for (int i = 0; i < 5; ++i) ids[i] = values[v];
        if (FillN(memory + 1, n, &value, &tag) != memory + 1 + n) { std::printf("00b95fa0_TEST FAIL line %d\n", __LINE__); return 1; }
        if (!Is(value, values[v]) || !Right(memory + 1, ids, n, 0, 0, values[v])) { std::printf("00b95fa0_TEST FAIL line %d\n", __LINE__); return 1; }
        if (!Raw(memory, sizeof(Pointer)) || !Raw(memory + 1 + n, (6 - n) * sizeof(Pointer))) { std::printf("00b95fa0_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00b95fa0_TEST PASS\n");
    return 0;
}
