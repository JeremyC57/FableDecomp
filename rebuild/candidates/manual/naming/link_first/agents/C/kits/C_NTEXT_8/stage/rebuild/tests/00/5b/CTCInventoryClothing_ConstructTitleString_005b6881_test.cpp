// Behaviour test of 0x005B6881, run on the object of the row: the title gets the text of the bank, a space and the number of the armour
#define ROW "005b6881"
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
class CTCInventoryClothing;
class CWideString;
class CMainGameComponent;
class CCharString;
namespace NGameText { class CDataBank; }
class CTCInventoryClothing { public: void ConstructTitleString(CWideString & a0); public: long GetCurrentTotalArmorValue() const;  friend int __cdecl ::main(); };
class CWideString { public: CWideString(unsigned short const * a0); public: ~CWideString(); public: CWideString const & operator+=(CWideString const & a0);  public: const unsigned short* p;  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static CMainGameComponent * PMainGameComponent;  public: static void Set(CMainGameComponent* component) { PMainGameComponent = component; }  friend int __cdecl ::main(); };
class CCharString { public: ~CCharString(); public: CCharString(char const * a0, long a1);  public: long Id;  friend int __cdecl ::main(); };
namespace NGameText { class CDataBank { public: CWideString const GetTextBySymbol(CCharString const & a0) const;  friend int __cdecl ::main(); }; }
CMainGameComponent * CMainGameComponent::PMainGameComponent;
CWideString __fastcall GFIntToWideString(long a0) { Did('i', a0); return CWideString(L"42"); }
long CTCInventoryClothing::GetCurrentTotalArmorValue() const { Did('v', (long)this); return 42; }
CWideString::CWideString(unsigned short const * a0) { p = a0; ++g_live; }
CCharString::~CCharString() { Did('~', Id); }
CWideString::~CWideString() { --g_live; }
CWideString const & CWideString::operator+=(CWideString const & a0) { p = Join(p, a0.p); return *this; }
CWideString const NGameText::CDataBank::GetTextBySymbol(CCharString const & a0) const { Did('b', (long)this, a0.Id); return CWideString(L"Armour"); }
CCharString::CCharString(char const * a0, long a1) { Id = 7; Did('s', a1); CHECK(!strcmp(a0, "TEXT_GUI_MENU_CLOTHING_TOTAL_ARMOUR")); }
int main()
{
    static long component[0x20 / 4]; component[0x14 / 4] = 0x70; CMainGameComponent::Set((CMainGameComponent*)component);
    { CWideString title(L"T:"); ((CTCInventoryClothing*)0x71)->ConstructTitleString(title); CHECK(Same(title.p, L"T:Armour 42")); CHECK(g_live == 1); } WAS 's', -1); WAS 'b', 0x70, 7); WAS '~', 7); WAS 'v', 0x71); WAS 'i', 42); END; CHECK(g_live == 0);
    if (g_bad) { printf("005b6881 FAIL\n"); return 1; }
    printf("005b6881_TEST PASS\n");
    return 0;
}
