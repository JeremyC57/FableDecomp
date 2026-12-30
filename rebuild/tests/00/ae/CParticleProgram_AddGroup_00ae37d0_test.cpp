// Behaviour test of 0x00AE37D0, run on the object of the row: a new group with the bone in both lists; every blend goes to the first with the number of its particle and to the second with the number of its vertex, when there is one
#define ROW "00ae37d0"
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
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
class CParticleProgram;
class C3DGroup2;
class C3DVertexBlend2;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CParticleProgram { public: void AddGroup(C3DGroup2 const & a0);  friend int __cdecl ::main(); };
class C3DGroup2 { public: void AddVertexBlend(C3DVertexBlend2 const & a0); public: void SetBoneIndex(long a0); public: C3DGroup2();  public: long v[4]; friend int __cdecl ::main(); };
namespace std { template<> class vector<C3DGroup2, std::allocator<C3DGroup2> > { public: void push_back(C3DGroup2 const & a0);  friend int __cdecl ::main(); }; }
void C3DGroup2::AddVertexBlend(C3DVertexBlend2 const & a0) { Did('a', (long)this, ((const long*)&a0)[0], (long)((const float*)&a0)[1]); }
void C3DGroup2::SetBoneIndex(long a0) { Did('b', (long)this, a0); }
void std::vector<C3DGroup2, std::allocator<C3DGroup2> >::push_back(C3DGroup2 const & a0) { Did('p', (long)this, *(const long*)&a0); ((long*)this)[1] += 16; }
C3DGroup2::C3DGroup2() { long* g = (long*)this; Did('c'); g[0] = 77; g[1] = g[2] = g[3] = 0; }
int main()
{
    static long prog[0x50], room[2][3][4]; static long part[4] = { 30, -1, 32, 33 }, vert[3] = { 50, 51, -1 }; char* p = (char*)prog; W(p, 0xdc) = (long)part; W(p, 0xe0) = (long)(part + 4); W(p, 0xe8) = (long)vert; W(p, 0xec) = (long)(vert + 3); W(p, 0xfc) = W(p, 0x100) = (long)room[0]; W(p, 0x108) = W(p, 0x10c) = (long)room[1]; long blend[40]; for (int k = 0; k < 40; ++k) blend[k] = 0; for (int i = 0; i < 5; ++i) { blend[2 * i] = i; F(blend, 8 * i + 4) = i + 1.0f; } long group[4] = { 9, (long)blend, (long)(blend + 10), 0 };
    CParticleProgram* s = (CParticleProgram*)prog; long sim = (long)room[0][0], other = (long)room[1][0]; (Dirty(), s)->AddGroup(*(const C3DGroup2*)group); WAS 'c'); WAS 'p', (long)(p + 0xfc), 77); WAS 'c'); WAS 'p', (long)(p + 0x108), 77); WAS 'b', sim, 9); WAS 'b', other, 9); WAS 'a', sim, 30, 1); WAS 'a', other, 50, 1); WAS 'a', other, 51, 2); WAS 'a', sim, 32, 3); WAS 'a', sim, 33, 4); END;
    group[0] = -3; group[2] = group[1]; (Dirty(), s)->AddGroup(*(const C3DGroup2*)group); WAS 'c'); WAS 'p', (long)(p + 0xfc), 77); WAS 'c'); WAS 'p', (long)(p + 0x108), 77); WAS 'b', sim + 16, -3); WAS 'b', other + 16, -3); END;
    if (g_bad) { printf("00ae37d0 FAIL\n"); return 1; }
    printf("00ae37d0_TEST PASS\n");
    return 0;
}
