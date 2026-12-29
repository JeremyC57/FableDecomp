// Behaviour test of 0x00BDB8E0, run on the object of the row: for lengths from 0 to 4, every place, 0 to 7 new elements, with and without the rest behind the place: the new store, its size, its words and the release of the old one
#define ROW "00bdb8e0"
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
static void* g_free;
extern "C" void __cdecl free(void* p) { g_free = p; }
class CVertexShaderConstant;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { struct __false_type; }
namespace std { template<> class vector<CVertexShaderConstant, std::allocator<CVertexShaderConstant> > { protected: void _M_insert_overflow(CVertexShaderConstant * a0, CVertexShaderConstant const & a1, std::__false_type const & a2, unsigned int a3, bool a4);  friend int __cdecl ::main(); }; }
int main()
{
    g_read = g_did = 0;
    int len, at, count, end, i;
    for (len = 0; len < 5; ++len) for (at = 0; at <= len; ++at) for (count = 0; count < 8; ++count) for (end = 0; end < 2; ++end) {
        if (end && at != len) continue; long* old = len ? (long*)malloc(len * 4 * 4) : 0; for (i = 0; i < len * 4; ++i) old[i] = 100 + i; long v[4] = { (long)old, (long)(old + len * 4), (long)(old + len * 4), 0x55 }; long value[4]; for (i = 0; i < 4; ++i) value[i] = 0x700 + i; g_free = 0;
        FILL; ((std::vector<CVertexShaderConstant>*)v)->_M_insert_overflow((CVertexShaderConstant*)(old + at * 4), *(const CVertexShaderConstant*)value, *(const std::__false_type*)0, count, end != 0); long* now = (long*)v[0]; int room = len + (len > count ? len : count), size = len + count; CHECK(g_free == old); CHECK(v[1] == (long)(now + size * 4) && v[2] == (long)(now + room * 4) && v[3] == 0x55 && (room != 0) == (now != 0));
        for (i = 0; i < size * 4; ++i) CHECK(now[i] == (i < at * 4 ? 100 + i : i < (at + count) * 4 ? 0x700 + i % 4 : 100 + i - count * 4)); END;
    }
    if (g_bad) { printf("00bdb8e0 FAIL\n"); return 1; }
    printf("00bdb8e0_TEST PASS\n");
    return 0;
}
