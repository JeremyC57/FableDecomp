// Behaviour test of 0x00AE81F0, run on the object of the row: a list of groups grows: what stands before the place, the copies of the new group, what stood behind it; every group is a copy of its own
#define ROW "00ae81f0"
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
// a skinning group: its bone, then the list of its blends as {first, end, end of the block}
struct SGroup { long Bone; char* First; char* End; char* Cap; };
static SGroup Group(long bone, int blends) { SGroup g; g.Bone = bone; g.First = blends ? (char*)malloc(blends * 8) : 0; g.End = g.Cap = g.First + blends * 8; for (int i = 0; i < blends * 8; ++i) g.First[i] = (char)(bone * 16 + i); return g; }
static bool Same(const SGroup& a, long bone, int blends) { if (a.Bone != bone || a.End - a.First != blends * 8) return false; for (int i = 0; i < blends * 8; ++i) if (a.First[i] != (char)(bone * 16 + i)) return false; return true; }
struct SGroups { SGroup* First; SGroup* End; SGroup* Cap; };
class C3DGroup2;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { struct __false_type; }
class C3DVertexBlend2;
namespace std { template<> class vector<C3DGroup2, std::allocator<C3DGroup2> > { protected: void _M_insert_overflow(C3DGroup2 * a0, C3DGroup2 const & a1, std::__false_type const & a2, unsigned int a3, bool a4);  friend int __cdecl ::main(); }; }
namespace std { struct __false_type {  public: long v; friend int __cdecl ::main(); }; }
namespace std { template<> class vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> > { public: vector(std::vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> > const & a0);  friend int __cdecl ::main(); }; }
std::vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> >::vector(std::vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> > const & a0) { const SGroup* o = (const SGroup*)((const char*)&a0 - 4); SGroup* t = (SGroup*)((char*)this - 4); int n = o->End - o->First; Did('v', n / 8); t->First = n ? (char*)malloc(n) : 0; memcpy(t->First, o->First, n); t->End = t->Cap = t->First + n; }
void __cdecl operator delete(void * a0) { free(a0); }
int main()
{
    for (int at = 0; at < 4; ++at) for (int fill = 1; fill < 5; ++fill) for (int end = 0; end < 2; ++end) {
        if (end && at != 3) continue; SGroups v; v.First = (SGroup*)malloc(48); for (int i = 0; i < 3; ++i) v.First[i] = Group(i + 1, i + 1); v.End = v.Cap = v.First + 3; SGroup n = Group(6, 5); std::__false_type f; (Dirty(), ((std::vector<C3DGroup2, std::allocator<C3DGroup2> >*)&v))->_M_insert_overflow((C3DGroup2*)(v.First + at), *(C3DGroup2*)&n, f, fill, end != 0); int calls = 0; while (g_read < g_did) ++calls, ++g_read; CHECK(calls == 3 + fill); g_did = g_read = 0;
        SGroup* r = v.First; CHECK(r != 0 && v.End == r + 3 + fill && v.Cap == r + 3 + (fill > 3 ? fill : 3)); for (int i = 0; i < 3 + fill; ++i) { int w = i < at ? i : i < at + fill ? 3 : i - fill; CHECK(w == 3 ? Same(r[i], 6, 5) : Same(r[i], w + 1, w + 1)); for (int j = 0; j < i; ++j) CHECK(r[j].First != r[i].First); CHECK(r[i].First != n.First); } CHECK(Same(n, 6, 5));
    }
    { SGroups v = { 0, 0, 0 }; SGroup n = Group(6, 5); std::__false_type f; (Dirty(), ((std::vector<C3DGroup2, std::allocator<C3DGroup2> >*)&v))->_M_insert_overflow(0, *(C3DGroup2*)&n, f, 1, true); CHECK(v.First != 0 && v.End == v.First + 1 && v.Cap == v.End && Same(v.First[0], 6, 5)); }
    if (g_bad) { printf("00ae81f0 FAIL\n"); return 1; }
    printf("00ae81f0_TEST PASS\n");
    return 0;
}
