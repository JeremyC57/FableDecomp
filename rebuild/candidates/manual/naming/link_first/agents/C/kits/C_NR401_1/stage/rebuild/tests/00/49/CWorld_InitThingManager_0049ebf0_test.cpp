// Behaviour test for 0x0049EBF0, CWorld::InitThingManager. It links the row's object.
// A thing manager of 0xE8 bytes is made with the parts of the world and the three sizes; the old one is destroyed once, then the new one becomes the current one.
#include <cstdio>
#include <cstdlib>

#define CHECK(x) if (!(x)) { std::printf("0049ebf0_TEST FAIL line %d\n", __LINE__); return 1; }
int main();
static unsigned int g_size;
void* __cdecl operator new(unsigned int size) { g_size = size; return std::malloc(size); }
void __cdecl operator delete(void* p) { std::free(p); }
class CMainGameComponent { public: char Before[0x1613c]; unsigned long WorldSeed; };
class CGameDefinitionManager { long x; }; class CPlayerManager { long x; }; class CNavigatorManager { long x; };
class CWorld;
static char g_log[16]; static int g_n; static const void* g_seen[6]; static unsigned long g_sizes[3]; static void *g_made, *g_gone, *g_current;
class CThingManager { public:
    CThingManager(const CMainGameComponent&, const CGameDefinitionManager&, CWorld&, CPlayerManager&, CNavigatorManager&, unsigned long*, unsigned long, unsigned long, unsigned long);
    virtual ~CThingManager();
    char Body[0xe4];
};
CThingManager::CThingManager(const CMainGameComponent& a, const CGameDefinitionManager& b, CWorld& c, CPlayerManager& d, CNavigatorManager& e, unsigned long* seed, unsigned long x, unsigned long y, unsigned long z)
{ g_log[g_n++] = 'N'; g_made = this; g_seen[0] = &a; g_seen[1] = &b; g_seen[2] = &c; g_seen[3] = &d; g_seen[4] = &e; g_seen[5] = seed; g_sizes[0] = x; g_sizes[1] = y; g_sizes[2] = z; }
CThingManager::~CThingManager() { g_log[g_n++] = 'D'; g_gone = this; }
class CThing { public: static void __fastcall SetCurrentThingManager(CThingManager& manager); };
void __fastcall CThing::SetCurrentThingManager(CThingManager& manager) { g_log[g_n++] = 'S'; g_current = &manager; }
class CWorld { friend int main(); protected: bool InitThingManager(); };
int main()
{
    static CMainGameComponent component; static CGameDefinitionManager definitions; static CPlayerManager players; static CNavigatorManager navigation; static void* world[32];
    world[2] = &component; world[3] = &players; world[4] = &definitions; world[18] = &navigation;
    void* old = 0;
    for (int turn = 0; turn < 3; ++turn) {
        g_n = 0; g_size = 0; g_gone = 0;
        CHECK(((CWorld*)world)->InitThingManager())
        g_log[g_n] = 0;
        CHECK(g_log[0] == 'N' && (turn == 0 ? g_log[1] == 'S' && g_n == 2 : g_log[1] == 'D' && g_log[2] == 'S' && g_n == 3))
        CHECK(g_size == 0xe8 && world[20] == g_made && g_current == g_made && g_gone == old)
        CHECK(g_seen[0] == &component && g_seen[1] == &definitions && g_seen[2] == world && g_seen[3] == &players && g_seen[4] == &navigation && g_seen[5] == &component.WorldSeed)
        CHECK(g_sizes[0] == 0x100000 && g_sizes[1] == 0x1000 && g_sizes[2] == 0x800)
        old = world[20];
    }
    std::printf("0049ebf0_TEST PASS\n");
    return 0;
}
