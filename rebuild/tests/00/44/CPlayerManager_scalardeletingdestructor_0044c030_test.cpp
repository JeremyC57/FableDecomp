// Behaviour test of 0x0044C030, run on the object of the row: the destructor, then the memory only when the flag asks for it
#define ROW "0044c030"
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
class CPlayerManager;
class CCharString;
class CBaseClassNonCopyable;
class CPlayerManager { public: virtual ~CPlayerManager(); private: void DestroyPlayers();  public: CPlayerManager() { } friend int __cdecl ::main(); };
class CCharString { public: ~CCharString();  friend int __cdecl ::main(); };
class CBaseClassNonCopyable { protected: virtual ~CBaseClassNonCopyable();  friend int __cdecl ::main(); };
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
CCharString::~CCharString() { Did('s', (long)this); }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { Did('b', (long)this); }
void CPlayerManager::DestroyPlayers() { Did('p', (long)this); }
int main()
{
    static long memory[0x400]; CPlayerManager* p;
    for (int i = 0; i < 2; ++i) {
        memset(memory, 0, sizeof memory); p = new (memory) CPlayerManager;
        long names = (long)malloc(8); memory[0x20 / 4] = names; memory[0x24 / 4] = names + 8;
        if (i) delete p; else p->~CPlayerManager();
        WAS 'p', (long)memory); WAS 's', names); WAS 's', names + 4); WAS 'b', (long)memory); if (i) WAS 'd', (long)memory); END;
    }
    if (g_bad) { printf("0044c030 FAIL\n"); return 1; }
    printf("CLandscapeBackgroundPatch_0044c030_TEST PASS\n");
    return 0;
}
