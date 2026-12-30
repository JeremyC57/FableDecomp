// Behaviour test of 0x00F3BA70, run on the object of the row: ring after ring goes into the list, as long as the vertices of the next ring still find one of this ring in a memory of sixteen; else the rest of the ring is left out
#define ROW "00f3ba70"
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
// Mix is Dirty with one filling after the other: positive, negative, nothing.
static void Mix() { static const int f[3] = { 0x5A, 0xA5, 0 }; static int n; g_fill = f[n++ % 3]; Dirty(); }
// the arrays of the engine as three words {first, end, end of the block}, the flags as bytes
struct SArray { char* First; char* End; char* Cap; }; 
typedef unsigned short u16;
static SArray Words(const u16* v, int n) { SArray a; a.First = (char*)malloc(n * 2 + 2); memcpy(a.First, v, n * 2); a.End = a.Cap = a.First + n * 2; return a; }
static SArray Empty() { SArray a = { 0, 0, 0 }; return a; }
struct SBits : SArray { };
static SBits NoBits() { SBits b; b.First = b.End = b.Cap = 0; return b; }
static SBits Bits(const bool* v, int n) { SBits b; b.First = (char*)malloc(n + 1); memcpy(b.First, v, n); b.End = b.Cap = b.First + n; return b; }
static int Count(const SArray& a) { return (int)(a.End - a.First) / 2; }
static int Count(const SBits& b) { return (int)(b.End - b.First); }
static bool Bit(const SBits& b, int i) { return b.First[i] != 0; }
static u16 At(const SArray& a, int i) { return ((u16*)a.First)[i]; }
static bool Same(const SArray& a, const u16* v, int n) { return Count(a) == n && !memcmp(a.First, v, n * 2); }
static unsigned long g_seed = 1; static int Rnd(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)(g_seed >> 16 & 0x7fff) % n; }
// a mesh: its triangles, the triangles of every vertex, the neighbours of every vertex in the order in which they are found
struct SMesh { int Tris, Verts; SArray Index; SArray* Polys; SArray* Links; SArray PolyMap, LinkMap; };
static bool Has(const SArray& a, long v, int size) { for (char* p = a.First; p != a.End; p += size) if ((size == 2 ? *(u16*)p : *(long*)p) == v) return true; return false; }
static void AddWord(SArray& a, long v) { *(u16*)a.End = (u16)v; a.End += 2; }
static void AddLong(SArray& a, long v) { *(long*)a.End = v; a.End += 4; }
static SMesh Mesh(const u16* t, int tris)
{
    SMesh m; int i, k, j, n = 0; for (i = 0; i < tris * 3; ++i) if (t[i] >= n) n = t[i] + 1; m.Tris = tris; m.Verts = n; m.Index = Words(t, tris * 3); m.Polys = (SArray*)calloc(n, 12); m.Links = (SArray*)calloc(n, 12);
    for (i = 0; i < n; ++i) { m.Polys[i].First = m.Polys[i].End = (char*)malloc(tris * 4 + 4); m.Links[i].First = m.Links[i].End = (char*)malloc(tris * 12 + 4); }
    for (i = 0; i < tris; ++i) for (k = 0; k < 3; ++k) AddLong(m.Polys[t[i * 3 + k]], i);
    for (i = 0; i < n; ++i) { for (long* p = (long*)m.Polys[i].First; (char*)p != m.Polys[i].End; ++p) for (j = 0; j < 3; ++j) { int o = t[*p * 3 + j]; if (o != i && !Has(m.Links[i], o, 2)) AddWord(m.Links[i], o); } m.Polys[i].Cap = m.Polys[i].End; m.Links[i].Cap = m.Links[i].End; }
    m.PolyMap.First = (char*)m.Polys; m.PolyMap.End = m.PolyMap.Cap = (char*)(m.Polys + n); m.LinkMap.First = (char*)m.Links; m.LinkMap.End = m.LinkMap.Cap = (char*)(m.Links + n); return m;
}
// a field of w times h squares, two triangles each, some of them left out
// a grid that is closed in both directions, like a tyre
static SMesh Tyre(int w, int h, int o) { u16 t[1200]; int n = 0; for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) { int a = y * w + x, b = y * w + (x + 1) % w, c = (y + 1) % h * w + x, d = (y + 1) % h * w + (x + 1) % w; t[n++] = (u16)(a + o); t[n++] = (u16)(b + o); t[n++] = (u16)(c + o); t[n++] = (u16)(b + o); t[n++] = (u16)(d + o); t[n++] = (u16)(c + o); } return Mesh(t, n / 3); }
static SMesh Field(int w, int h, int skip) { u16 t[1200]; int n = 0; for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) { int a = y * (w + 1) + x, b = a + 1, c = a + w + 1, d = c + 1; if (!skip || Rnd(skip)) { t[n++] = (u16)a; t[n++] = (u16)b; t[n++] = (u16)c; } if (!skip || Rnd(skip)) { t[n++] = (u16)b; t[n++] = (u16)d; t[n++] = (u16)c; } } return Mesh(t, n / 3); }
static const u16 g_fan[18] = { 0, 1, 2, 0, 2, 3, 0, 3, 4, 0, 4, 5, 0, 5, 6, 0, 6, 1 };
template <class> class CArray;
#define U(a) (*(CArray<unsigned short>*)&(a))
#define CU(a) (*(const CArray<unsigned short>*)&(a))
#define PM(m) (*(const CArray<CArray<long> >*)&(m).PolyMap)
#define LM(m) (*(const CArray<CArray<unsigned short> >*)&(m).LinkMap)
#define RINGS(a) (*(CArray<CArray<unsigned short> >*)&(a))
#define CRINGS(a) (*(const CArray<CArray<unsigned short> >*)&(a))
#define BITS(a) (*(CArray<bool>*)&(a))
#define CBITS(a) (*(const CArray<bool>*)&(a))
static long g_self[1];
// told in places: a vertex may go in when every vertex of the next ring, in turn, still lies less than sixteen steps behind each neighbour of this ring that is in the list (or is this vertex); the look ahead ends at the first one without such a neighbour
static int Wanted(const SMesh& m, const int* lay, const SArray* ring, const int* size, int rings, u16* out)
{
    int n = 0, at[121], i; for (i = 0; i < 121; ++i) at[i] = -1;
    for (int r = 0; r < rings; ++r) for (int v = 0; v < size[r]; ++v) {
        int vert = At(ring[r], v); bool stop = false, met = true;
        for (int a = 0; r > 0 && r + 1 < rings && a < size[r + 1] && met && !stop; ++a) { int ahead = At(ring[r + 1], a), when = n + 1 + a; met = false; for (int l = 0; l < Count(m.Links[ahead]); ++l) { int o = At(m.Links[ahead], l); int place = at[o] >= 0 ? at[o] : o == vert ? n - 1 : -9; if (lay[o] != r || place == -9) continue; if (when - place - (at[o] >= 0 ? 0 : 1) >= 16) stop = true; if (stop) break; met = true; } }
        if (stop) break; at[vert] = n; out[n++] = (u16)vert;
    }
    return n;
}
class CTriangleStripifier2;
template <class> class CArray;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { struct __true_type; }
class C3DTriangle2;
namespace std { struct __false_type; }
class CTriangleStripifier2 { private: void BuildCacheOptimizedVertexList(CArray<unsigned short> const & a0, CArray<CArray<long> > const & a1, CArray<CArray<unsigned short> > const & a2, CArray<unsigned short> const & a3, CArray<CArray<unsigned short> > const & a4, CArray<unsigned short> & a5);  friend int __cdecl ::main(); };
namespace std { template<> class vector<long, std::allocator<long> > { public: std::vector<long, std::allocator<long> > & operator=(std::vector<long, std::allocator<long> > const & a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class vector<C3DTriangle2, std::allocator<C3DTriangle2> > { protected: void _M_insert_overflow(C3DTriangle2 * a0, C3DTriangle2 const & a1, std::__false_type const & a2, unsigned int a3, bool a4);  friend int __cdecl ::main(); }; }
std::vector<long, std::allocator<long> > & std::vector<long, std::allocator<long> >::operator=(std::vector<long, std::allocator<long> > const & a0) { long* f = *(long**)&a0; long* e = ((long**)&a0)[1]; long** t = (long**)this; if (t[0]) free(t[0]); t[0] = (long*)malloc((char*)e - (char*)f + 4); memcpy(t[0], f, (char*)e - (char*)f); t[1] = t[2] = t[0] + (e - f); return *this; }
namespace std { template <class A0, class A1> bool * __fastcall __uninitialized_copy(bool * a0, bool * a1, bool * a2, std::__true_type const & a3); }
namespace std { template<> bool * __fastcall __uninitialized_copy<bool *, bool *>(bool * a0, bool * a1, bool * a2, std::__true_type const & a3) { while (a0 != a1) *a2++ = *a0++; return a2; } }
void std::vector<C3DTriangle2, std::allocator<C3DTriangle2> >::_M_insert_overflow(C3DTriangle2 * a0, C3DTriangle2 const & a1, std::__false_type const & a2, unsigned int a3, bool a4) { u16** t = (u16**)this; int n = (t[1] - t[0]) / 3, at = ((u16*)a0 - t[0]) / 3; u16* p = (u16*)malloc((n + a3) * 12 + 6); memcpy(p, t[0], at * 6); for (unsigned i = 0; i < a3; ++i) memcpy(p + (at + i) * 3, &a1, 6); memcpy(p + (at + a3) * 3, t[0] + at * 3, (n - at) * 6); if (t[0]) free(t[0]); t[0] = p; t[1] = p + (n + a3) * 3; t[2] = p + (n + a3) * 6; }
void __cdecl operator delete(void * a0) { free(a0); }
int main()
{
    CTriangleStripifier2* s = (CTriangleStripifier2*)g_self; int cut = 0, full = 0; for (int k = 0; k < 120; ++k) {
        SMesh m = Field(2 + Rnd(9), 2 + Rnd(9), k & 1 ? 9 : 0); if (!m.Tris) continue; int start = Rnd(m.Verts), i, r, n = 0, lay[121], size[121], count = 0; if (m.Links[start].First == m.Links[start].End) continue; for (i = 0; i < m.Verts; ++i) lay[i] = 0xffff; lay[start] = 0; u16 list[121], want[121]; SArray ring[122]; list[0] = (u16)start; n = 1; int from = 0;
        for (r = 0; from < n; ++r) { int to = n; ring[r] = Words(list + from, to - from); size[r] = to - from; for (i = from; i < to; ++i) for (int j = 0; j < Count(m.Links[list[i]]); ++j) { int o = At(m.Links[list[i]], j); if (lay[o] == 0xffff) { lay[o] = r + 1; list[n++] = (u16)o; } } from = to; }
        u16 map[121]; for (i = 0; i < m.Verts; ++i) map[i] = (u16)lay[i]; SArray vr = Words(map, m.Verts), rings; rings.First = (char*)ring; ring[r] = Empty(); rings.End = rings.Cap = (char*)(ring + r + (k >> 2 & 1)); int w = Wanted(m, lay, ring, size, r, want); u16 junk[3] = { 9, 9, 9 }; SArray dest = k & 2 ? Words(junk, 3) : Empty();
        (Mix(), s)->BuildCacheOptimizedVertexList(CU(m.Index), PM(m), LM(m), CU(vr), CRINGS(rings), U(dest)); CHECK(Same(dest, want, w)); CHECK(dest.Cap >= dest.End && dest.Cap - dest.First <= 4 * w + 6); ++(w < n ? cut : full); for (i = 0; i < r; ++i) count += size[i]; CHECK(count == n);
    }
    CHECK(cut > 10 && full > 10);
    // a vertex of the next ring without a neighbour ends the look ahead
    { static const u16 tri[3] = { 0, 1, 2 }, count[4] = { 0, 1, 2, 9 }; SMesh m = Mesh(tri, 1); m.Links[2].End = m.Links[2].Cap = m.Links[2].First; SArray ring[3], vr = Words(count, 3), dest = Empty(), rings; for (int r = 0; r < 3; ++r) ring[r] = Words(count + r, 1); rings.First = (char*)ring; rings.End = rings.Cap = (char*)(ring + 3); (Mix(), s)->BuildCacheOptimizedVertexList(CU(m.Index), PM(m), LM(m), CU(vr), CRINGS(rings), U(dest)); CHECK(Same(dest, count, 3)); }
    if (g_bad) { printf("00f3ba70 FAIL\n"); return 1; }
    printf("00f3ba70_TEST PASS\n");
    return 0;
}
