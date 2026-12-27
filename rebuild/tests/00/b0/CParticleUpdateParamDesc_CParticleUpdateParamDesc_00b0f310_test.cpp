// Behaviour test for 0x00B0F310 CParticleUpdateParamDesc<unsigned long, unsigned long>, the constructor with callback and index: runs the row's own function from the row's object. Every field, the class table, and its deleting destructor with four values of the flag.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "engine/CBaseClass.h"
// The class as far as the name of its constructor goes; the row's object has the function
namespace NParticleEngine {
template <class K, class V> class CParticleUpdateParamCallback;
template <class K, class V> class CParticleUpdateParamDesc { public: CParticleUpdateParamDesc(CParticleUpdateParamCallback<K, V>* callback, V index); };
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
static int g_made, g_ended;
CBaseClass::CBaseClass() { const unsigned long* raw = (const unsigned long*)this; CHECK((void*)this == g_at && raw[1] == 0xeeeeeeee && raw[2] == 0xeeeeeeee); ++g_made; }      // first of all
CBaseClass::~CBaseClass() { CHECK((void*)this == g_at); ++g_ended; }
int main()
{
    typedef NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> Desc; typedef NParticleEngine::CParticleUpdateParamCallback<unsigned long, unsigned long> Callback; int some = 0;
    for (unsigned int flags = 0; flags < 4; ++flags) {
        unsigned long* raw = (unsigned long*)::operator new(16); std::memset(raw, 0xee, 16); g_at = raw; g_made = g_ended = 0;
        Callback* callback = (flags & 2) ? 0 : (Callback*)&some; void* back = new ((void*)raw) Desc(callback, 0x12345670 + flags);
        CHECK(back == raw && g_made == 1 && g_ended == 0 && raw[0] && raw[0] != 0xeeeeeeee && raw[1] == (unsigned long)callback && raw[2] == 0x12345670 + flags && raw[3] == 0xeeeeeeee);    // 12 bytes
        back = ((TDelete)(*(void***)raw)[0])(raw, 0, flags);
        CHECK(back == raw && g_ended == 1 && g_blocks == ((flags & 1) ? 0 : 1)); if (!(flags & 1)) ::operator delete(raw);
    }
    std::printf(g_failed ? "00b0f310_TEST FAIL\n" : "00b0f310_TEST PASS\n");
    return g_failed != 0;
}
