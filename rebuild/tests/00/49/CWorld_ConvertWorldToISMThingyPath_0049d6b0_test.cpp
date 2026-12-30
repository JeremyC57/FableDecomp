// Behaviour test of 0x0049D6B0, run on the object of the row: directory, name without its path and one of four endings, by the two marks
#define ROW "0049d6b0"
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
static unsigned short g_text[16][40]; static int g_texts;
static const unsigned short* Join(const unsigned short* a, const unsigned short* b) { unsigned short* o = g_text[g_texts++ & 15]; unsigned short* p = o; while (*a) *p++ = *a++; while (*b) *p++ = *b++; *p = 0; return o; }
static bool Same(const unsigned short* a, const unsigned short* b) { while (*a && *a == *b) ++a, ++b; return *a == *b; }
class CWorld;
class CWideString;
class CAFile;
class CWorld { public: CWideString ConvertWorldToISMThingyPath(CWideString const & a0, bool a1, bool a2) const;  friend int __cdecl ::main(); };
class CWideString { public: CWideString(CWideString const & a0); public: ~CWideString(); public: CWideString const & operator=(CWideString const & a0); public: CWideString();  public: const unsigned short* p; CWideString(const unsigned short* text) : p(text) { ++g_live; } friend int __cdecl ::main(); };
class CAFile { public: static void __fastcall SplitPath(CWideString const & a0, CWideString * a1, CWideString * a2, CWideString * a3, CWideString * a4);  friend int __cdecl ::main(); };
CWideString::CWideString(CWideString const & a0) { p = a0.p; ++g_live; }
CWideString::~CWideString() { --g_live; }
CWideString const & CWideString::operator=(CWideString const & a0) { p = a0.p; return *this; }
CWideString __fastcall operator+(CWideString const & a0, unsigned short const * a1) { return CWideString(Join(a0.p, a1)); }
CWideString __fastcall operator+(CWideString const & a0, CWideString const & a1) { return CWideString(Join(a0.p, a1.p)); }
namespace NResourceDirectoryNames { CWideString __fastcall GetStaticMapDir() { return CWideString(L"Maps\\"); } }
void __fastcall CAFile::SplitPath(CWideString const & a0, CWideString * a1, CWideString * a2, CWideString * a3, CWideString * a4) { Did('p', (long)a0.p, (long)a1, (long)a2, (long)a4); a3->p = L"Oakvale"; }
CWideString::CWideString() { p = L""; ++g_live; }
bool g_bRuntimeLevelFiles;
int main()
{
    CWorld* world = 0; static const unsigned short* const want[4] = { L"Maps\\Oakvale.ism", L"Maps\\Oakvale_XB.ism", L"Maps\\Oakvale_RT.ism", L"Maps\\Oakvale_RT_XB.ism" };
    { CWideString in(L"x\\Oakvale.wld"); for (int i = 0; i < 4; ++i) { { CWideString s = world->ConvertWorldToISMThingyPath(in, (i & 1) != 0, i > 1); CHECK(Same(s.p, want[i])); } WAS 'p', (long)in.p); END; CHECK(g_live == 1); } }
    CHECK(g_live == 0);
    if (g_bad) { printf("0049d6b0 FAIL\n"); return 1; }
    printf("0049d6b0_TEST PASS\n");
    return 0;
}
