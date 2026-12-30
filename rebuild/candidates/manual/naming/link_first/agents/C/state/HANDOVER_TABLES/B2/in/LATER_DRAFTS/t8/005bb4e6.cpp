// Behaviour test of 0x005BB4E6, run on the object of the row: a new block of the old size plus the larger of old size and number: the front, the new values, the rest; at the end the rest stays out
#define ROW "005bb4e6"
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
enum EClothingSuitPart { };
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { struct __false_type; }
namespace std { template<> class vector<EClothingSuitPart, std::allocator<EClothingSuitPart> > { protected: void _M_insert_overflow(EClothingSuitPart * a0, EClothingSuitPart const & a1, std::__false_type const & a2, unsigned int a3, bool a4);  friend int __cdecl ::main(); }; }
int main()
{
    typedef EClothingSuitPart E; typedef std::vector<E> V; const std::__false_type& tag = *(std::__false_type*)0; long* old = (long*)malloc(12); long v[3], *b; const long nine = 9; const E& x = *(const E*)&nine; int i;
    old[0] = 1; old[1] = 2; old[2] = 3; v[0] = (long)old; v[1] = v[2] = (long)(old + 3);
    ((V*)v)->_M_insert_overflow((E*)(old + 1), x, tag, 1, false); b = (long*)v[0]; CHECK(b != old && v[1] == (long)(b + 4) && v[2] == (long)(b + 6) && b[0] == 1 && b[1] == 9 && b[2] == 2 && b[3] == 3);
    ((V*)v)->_M_insert_overflow((E*)(b + 4), x, tag, 5, true); b = (long*)v[0]; CHECK(v[1] == (long)(b + 9) && v[2] == (long)(b + 9) && b[0] == 1 && b[1] == 9 && b[2] == 2 && b[3] == 3); for (i = 4; i < 9; ++i) CHECK(b[i] == 9);
    b[8] = 4; ((V*)v)->_M_insert_overflow((E*)(b + 8), x, tag, 2, false); b = (long*)v[0]; CHECK(v[1] == (long)(b + 11) && v[2] == (long)(b + 18) && b[7] == 9 && b[8] == 9 && b[9] == 9 && b[10] == 4);
    v[0] = v[1] = v[2] = 0; ((V*)v)->_M_insert_overflow(0, x, tag, 1, true); b = (long*)v[0]; CHECK(b && v[1] == (long)(b + 1) && v[2] == (long)(b + 1) && b[0] == 9);
    if (g_bad) { printf("005bb4e6 FAIL\n"); return 1; }
    printf("005bb4e6_TEST PASS\n");
    return 0;
}
