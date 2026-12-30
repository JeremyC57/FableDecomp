// Behaviour test of 0x00477428, run on the object of the row: room for as many elements, then the elements are copied and the end is kept
#define ROW "00477428"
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
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { struct __true_type; }
namespace std { template <class, class> class _Vector_base; }
namespace std { template<> class vector<float, std::allocator<float> > { public: vector(std::vector<float, std::allocator<float> > const & a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class _Vector_base<float, std::allocator<float> > { public: _Vector_base(unsigned int a0, std::allocator<float> const & a1);  friend int __cdecl ::main(); }; }
namespace std { template <class A0, class A1> float * __fastcall __uninitialized_copy(float const * a0, float const * a1, float * a2, std::__true_type const & a3); }
namespace std { template<> float * __fastcall __uninitialized_copy<float const *, float *>(float const * a0, float const * a1, float * a2, std::__true_type const & a3) { Did('c', (long)a0, (long)a1, (long)a2); return (float*)0x500c; } }
std::_Vector_base<float, std::allocator<float> >::_Vector_base(unsigned int a0, std::allocator<float> const & a1) { Did('b', (long)this, a0); ((long*)this)[0] = 0x5000; }
int main()
{
    float data[4]; long from[3] = { (long)data, (long)(data + 3), (long)(data + 4) }, to[3] = { 0, 0, 0 };
    CHECK((void*)new (to) std::vector<float>(*(std::vector<float>*)from) == to); WAS 'b', (long)to, 3); WAS 'c', (long)data, (long)(data + 3), 0x5000); END; CHECK(to[0] == 0x5000 && to[1] == 0x500c && to[2] == 0);
    if (g_bad) { printf("00477428 FAIL\n"); return 1; }
    printf("00477428_TEST PASS\n");
    return 0;
}
