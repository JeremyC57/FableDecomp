// Behaviour test of 0x005FA0C3, run on the object of the row: first, middle and last are handed on, with a null value for the type of the element and the comparison
#define ROW "005fa0c3"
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
enum EHeroAbility { };
namespace std { template <class, class> struct pair; }
template <class, class> class CKeyPairCompareLess;
template<> class CKeyPairCompareLess<long, EHeroAbility> { };
namespace std { template <class A0, class A1> void __fastcall partial_sort(std::pair<long, EHeroAbility> * a0, std::pair<long, EHeroAbility> * a1, std::pair<long, EHeroAbility> * a2, CKeyPairCompareLess<long, EHeroAbility> a3); }
namespace std { template <class A0, class A1, class A2> void __fastcall __partial_sort(std::pair<long, EHeroAbility> * a0, std::pair<long, EHeroAbility> * a1, std::pair<long, EHeroAbility> * a2, std::pair<long, EHeroAbility> * a3, CKeyPairCompareLess<long, EHeroAbility> a4); }
namespace std { template<> void __fastcall __partial_sort<std::pair<long, EHeroAbility> *, std::pair<long, EHeroAbility>, CKeyPairCompareLess<long, EHeroAbility> >(std::pair<long, EHeroAbility> * a0, std::pair<long, EHeroAbility> * a1, std::pair<long, EHeroAbility> * a2, std::pair<long, EHeroAbility> * a3, CKeyPairCompareLess<long, EHeroAbility> a4) { Did('s', (long)a0, (long)a1, (long)a2, (long)a3); if (*(char*)&a4 != 0x77) ++g_bad; } }
int main()
{
    g_read = g_did = 0;
    typedef std::pair<long, EHeroAbility> P; CKeyPairCompareLess<long, EHeroAbility> less; *(char*)&less = 0x77; FILL; std::partial_sort<P*, CKeyPairCompareLess<long, EHeroAbility> >((P*)0x10, (P*)0x20, (P*)0x30, less); WAS 's', 0x10, 0x20, 0x30, 0); END;
    if (g_bad) { printf("005fa0c3 FAIL\n"); return 1; }
    printf("005fa0c3_TEST PASS\n");
    return 0;
}
