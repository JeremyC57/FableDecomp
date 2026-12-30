// Behaviour test of 0x0043F310, run on the object of the row: the function is called for every object of the list in its order and comes back
#define ROW "0043f310"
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
static void __fastcall Slot0(void* self, int) { Did('0', (long)self); }
namespace NPlayerGui { class CDrawBase; }
namespace std { template <class, class> class mem_fun_t; }
namespace std { template<> class mem_fun_t<void, NPlayerGui::CDrawBase> {  public: void (__fastcall* Pfn)(void*, int); mem_fun_t(const mem_fun_t& other) : Pfn(other.Pfn) { } mem_fun_t() { } friend int __cdecl ::main(); }; }
namespace std { template <class A0, class A1> std::mem_fun_t<void, NPlayerGui::CDrawBase> __fastcall for_each(NPlayerGui::CDrawBase ** a0, NPlayerGui::CDrawBase ** a1, std::mem_fun_t<void, NPlayerGui::CDrawBase> a2); }
int main()
{
    static long a[1], b[1]; void* list[3] = { a, b, a }; typedef NPlayerGui::CDrawBase B; typedef std::mem_fun_t<void, B> M; M f; f.Pfn = Slot0; M g = std::for_each<B**, M>((B**)list, (B**)(list + 3), f); CHECK(g.Pfn == Slot0); WAS '0', (long)a); WAS '0', (long)b); WAS '0', (long)a); END;
    M h = std::for_each<B**, M>((B**)list, (B**)list, f); CHECK(h.Pfn == Slot0); END;
    if (g_bad) { printf("0043f310 FAIL\n"); return 1; }
    printf("0043f310_TEST PASS\n");
    return 0;
}
