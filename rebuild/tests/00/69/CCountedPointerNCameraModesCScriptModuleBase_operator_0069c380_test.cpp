// Behaviour test of 0x0069C380, run on the object of the row: the old object loses one owner and is destroyed with the last, the new one gains one; the same count changes nothing
#define ROW "0069c380"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
// The stack below the caller is filled before each call, so that a start value that gets lost is seen.
static unsigned char g_fill = 0x5a;
static void FillStack() { unsigned char stack[0x800]; memset(stack, g_fill, sizeof stack); }
static void (*Fill)() = FillStack;
#define CHECK(c) do { Fill(); if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define FILL Fill()
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
// slot 1 of a counted object: called when the last reference goes
static void __fastcall Gone(void* self, int) { Did('r', (long)self); }
static void* g_counted[2] = { 0, (void*)Gone };
static void __fastcall Destroy(void* data) { Did('x', (long)data); }
namespace NCameraModes { class CScriptModuleBase; }
template <class> class CCountedPointer;
template<> class CCountedPointer<NCameraModes::CScriptModuleBase> { public: CCountedPointer<NCameraModes::CScriptModuleBase> & operator=(CCountedPointer<NCameraModes::CScriptModuleBase> const & a0);  friend int __cdecl ::main(); };
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
int main()
{
    g_read = g_did = 0;
    typedef CCountedPointer<NCameraModes::CScriptModuleBase> P; long old[3] = { 2, (long)Destroy, 0x88 }, fresh[3] = { 5, (long)Destroy, 0x89 }, a[2] = { 0x10, (long)old }, b[2] = { 0x20, (long)fresh }, none[2] = { 0x30, 0 };
    CHECK(&(*(P*)a = *(const P*)b) == (P*)a); END; CHECK(a[0] == 0x20 && a[1] == (long)fresh && old[0] == 1 && fresh[0] == 6 && b[0] == 0x20); b[0] = 0x21; FILL; *(P*)a = *(const P*)b; END; CHECK(fresh[0] == 6 && a[0] == 0x20);
    a[1] = (long)old; FILL; *(P*)a = *(const P*)none; WAS 'x', 0x88); WAS 'd', (long)old); END; CHECK(a[0] == 0x30 && a[1] == 0 && old[0] == 0); FILL; *(P*)a = *(const P*)b; END; CHECK(a[0] == 0x21 && a[1] == (long)fresh && fresh[0] == 7);
    if (g_bad) { printf("0069c380 FAIL\n"); return 1; }
    printf("PASS_009a9bf0\n");
    return 0;
}
