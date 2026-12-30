// Behaviour test of 0x00F3E120, run on the object of the row: the vertex from which the best section can be made; a vertex that its triangles go round on all sides is only taken when nothing else gives a section
#define ROW "00f3e120"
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
// do the triangles go round the vertex on all sides: every neighbour stands once behind it and once before it
static bool Round(const SMesh& m, int v) { for (int i = 0; i < Count(m.Links[v]); ++i) { int a = 0, b = 0, o = At(m.Links[v], i); for (int j = 0; j < m.Tris * 3; ++j) if (At(m.Index, j) == v) { a += At(m.Index, j / 3 * 3 + (j + 1) % 3) == o; b += At(m.Index, j / 3 * 3 + (j + 2) % 3) == o; } if (a != 1 || b != 1) return false; } return true; }
// the section from every start, made with the three functions of the unit that have tests of their own
#define SCORES(m) float sc[200]; for (int sv = 0; sv < (m).Verts; ++sv) if (Count((m).Polys[sv])) { SArray vr = Empty(), vp = Empty(), rings = Empty(), list = Empty(); s->BuildRings(sv, CU((m).Index), PM(m), LM(m), U(vr), U(vp), RINGS(rings)); s->BuildCacheOptimizedVertexList(CU((m).Index), PM(m), LM(m), CU(vr), CRINGS(rings), U(list)); sc[sv] = s->CalcSectionScore(CU(list), CU((m).Index), PM(m)); }
class CTriangleStripifier2;
template <class> class CArray;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { struct __true_type; }
class C3DTriangle2;
namespace std { struct __false_type; }
class CTriangleStripifier2 { private: long FindBestStartVertex(CArray<unsigned short> const & a0, CArray<CArray<long> > const & a1, CArray<CArray<unsigned short> > const & a2); private: void BuildRings(long a0, CArray<unsigned short> const & a1, CArray<CArray<long> > const & a2, CArray<CArray<unsigned short> > const & a3, CArray<unsigned short> & a4, CArray<unsigned short> & a5, CArray<CArray<unsigned short> > & a6); private: void BuildCacheOptimizedVertexList(CArray<unsigned short> const & a0, CArray<CArray<long> > const & a1, CArray<CArray<unsigned short> > const & a2, CArray<unsigned short> const & a3, CArray<CArray<unsigned short> > const & a4, CArray<unsigned short> & a5); private: float CalcSectionScore(CArray<unsigned short> const & a0, CArray<unsigned short> const & a1, CArray<CArray<long> > const & a2);  friend int __cdecl ::main(); };
namespace std { template<> class vector<long, std::allocator<long> > { public: std::vector<long, std::allocator<long> > & operator=(std::vector<long, std::allocator<long> > const & a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class vector<C3DTriangle2, std::allocator<C3DTriangle2> > { protected: void _M_insert_overflow(C3DTriangle2 * a0, C3DTriangle2 const & a1, std::__false_type const & a2, unsigned int a3, bool a4);  friend int __cdecl ::main(); }; }
std::vector<long, std::allocator<long> > & std::vector<long, std::allocator<long> >::operator=(std::vector<long, std::allocator<long> > const & a0) { long* f = *(long**)&a0; long* e = ((long**)&a0)[1]; long** t = (long**)this; if (t[0]) free(t[0]); t[0] = (long*)malloc((char*)e - (char*)f + 4); memcpy(t[0], f, (char*)e - (char*)f); t[1] = t[2] = t[0] + (e - f); return *this; }
namespace std { template <class A0, class A1> bool * __fastcall __uninitialized_copy(bool * a0, bool * a1, bool * a2, std::__true_type const & a3); }
namespace std { template<> bool * __fastcall __uninitialized_copy<bool *, bool *>(bool * a0, bool * a1, bool * a2, std::__true_type const & a3) { while (a0 != a1) *a2++ = *a0++; return a2; } }
void std::vector<C3DTriangle2, std::allocator<C3DTriangle2> >::_M_insert_overflow(C3DTriangle2 * a0, C3DTriangle2 const & a1, std::__false_type const & a2, unsigned int a3, bool a4) { u16** t = (u16**)this; int n = (t[1] - t[0]) / 3, at = ((u16*)a0 - t[0]) / 3; u16* p = (u16*)malloc((n + a3) * 12 + 6); memcpy(p, t[0], at * 6); for (unsigned i = 0; i < a3; ++i) memcpy(p + (at + i) * 3, &a1, 6); memcpy(p + (at + a3) * 3, t[0] + at * 3, (n - at) * 6); if (t[0]) free(t[0]); t[0] = p; t[1] = p + (n + a3) * 3; t[2] = p + (n + a3) * 6; }
void __cdecl operator delete(void * a0) { free(a0); }
int main()
{
    CTriangleStripifier2* s = (CTriangleStripifier2*)g_self; int closed = 0, open = 0; for (int k = 0; k < 60; ++k) {
        SMesh m = k % 5 == 4 ? Tyre(3 + Rnd(10), 3 + Rnd(9), Rnd(3)) : k % 3 ? Field(1 + Rnd(8), 1 + Rnd(8), k & 1 ? 9 : 0) : Field(13, 13 - Rnd(2), k & 1 ? 30 : 0); if (!m.Tris) continue; SCORES(m); float best = 0; int want = -1; for (int pass = 0; pass < 2 && want < 0; ++pass) for (int v = 0; v < m.Verts; ++v) { if (!Count(m.Polys[v])) continue; if (!pass && Round(m, v)) { ++closed; continue; } float got = sc[v]; if (got > best) { best = got; want = v; } if (best == 1.0e30f) break; }
        CHECK(want >= 0); open += want > 0; CHECK((Mix(), s)->FindBestStartVertex(CU(m.Index), PM(m), LM(m)) == want);
    }
    CHECK(closed > 20); CHECK(open > 0); { SMesh m = Mesh(g_fan, 6); CHECK((Mix(), s)->FindBestStartVertex(CU(m.Index), PM(m), LM(m)) == 1); }
    // neighbours that do not lead round a triangle: no start gives a polygon, and the first vertex that has one is the answer
    { static const u16 tri[3] = { 1, 2, 3 }, next[4] = { 0, 2, 1, 3 }; SMesh m = Mesh(tri, 1); for (int v = 1; v < 4; ++v) m.Links[v] = Words(next + v, 1); CHECK((Mix(), s)->FindBestStartVertex(CU(m.Index), PM(m), LM(m)) == 1); SMesh none = Mesh(tri, 0); CHECK((Mix(), s)->FindBestStartVertex(CU(none.Index), PM(none), LM(none)) == -1); }
    // every vertex of a closed body has its triangles on all sides
    { static const u16 body[12] = { 1, 2, 3, 1, 3, 4, 1, 4, 2, 2, 4, 3 }; SMesh m = Mesh(body, 4); for (int v = 1; v < 5; ++v) CHECK(Round(m, v)); CHECK((Mix(), s)->FindBestStartVertex(CU(m.Index), PM(m), LM(m)) == 1); }
    // a star: its middle has far more neighbours than the memory holds
    { u16 t[120]; for (int i = 0; i < 40; ++i) { t[i * 3] = (u16)(i + 5); t[i * 3 + 1] = 4; t[i * 3 + 2] = (u16)(60 + i); } SMesh m = Mesh(t, 40); SCORES(m); int want = 4; for (int v = 4; v < m.Verts; ++v) if (Count(m.Polys[v]) && sc[v] > sc[want]) want = v; CHECK((Mix(), s)->FindBestStartVertex(CU(m.Index), PM(m), LM(m)) == want); }
    if (g_bad) { printf("00f3e120 FAIL\n"); return 1; }
    printf("00f3e120_TEST PASS\n");
    return 0;
}
