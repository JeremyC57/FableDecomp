// Behaviour test of 0x0052B5E0, run on the object of the row: every script record goes over with its name, its own copy of the saved data, the size and the flag; the end comes back
#define ROW "0052b5e0"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
namespace NThingManager { class CEntityRuntimePersistence; }
namespace std { struct random_access_iterator_tag; }
class CCharString;
namespace NThingManager { class CEntityRuntimePersistence { public: class CEntityScriptInfo;  friend int __cdecl ::main(); }; }
class CCharString { public: CCharString const & operator=(CCharString const & a0);  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1, class A2> NThingManager::CEntityRuntimePersistence::CEntityScriptInfo * __fastcall __copy(NThingManager::CEntityRuntimePersistence::CEntityScriptInfo const * a0, NThingManager::CEntityRuntimePersistence::CEntityScriptInfo const * a1, NThingManager::CEntityRuntimePersistence::CEntityScriptInfo * a2, std::random_access_iterator_tag const & a3, int * a4); }
CCharString const & CCharString::operator=(CCharString const & a0) { Did('=', (long)this, (long)&a0); *(long*)this = *(const long*)&a0; return *this; }
int main()
{
    typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo E; const std::random_access_iterator_tag& tag = *(std::random_access_iterator_tag*)0; long to[2][6]; char data[4] = { 1, 2, 3, 4 }; memset(to, 0, sizeof to); to[0][5] = to[1][5] = 0x55555555;
    long from[2][6] = { { 11, (long)data, (long)data + 3, (long)data + 4, 77, 0x01 }, { 12, 0, 0, 0, 78, 0x00 } };
    CHECK(((void*)std::__copy<const E*, E*, int>((const E*)from, (const E*)from, (E*)to, tag, 0) == to)); END;
    CHECK(((void*)std::__copy<const E*, E*, int>((const E*)from, (const E*)(from + 2), (E*)to, tag, 0) == to + 2)); WAS '=', (long)to[0], (long)from[0]); WAS '=', (long)to[1], (long)from[1]); END;
    CHECK(to[0][0] == 11 && to[0][2] - to[0][1] == 3 && to[0][1] != (long)data && !memcmp((void*)to[0][1], data, 3) && to[0][4] == 77 && to[0][5] == 0x55555501); CHECK(to[1][0] == 12 && to[1][1] == to[1][2] && to[1][4] == 78 && to[1][5] == 0x55555500);
    if (g_bad) { printf("0052b5e0 FAIL\n"); return 1; }
    printf("0052b5e0_TEST PASS\n");
    return 0;
}
