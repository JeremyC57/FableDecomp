// Behaviour test of 0x00672210, run on the object of the row: the words go over from the last to the first, the new begin comes back; ranges that overlap upwards are right
#define ROW "00672210"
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
enum ENavigatorType { };
namespace std { struct __false_type; }
namespace std { template <class A0, class A1> ENavigatorType * __fastcall __copy_backward_ptrs(ENavigatorType * a0, ENavigatorType * a1, ENavigatorType * a2, std::__false_type const & a3); }
int main()
{
    g_read = g_did = 0;
    typedef ENavigatorType N; const std::__false_type& tag = *(std::__false_type*)0; long v[8] = { 1, 2, 3, 4, 5, 6, 7, 8 }; CHECK(((void*)std::__copy_backward_ptrs<N*, N*>((N*)v, (N*)(v + 4), (N*)(v + 6), tag) == v + 2)); long w[8] = { 1, 2, 1, 2, 3, 4, 7, 8 }; CHECK(!memcmp(v, w, sizeof v));
    CHECK(((void*)std::__copy_backward_ptrs<N*, N*>((N*)v, (N*)v, (N*)(v + 6), tag) == v + 6)); CHECK(!memcmp(v, w, sizeof v)); CHECK(((void*)std::__copy_backward_ptrs<N*, N*>((N*)(v + 6), (N*)(v + 7), (N*)(v + 1), tag) == v)); CHECK(v[0] == 7 && v[1] == 2);
    if (g_bad) { printf("00672210 FAIL\n"); return 1; }
    printf("00672210_TEST PASS\n");
    return 0;
}
