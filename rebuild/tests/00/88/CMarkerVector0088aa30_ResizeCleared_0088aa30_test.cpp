// Behaviour test of 0x0088AA30, run on the object of the row: a longer list gets empty days at its end, a shorter one loses its last days
#define ROW "0088aa30"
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
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace NEnvironmentInternal { class CBlendedEnvironmentTheme; }
namespace std { template<> class vector<NEnvironmentInternal::CEnvironmentThemeSetDay, std::allocator<NEnvironmentInternal::CEnvironmentThemeSetDay> > { public: void resize(unsigned int a0);  friend int __cdecl ::main(); }; }
namespace NEnvironmentInternal { class CBlendedEnvironmentTheme { public: NEnvironmentInternal::CBlendedEnvironmentTheme & operator=(NEnvironmentInternal::CBlendedEnvironmentTheme const & a0); public: CBlendedEnvironmentTheme(NEnvironmentInternal::CBlendedEnvironmentTheme const & a0);  friend int __cdecl ::main(); }; }
NEnvironmentInternal::CBlendedEnvironmentTheme & NEnvironmentInternal::CBlendedEnvironmentTheme::operator=(NEnvironmentInternal::CBlendedEnvironmentTheme const & a0) { memcpy(this, &a0, 500); return *this; }
NEnvironmentInternal::CBlendedEnvironmentTheme::CBlendedEnvironmentTheme(NEnvironmentInternal::CBlendedEnvironmentTheme const & a0) { memcpy(this, &a0, 500); }
void __cdecl operator delete(void * a0) { free(a0); }
int main()
{
    SDay* d = (SDay*)malloc(12 * 4); for (int i = 0; i < 3; ++i) d[i] = Day(i + 1, i + 1, 100 * i + 100); SDay v; v.First = (char*)d; v.End = (char*)(d + 3); v.Cap = (char*)(d + 4); typedef std::vector<NEnvironmentInternal::CEnvironmentThemeSetDay, std::allocator<NEnvironmentInternal::CEnvironmentThemeSetDay> > V;
    (Dirty(), ((V*)&v))->resize(4); CHECK(v.First == (char*)d && v.End == (char*)(d + 4) && d[3].First == 0 && d[3].End == 0 && d[3].Cap == 0); (Dirty(), ((V*)&v))->resize(6); d = (SDay*)v.First; CHECK(v.End == (char*)(d + 6) && v.Cap == (char*)(d + 8)); for (int k = 0; k < 6; ++k) CHECK(k < 3 ? Same(d[k], k + 1, 100 * k + 100) : d[k].First == 0 && d[k].End == 0);
    (Dirty(), ((V*)&v))->resize(2); CHECK(v.First == (char*)d && v.End == (char*)(d + 2) && Same(d[0], 1, 100) && Same(d[1], 2, 200)); (Dirty(), ((V*)&v))->resize(2); CHECK(v.End == (char*)(d + 2)); (Dirty(), ((V*)&v))->resize(0); CHECK(v.First == (char*)d && v.End == v.First);
    if (g_bad) { printf("0088aa30 FAIL\n"); return 1; }
    printf("0088aa30_TEST PASS\n");
    return 0;
}
