// Behaviour test for 0x00850410 CPhysicsForceModelBase, the constructor: runs the row's own function from the row's object. Every field, the three collision point objects with their numbers and in their order, the class table with its two own functions and six pure ones.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
class CGameCameraManager;
// The classes as far as the names go; the row's object has the constructor and the class table
namespace NCameraModes {
class CBase; class CPhysicsState;
class CPhysicsCollisionPointsObject { public: CPhysicsCollisionPointsObject(long scanDensity, float startTheta, float deltaTheta, long red, long green, long blue); };
class CPhysicsForceModelBase { public: CPhysicsForceModelBase(CBase& owner, const CGameCameraManager& camera, CPhysicsState& state); virtual void FrameUpdate(); virtual void Reset(); };
}
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
extern "C" void __cdecl Trap() { std::printf("unexpected call\n"); std::exit(1); }                       // every function of a class table that this test must not reach
static int g_blocks;
void* __cdecl operator new(unsigned int size) { ++g_blocks; return std::malloc(size); }
void __cdecl operator delete(void* block) { if (block) { --g_blocks; std::free(block); } }
typedef void* (__fastcall* TDelete)(void* self, int, unsigned int flags);                             // slot 0 of a class table
static const void* g_at; static char g_log[80][100]; static int g_lines;
static void Log(const char* what, long a = 0, long b = 0) { if (g_lines == 80) Trap(); _snprintf(g_log[g_lines++], 99, what, a, b); }
static bool Logged(int at, const char* what) { return at < g_lines && !std::strcmp(g_log[at], what); }
static float g_start[4], g_delta[4];
NCameraModes::CPhysicsCollisionPointsObject::CPhysicsCollisionPointsObject(long scanDensity, float startTheta, float deltaTheta, long red, long green, long blue)
{
    if (g_lines > 6) Trap(); g_start[g_lines / 2] = startTheta; g_delta[g_lines / 2] = deltaTheta; Log("object at +%lx, density %ld", (long)((char*)this - (char*)g_at), scanDensity); Log("colour %06lx", red << 16 | green << 8 | blue);
}
void NCameraModes::CPhysicsForceModelBase::FrameUpdate() { CHECK((void*)this == g_at); Log("FrameUpdate"); }
void NCameraModes::CPhysicsForceModelBase::Reset() { CHECK((void*)this == g_at); Log("Reset"); }
extern "C" int __cdecl _purecall() { Trap(); return 0; }
int main()
{
    unsigned long raw[0xb0 / 4]; std::memset(raw, 0xee, sizeof(raw)); g_at = raw; int owner, camera, state;
    void* back = new ((void*)raw) NCameraModes::CPhysicsForceModelBase(*(NCameraModes::CBase*)&owner, *(const CGameCameraManager*)&camera, *(NCameraModes::CPhysicsState*)&state);
    CHECK(back == raw && raw[1] == (unsigned long)&state && g_lines == 6);
    CHECK(Logged(0, "object at +8, density 10") && Logged(1, "colour ff0000") && g_start[0] == 0.0f && g_delta[0] == 0.05f);
    CHECK(Logged(2, "object at +2c, density 20") && Logged(3, "colour ffb43c") && g_start[1] == 0.25f && g_delta[1] == 0.26f);
    CHECK(Logged(4, "object at +50, density 10") && Logged(5, "colour 0000ff") && g_start[2] == 0.25f && g_delta[2] == 0.05f);
    for (int i = 0x08 / 4; i < 0x74 / 4; ++i) CHECK(raw[i] == 0xeeeeeeee);                               // the objects write themselves
    for (int j = 0x74 / 4; j < 0x98 / 4; ++j) CHECK(raw[j] == 0);                                        // three vectors
    CHECK(*(float*)&raw[0x98 / 4] == 1.0f && raw[0x9c / 4] == 0xffffffff && raw[0xa0 / 4] == 0xeeeeee00 && raw[0xa4 / 4] == (unsigned long)&owner && raw[0xa8 / 4] == (unsigned long)&camera && raw[0xac / 4] == 0xeeeeeeee);
    typedef void (__fastcall* TCall)(void* self); void** table = (void**)raw[0]; g_lines = 0; ((TCall)table[0])(raw); ((TCall)table[1])(raw); CHECK(g_lines == 2 && Logged(0, "FrameUpdate") && Logged(1, "Reset"));
    for (int k = 2; k < 8; ++k) CHECK(table[k] == (void*)_purecall);
    std::printf(g_failed ? "00850410_TEST FAIL\n" : "00850410_TEST PASS\n");
    return g_failed != 0;
}
