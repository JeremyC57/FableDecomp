// Behaviour test of 0x00AE3920, run on the object of the row: the groups whose bone is in the table stay, in their order, with the new number of the bone; the table does not change
#define ROW "00ae3920"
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
class CParticleProgram;
namespace std { template <class> struct less; }
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class> class map; }
class C3DGroup2;
template <class> class CArray;
namespace std { template <class> class _Rb_global; }
namespace std { struct _Rb_tree_node_base; }
class CParticleProgram { private: static void __fastcall RemapBoneIndices(std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long> > > & a0, CArray<C3DGroup2> & a1);  friend int __cdecl ::main(); };
namespace std { template<> struct less<unsigned long> { }; }
class C3DGroup2 { public: void SetBoneIndex(long a0);  friend int __cdecl ::main(); };
namespace std { template<> class _Rb_global<bool> { public: static void __cdecl _Rebalance(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base *& a1);  friend int __cdecl ::main(); }; }
void __cdecl std::_Rb_global<bool>::_Rebalance(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base *& a1) { }
void __cdecl operator delete(void * a0) { free(a0); }
void C3DGroup2::SetBoneIndex(long a0) { *(long*)this = a0; }
int main()
{
    // the table: 2 -> 20, 5 -> 0, 7 -> 3; its nodes are {colour, parent, left, right, key, value}
    static long head[4], n[3][6]; static const long key[3] = { 2, 5, 7 }, to[3] = { 20, 0, 3 }; for (int i = 0; i < 3; ++i) { n[i][0] = 1; n[i][1] = (long)(i == 1 ? head : n[1]); n[i][4] = key[i]; n[i][5] = to[i]; } n[1][2] = (long)n[0]; n[1][3] = (long)n[2]; head[1] = (long)n[1]; head[2] = (long)n[0]; head[3] = (long)n[2]; long map[3] = { (long)head, 3, 0 };
    static const long bone[7] = { 1, 2, 5, 6, 7, 2, 8 }; for (int count = 0; count < 8; ++count) { SGroups v = { 0, 0, 0 }; if (count) { v.First = (SGroup*)malloc(count * 16); for (int i = 0; i < count; ++i) v.First[i] = Group(bone[i], i % 3 + 1); v.End = v.Cap = v.First + count; }
        (Dirty(), CParticleProgram::RemapBoneIndices(*(std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long> > >*)map, *(CArray<C3DGroup2>*)&v)); int w = 0; for (int i = 0; i < count; ++i) for (int k = 0; k < 3; ++k) if (bone[i] == key[k]) { SGroup& g = v.First[w++]; CHECK(v.First + w <= v.End && g.Bone == to[k]); g.Bone = bone[i]; CHECK(Same(g, bone[i], i % 3 + 1)); } CHECK(v.End - v.First == w && v.Cap - v.First == count && map[1] == 3); }
    CHECK(n[0][5] == 20 && n[1][5] == 0 && n[2][5] == 3);
    if (g_bad) { printf("00ae3920 FAIL\n"); return 1; }
    printf("00ae3920_TEST PASS\n");
    return 0;
}
