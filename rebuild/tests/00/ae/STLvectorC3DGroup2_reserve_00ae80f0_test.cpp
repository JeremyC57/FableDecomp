// Behaviour test of 0x00AE80F0, run on the object of the row: room for more groups moves them, each as a copy of its own, and gives the old block and the old lists back; room that is there already changes nothing
#define ROW "00ae80f0"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
// The program's own malloc and free: free writes the address down and keeps the block, so that a block given back can be seen and no address comes again
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void*, unsigned long, unsigned long, unsigned long);
static char* g_at; static char* g_end; static void* g_given[4096]; static int g_freed; static size_t g_first;     // g_first: the size of the first block asked for
extern "C" void* __cdecl malloc(size_t n) { if (!g_first) g_first = n; n = (n + 23) & ~7; if (g_end - g_at < (int)n) { g_at = (char*)VirtualAlloc(0, 0x1000000, 0x3000, 4); g_end = g_at + 0x1000000; } char* p = g_at + 8; g_at += n; return p; }
extern "C" void __cdecl free(void* p) { if (p) g_given[g_freed++ & 4095] = p; }
static bool Freed(void* p) { int k = 0; for (int i = 0; i < g_freed && i < 4096; ++i) k += g_given[i] == p; return k == 1; }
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
namespace std { template<> class vector<C3DGroup2, std::allocator<C3DGroup2> > { public: void reserve(unsigned int a0);  friend int __cdecl ::main(); }; }
namespace std { struct __false_type {  public: long v; friend int __cdecl ::main(); }; }
namespace std { template<> class vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> > { public: vector(std::vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> > const & a0);  friend int __cdecl ::main(); }; }
std::vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> >::vector(std::vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> > const & a0) { const SGroup* o = (const SGroup*)((const char*)&a0 - 4); SGroup* t = (SGroup*)((char*)this - 4); int n = o->End - o->First; Did('v', n / 8); t->First = n ? (char*)malloc(n) : 0; memcpy(t->First, o->First, n); t->End = t->Cap = t->First + n; }
void __cdecl operator delete(void * a0) { free(a0); }
int main()
{
    typedef std::vector<C3DGroup2, std::allocator<C3DGroup2> > Vector;
    for (int count = 0; count < 4; ++count) for (int room = count; room < 5; ++room) for (unsigned n = 0; n < 8; ++n) {
        SGroups v; v.First = (SGroup*)malloc(16 * room + 16); v.Cap = v.First + room; v.End = v.First + count; for (int i = 0; i < count; ++i) v.First[i] = Group(i + 1, i);
        SGroups old = v; char* lists[4]; for (int i = 0; i < count; ++i) lists[i] = v.First[i].First;
        Dirty(); g_freed = 0; g_first = 0; ((Vector*)&v)->reserve(n);
        if (n <= (unsigned)room) { CHECK(v.First == old.First && v.End == old.End && v.Cap == old.Cap && g_freed == 0); for (int i = 0; i < count; ++i) CHECK(v.First[i].First == lists[i]); }
        else { CHECK(v.First != old.First && v.End == v.First + count && v.Cap == v.First + n && g_first == 16 * n && Freed(old.First) && !Freed(v.First)); for (int i = 0; i < count; ++i) CHECK(i == 0 || v.First[i].First != lists[i] && Freed(lists[i])); }
        for (int i = 0; i < count; ++i) CHECK(Same(v.First[i], i + 1, i));
    }
    { SGroups v = { 0, 0, 0 }; Dirty(); g_first = 0; ((Vector*)&v)->reserve(3); CHECK(g_first == 48 && v.First != 0 && v.End == v.First && v.Cap == v.First + 3); }
    { SGroups v = { 0, 0, 0 }; (Dirty(), ((Vector*)&v))->reserve(0); CHECK(v.First == 0 && v.End == 0 && v.Cap == 0); }
    if (g_bad) { printf("00ae80f0 FAIL\n"); return 1; }
    printf("00ae80f0_TEST PASS\n");
    return 0;
}
