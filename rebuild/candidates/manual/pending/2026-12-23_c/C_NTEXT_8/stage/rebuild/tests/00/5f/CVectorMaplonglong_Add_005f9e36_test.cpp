// Behaviour test of 0x005F9E36, run on the object of the row: the pair of key and value is put at the end of the vector, then the map is marked as changed
#define ROW "005f9e36"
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
static unsigned char* g_dirty;
static void Stack() { char room[0x400]; memset(room, 0x5A, sizeof room); }
enum EHeroAbility { };
template <class, class> class CKeyPairCompareLess;
template <class, class, class> class CVectorMap;
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
template<> class CVectorMap<long, EHeroAbility, CKeyPairCompareLess<long, EHeroAbility> > { public: void Insert(long const & a0, EHeroAbility const & a1);  friend int __cdecl ::main(); };
namespace std { template<> class vector<std::pair<long, EHeroAbility>, std::allocator<std::pair<long, EHeroAbility> > > { public: void push_back(std::pair<long, EHeroAbility> const & a0);  friend int __cdecl ::main(); }; }
void std::vector<std::pair<long, EHeroAbility>, std::allocator<std::pair<long, EHeroAbility> > >::push_back(std::pair<long, EHeroAbility> const & a0) { Did('p', (long)this, ((const long*)&a0)[0], ((const long*)&a0)[1], *g_dirty); }
int main()
{
    typedef CVectorMap<long, EHeroAbility, CKeyPairCompareLess<long, EHeroAbility> > M; unsigned char m[0x14]; memset(m, 0x5A, sizeof m); m[0xd] = 0; long key = 41; EHeroAbility value = (EHeroAbility)77; g_dirty = m + 0xd; Stack(); ((M*)m)->Insert(key, value); WAS 'p', (long)m, 41, 77, 0); END; CHECK(m[0xd] == 1); CHECK(key == 41 && value == 77);
    key = -3; value = (EHeroAbility)0x12345678; Stack(); ((M*)m)->Insert(key, value); WAS 'p', (long)m, -3, 0x12345678, 1); END; for (int i = 0; i < 0x14; ++i) CHECK(m[i] == (i == 0xd ? 1 : 0x5A));
    if (g_bad) { printf("005f9e36 FAIL\n"); return 1; }
    printf("005f9e36_TEST PASS\n");
    return 0;
}
