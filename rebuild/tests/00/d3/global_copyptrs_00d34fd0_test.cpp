// Behaviour test of 0x00D34FD0, run on the object of the row: the elements are assigned from the first to the last, the base first and then the list of flags; the end of the target comes back
#define ROW "00d34fd0"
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
class CFireHeartPatternDef;
namespace std { struct __false_type; }
class CDefClassBase;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CDefClassBase { public: CDefClassBase & operator=(CDefClassBase const & a0);  friend int __cdecl ::main(); };
namespace std { template<> class vector<bool, std::allocator<bool> > { public: std::vector<bool, std::allocator<bool> > & operator=(std::vector<bool, std::allocator<bool> > const & a0);  friend int __cdecl ::main(); }; }
namespace std { template <class A0, class A1> CFireHeartPatternDef * __fastcall __copy_ptrs(CFireHeartPatternDef const * a0, CFireHeartPatternDef const * a1, CFireHeartPatternDef * a2, std::__false_type const & a3); }
CDefClassBase & CDefClassBase::operator=(CDefClassBase const & a0) { Did('=', (long)this, (long)&a0); return *this; }
std::vector<bool, std::allocator<bool> > & std::vector<bool, std::allocator<bool> >::operator=(std::vector<bool, std::allocator<bool> > const & a0) { Did('v', (long)this, (long)&a0); return *this; }
static void Stack() { char room[0x400]; memset(room, 0x5A, sizeof room); }
int main()
{
    static long from[3][13], to[4][13]; int i, k; for (i = 0; i < 4; ++i) for (k = 0; k < 13; ++k) to[i][k] = -1;
#define COPY(first, last, result) std::__copy_ptrs<const CFireHeartPatternDef*, CFireHeartPatternDef*>((const CFireHeartPatternDef*)(first), (const CFireHeartPatternDef*)(last), (CFireHeartPatternDef*)(result), *(const std::__false_type*)0)
    Stack(); CHECK((void*)COPY(from, from, to) == to); END; Stack(); CHECK((void*)COPY(from, from + 3, to) == to + 3); for (i = 0; i < 3; ++i) { WAS '=', (long)to[i], (long)from[i]); WAS 'v', (long)(to[i] + 10), (long)(from[i] + 10)); } END; for (i = 0; i < 4; ++i) for (k = 0; k < 13; ++k) CHECK(to[i][k] == -1);
    Stack(); CHECK((void*)COPY(to + 1, to + 2, to) == to + 1); WAS '=', (long)to[0], (long)to[1]); WAS 'v', (long)(to[0] + 10), (long)(to[1] + 10)); END;
    if (g_bad) { printf("00d34fd0 FAIL\n"); return 1; }
    printf("00d34fd0_TEST PASS\n");
    return 0;
}
