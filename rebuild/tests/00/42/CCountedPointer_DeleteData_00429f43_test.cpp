// Behaviour test of 0x00429F43, run on the object of the row: the action is ended, then its memory is given back; nothing happens without one
#define ROW "00429f43"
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
namespace NUISystem { class CAction; }
template <class> class CCountedPointer;
namespace NUISystem { class CAction { public: ~CAction();  friend int __cdecl ::main(); }; }
template<> class CCountedPointer<NUISystem::CAction> { public: static void __fastcall DeleteData(void * a0);  friend int __cdecl ::main(); };
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
NUISystem::CAction::~CAction() { Did('x', (long)this); }
int main()
{
    long action[4]; CCountedPointer<NUISystem::CAction>::DeleteData(action); WAS 'x', (long)action); WAS 'd', (long)action); END; CCountedPointer<NUISystem::CAction>::DeleteData(0); END;
    if (g_bad) { printf("00429f43 FAIL\n"); return 1; }
    printf("PASS_00429f43\n");
    return 0;
}
