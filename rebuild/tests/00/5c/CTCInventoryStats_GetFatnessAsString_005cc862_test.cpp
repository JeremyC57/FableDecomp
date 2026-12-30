// Behaviour test of 0x005CC862, run on the object of the row: the five bands with their edges on both sides, and the text for a value that is no number
#define ROW "005cc862"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
// The stack below the caller is filled before each call, so that a start value that gets lost is seen.
static unsigned char g_fill = 0x5a;
static void FillStack() { unsigned char stack[0x800]; memset(stack, g_fill, sizeof stack); }
static void (*Fill)() = FillStack;
#define CHECK(c) do { Fill(); if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define FILL Fill()
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
// slot 1 of a counted object: called when the last reference goes
static void __fastcall Gone(void* self, int) { Did('r', (long)self); }
static void* g_counted[2] = { 0, (void*)Gone };
static char g_text[64]; static wchar_t g_wide[64];
class CTCInventoryStats;
class CWideString;
class CMainGameComponent;
class CCharString;
namespace NGameText { class CDataBank; }
class CTCInventoryStats { public: CWideString GetFatnessAsString(float a0);  friend int __cdecl ::main(); };
class CWideString { public: CWideString(unsigned short const * a0);  public: long v; CWideString(int value, int) : v(value) { } friend int __cdecl ::main(); };
class CMainGameComponent { protected: static CMainGameComponent * PMainGameComponent;  friend int __cdecl ::main(); };
class CCharString { public: ~CCharString(); public: CCharString(char const * a0, long a1);  public: long v; static int Live; CCharString(long value, int) : v(value) { ++Live; } CCharString(const CCharString& o) : v(o.v) { ++Live; } friend int __cdecl ::main(); };
namespace NGameText { class CDataBank { public: CWideString const GetTextBySymbol(CCharString const & a0) const;  friend int __cdecl ::main(); }; }
CMainGameComponent * CMainGameComponent::PMainGameComponent;
CWideString::CWideString(unsigned short const * a0) { v = 2; wcscpy(g_wide, a0); }
CCharString::~CCharString() { --Live; }
CWideString const NGameText::CDataBank::GetTextBySymbol(CCharString const & a0) const { if ((long)this != 0x4400) ++g_bad; strcpy(g_text, (char*)a0.v); return CWideString(1, 0); }
CCharString __fastcall operator+(CCharString const & a0, CCharString const & a1) { if (strcmp((char*)a0.v, "TEXT_GUI_STATS_LABEL_")) ++g_bad; return CCharString(a1.v, 0); }
CCharString::CCharString(char const * a0, long a1) { v = (long)a0; ++Live; if (a1 != -1) ++g_bad; }
int CCharString::Live;
int main()
{
    g_read = g_did = 0;
    static long game[8]; game[5] = 0x4400; CMainGameComponent::PMainGameComponent = (CMainGameComponent*)game; struct { double From; const char* Name; } bands[5] = { { -1000, "FATNESS1" }, { 0.2, "FATNESS2" }, { 0.4, "FATNESS3" }, { 0.6, "FATNESS4" }, { 0.8, "FATNESS5" } };
    for (int i = 0; i < 5; ++i) for (int k = 0; k < 3; ++k) {
        float f = (float)bands[i].From; if (f < bands[i].From) ++*(long*)&f; if (k == 1) { if (i == 4) f = 1000; else { f = (float)bands[i + 1].From; if (f >= bands[i + 1].From) --*(long*)&f; } } if (k == 2) f = (float)(bands[i].From + 0.1);
        g_text[0] = 0; CWideString s = ((CTCInventoryStats*)0x10)->GetFatnessAsString(f); CHECK(s.v == 1 && !strcmp(g_text, bands[i].Name)); CHECK(CCharString::Live == 0);
    }
    long nan = 0x7fc00000; CWideString s = ((CTCInventoryStats*)0x10)->GetFatnessAsString(*(float*)&nan); CHECK(s.v == 2 && !wcscmp(g_wide, L"Unbelievably Fat")); CHECK(CCharString::Live == 0);
    if (g_bad) { printf("005cc862 FAIL\n"); return 1; }
    printf("005cc862_TEST PASS\n");
    return 0;
}
