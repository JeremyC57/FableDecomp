// Behaviour test for 0x004A2E90, CWorld::Uninitialise. It links the row's object.
// The order of the calls, with and without a camera manager; both managers are deleted once, after the quest manager has heard of the end, and their places are empty by then. The resource manager of the morphs is made when there is none, and only once.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#define CHECK(x) if (!(x)) { std::printf("004a2e90_TEST FAIL line %d\n", __LINE__); return 1; }
int main();
static unsigned int g_size;
void* __cdecl operator new(unsigned int size) { g_size = size; return std::malloc(size); }
void __cdecl operator delete(void* p) { std::free(p); }
static char g_log[32]; static int g_n; static bool g_ok; static void* g_world[32]; static long g_map[4], g_quests[4];
class CWorldMap { public: void PrepareForLoad(); };
void CWorldMap::PrepareForLoad() { g_log[g_n++] = 'M'; g_ok = g_ok && (void*)this == g_map; }
class CThingManager { public: void** Table; };
class CThing { public: static void __fastcall SetCurrentThingManager(CThingManager& manager); };
void __fastcall CThing::SetCurrentThingManager(CThingManager& manager) { g_log[g_n++] = 'S'; g_ok = g_ok && &manager == g_world[20]; }
struct Count;
template <class T> class CCountedPointer { public: T* Data; Count* Info; };
class CQuestManager { public: void OnWorldDestruction(); };
void CQuestManager::OnWorldDestruction() { g_log[g_n++] = 'Q'; g_ok = g_ok && (void*)this == g_quests; }
class CSkeletalMorphResourceManager { public: long Body[4]; CSkeletalMorphResourceManager(); void UnloadBoneConfigs(); };
CSkeletalMorphResourceManager::CSkeletalMorphResourceManager() { g_log[g_n++] = 'N'; Body[0] = 0x1234; g_ok = g_ok && g_size == 16; }
void CSkeletalMorphResourceManager::UnloadBoneConfigs() { g_log[g_n++] = 'U'; g_ok = g_ok && Body[0] == 0x1234; }
template <class T> class CTBaseSingletonNoDefaultAlloc { friend int main(); static CCountedPointer<T> PClass; };
template <class T> class CTBaseSingleton { friend int main(); static CCountedPointer<T> PClass; };
template <> CCountedPointer<CQuestManager> CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass = { (CQuestManager*)g_quests, 0 };
template <> CCountedPointer<CSkeletalMorphResourceManager> CTBaseSingleton<CSkeletalMorphResourceManager>::PClass = { 0, 0 };
class CWorld { public: virtual void v00(); virtual void Uninitialise(); };
static void** g_things[2]; static void** g_camera[2];
static void __fastcall DeleteThings(void* self, int, unsigned int flag) { g_log[g_n++] = 'T'; g_ok = g_ok && self == g_things && flag == 1 && g_world[20] == 0 && g_world[12] == (void*)(g_log[15] ? g_camera : 0); }
static void __fastcall DeleteCamera(void* self, int, unsigned int flag) { g_log[g_n++] = 'C'; g_ok = g_ok && self == g_camera && flag == 1 && g_world[12] == 0; }
int main()
{
    static void *things[1], *camera[25]; things[0] = (void*)DeleteThings; camera[24] = (void*)DeleteCamera; g_things[0] = things; g_camera[0] = camera;
    static const char* const want[3] = { "MSQTCNU", "MSQTU", "MSQTCU" };
    for (int turn = 0; turn < 3; ++turn) {
        std::memset(g_log, 0, sizeof g_log); g_n = 0; g_ok = true; g_log[15] = turn != 1;
        g_world[5] = g_map; g_world[20] = g_things; g_world[12] = turn == 1 ? 0 : g_camera;
        ((CWorld*)g_world)->CWorld::Uninitialise();
        CHECK(g_ok && std::strcmp(g_log, want[turn]) == 0 && g_world[20] == 0 && g_world[12] == 0 && g_world[5] == g_map)
        CHECK(CTBaseSingleton<CSkeletalMorphResourceManager>::PClass.Data != 0 && CTBaseSingleton<CSkeletalMorphResourceManager>::PClass.Info != 0)
    }
    std::printf("004a2e90_TEST PASS\n");
    return 0;
}
