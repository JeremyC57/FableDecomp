// Behaviour test of 0x0088A5E0, run on the object of the row: every day takes the themes of its partner, the first one first; the end of the copies comes back
#define ROW "0088a5e0"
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
// a day is a list {first, end, end of the block} of blended themes with 500 bytes each; the tests mark one word of them
struct SDay { char* First; char* End; char* Cap; }; static SDay Day(int themes, int room, long mark) { SDay d; d.First = room ? (char*)calloc(room, 500) : 0; d.End = d.First + themes * 500; d.Cap = d.First + room * 500; for (int i = 0; i < themes; ++i) *(long*)(d.First + i * 500 + 0x1f0) = mark + i; return d; }
static bool Same(const SDay& d, int themes, long mark) { if (d.End - d.First != themes * 500) return false; for (int i = 0; i < themes; ++i) if (*(long*)(d.First + i * 500 + 0x1f0) != mark + i) return false; return true; }
namespace NEnvironmentInternal { class CEnvironmentThemeSetDay; }
namespace std { struct random_access_iterator_tag; }
namespace NEnvironmentInternal { class CBlendedEnvironmentTheme; }
namespace std { struct random_access_iterator_tag {  public: long v; friend int __cdecl ::main(); }; }
namespace NEnvironmentInternal { class CBlendedEnvironmentTheme { public: NEnvironmentInternal::CBlendedEnvironmentTheme & operator=(NEnvironmentInternal::CBlendedEnvironmentTheme const & a0); public: CBlendedEnvironmentTheme(NEnvironmentInternal::CBlendedEnvironmentTheme const & a0);  friend int __cdecl ::main(); }; }
namespace std { template <class A0, class A1, class A2> NEnvironmentInternal::CEnvironmentThemeSetDay * __fastcall __copy(NEnvironmentInternal::CEnvironmentThemeSetDay * a0, NEnvironmentInternal::CEnvironmentThemeSetDay * a1, NEnvironmentInternal::CEnvironmentThemeSetDay * a2, std::random_access_iterator_tag const & a3, int * a4); }
NEnvironmentInternal::CBlendedEnvironmentTheme & NEnvironmentInternal::CBlendedEnvironmentTheme::operator=(NEnvironmentInternal::CBlendedEnvironmentTheme const & a0) { memcpy(this, &a0, 500); return *this; }
NEnvironmentInternal::CBlendedEnvironmentTheme::CBlendedEnvironmentTheme(NEnvironmentInternal::CBlendedEnvironmentTheme const & a0) { memcpy(this, &a0, 500); }
void __cdecl operator delete(void * a0) { free(a0); }
int main()
{
    static const int have[4] = { 0, 1, 3, 2 }, get[4] = { 2, 0, 1, 2 }; SDay from[4], to[5]; for (int i = 0; i < 4; ++i) { from[i] = Day(get[i], get[i], 100 * i + 100); to[i] = Day(have[i], have[i], 7); } to[4] = Day(1, 1, 55); typedef NEnvironmentInternal::CEnvironmentThemeSetDay* P; std::random_access_iterator_tag tag;
    CHECK((void*)(Dirty(), std::__copy<P, P, int>((P)from, (P)(from + 4), (P)to, tag, (int*)0)) == to + 4); for (int k = 0; k < 4; ++k) { CHECK(Same(to[k], get[k], 100 * k + 100) && Same(from[k], get[k], 100 * k + 100)); CHECK(!get[k] || to[k].First != from[k].First); } CHECK(Same(to[4], 1, 55)); CHECK((void*)(Dirty(), std::__copy<P, P, int>((P)from, (P)from, (P)(to + 4), tag, (int*)0)) == to + 4 && Same(to[4], 1, 55));
    // one place forward over itself, as erase does it
    CHECK((void*)(Dirty(), std::__copy<P, P, int>((P)(from + 1), (P)(from + 4), (P)from, tag, (int*)0)) == from + 3); CHECK(Same(from[0], 0, 0) && Same(from[1], 1, 300) && Same(from[2], 2, 400) && Same(from[3], 2, 400));
    if (g_bad) { printf("0088a5e0 FAIL\n"); return 1; }
    printf("0088a5e0_TEST PASS\n");
    return 0;
}
