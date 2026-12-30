// Behaviour test of 0x00594FDB, run on the object of the row: the texts of the first group, the key of the registry when it has one, the texts of the second group, an empty line after each; every counted entry is given back
#define ROW "00594fdb"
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
static long g_tag[2], g_group[2][13], g_entry[4][2]; static const unsigned short* g_key = L"";
static void __fastcall Delete(void* self, int) { Did('D', (long)self); }
namespace NUISystem { class CFrontEndManager; }
class CWideString;
class CNewFrontendGameComponent;
class CSystemRegistry;
namespace NGameText { class CTextEntry; }
namespace NGameText { class CDataBank; }
template <class> class CIVCountedPointer;
namespace NGameText { class CGroupEntry; }
class CCharString;
class CBankFile;
namespace NUISystem { class CFrontEndManager { protected: CWideString GenerateAboutMessage() const;  friend int __cdecl ::main(); }; }
class CWideString { public: CWideString(CWideString const & a0); public: long GetLength() const; public: CWideString(unsigned short const * a0); public: CWideString const & operator+=(unsigned short const * a0); public: ~CWideString(); public: CWideString const & operator+=(CWideString const & a0); public: CWideString();  public: const unsigned short* p;  friend int __cdecl ::main(); };
class CNewFrontendGameComponent { private: static CNewFrontendGameComponent * m_pNewFrontendGameComponent;  public: static void Set(CNewFrontendGameComponent* component) { m_pNewFrontendGameComponent = component; }  friend int __cdecl ::main(); };
class CSystemRegistry { public: ~CSystemRegistry(); public: CWideString GetString(CWideString const & a0, CWideString const & a1) const; public: CSystemRegistry(CWideString const & a0, long a1); public: static CWideString const PID_KEY_NAME; public: static CWideString const GAME_LOCAL_MACHINE_REG_KEY;  public: long Keys[2];  friend int __cdecl ::main(); };
namespace NGameText { class CTextEntry { public: CWideString GetText() const;  friend int __cdecl ::main(); }; }
namespace NGameText { class CDataBank { public: CIVCountedPointer<NGameText::CTextEntry const> GetPTextEntry(unsigned long a0, bool a1) const; public: CIVCountedPointer<NGameText::CGroupEntry const> GetPGroupEntry(unsigned long a0, bool a1) const;  friend int __cdecl ::main(); }; }
template<> class CIVCountedPointer<NGameText::CTextEntry const> {  public: void* Object; CIVCountedPointer(void* object) : Object(object) { } CIVCountedPointer(const CIVCountedPointer& other) : Object(other.Object) { CHECK(!"copied"); }  friend int __cdecl ::main(); };
template<> class CIVCountedPointer<NGameText::CGroupEntry const> {  public: void* Object; CIVCountedPointer(void* object) : Object(object) { } CIVCountedPointer(const CIVCountedPointer& other) : Object(other.Object) { CHECK(!"copied"); }  friend int __cdecl ::main(); };
class CCharString { public: ~CCharString(); public: unsigned long GetCRC() const; public: CCharString(char const * a0, long a1);  public: long Id;  friend int __cdecl ::main(); };
class CBankFile { public: unsigned long FindIndexBySymbolCRC(unsigned long a0) const;  friend int __cdecl ::main(); };
CNewFrontendGameComponent * CNewFrontendGameComponent::m_pNewFrontendGameComponent;
CSystemRegistry::~CSystemRegistry() { Did('q'); }
CWideString::CWideString(CWideString const & a0) { p = a0.p; ++g_live; }
long CWideString::GetLength() const { long n = 0; while (p[n]) ++n; return n; }
CWideString CSystemRegistry::GetString(CWideString const & a0, CWideString const & a1) const { Did('k', a0.p[0], a1.p[0]); return CWideString(g_key); }
CWideString const CSystemRegistry::PID_KEY_NAME(L"\x82");
CWideString::CWideString(unsigned short const * a0) { p = a0; ++g_live; }
CSystemRegistry::CSystemRegistry(CWideString const & a0, long a1) { Did('r', a0.p[0], a1); }
CWideString const CSystemRegistry::GAME_LOCAL_MACHINE_REG_KEY(L"\x81");
CWideString const & CWideString::operator+=(unsigned short const * a0) { p = Join(p, a0); return *this; }
CWideString::~CWideString() { --g_live; }
CWideString const & CWideString::operator+=(CWideString const & a0) { p = Join(p, a0.p); return *this; }
CWideString NGameText::CTextEntry::GetText() const { long n = ((long)this - (long)g_entry) / 8; Did('x', n); return CWideString(n == 1 ? L"one" : n == 2 ? L"two" : L"three"); }
CIVCountedPointer<NGameText::CTextEntry const> NGameText::CDataBank::GetPTextEntry(unsigned long a0, bool a1) const { Did('t', (long)this, a0, a1); return CIVCountedPointer<const NGameText::CTextEntry>(g_entry[a0]); }
CIVCountedPointer<NGameText::CGroupEntry const> NGameText::CDataBank::GetPGroupEntry(unsigned long a0, bool a1) const { Did('g', (long)this, a0, a1); return CIVCountedPointer<const NGameText::CGroupEntry>(g_group[a0 - 11]); }
CCharString::~CCharString() { Did('~', Id); }
unsigned long CBankFile::FindIndexBySymbolCRC(unsigned long a0) const { Did('f', (long)this, a0); return g_tag[a0 - 0x101]; }
unsigned long CCharString::GetCRC() const { Did('c', Id); return 0x100 + Id; }
CCharString::CCharString(char const * a0, long a1) { Id = a0[strlen(a0) - 1] - '0'; Did('s', a1); CHECK(!strncmp(a0, "TEXT_GUI_MENU_ABOUT_MESSAGE_PART_", 33) && strlen(a0) == 34); }
CWideString::CWideString() { p = L""; ++g_live; }
int main()
{
    int live = g_live;   // the two constant strings of the registry
    static long component[0x70 / 4]; static void* table[2] = { 0, (void*)Delete }; int i; component[0x60 / 4] = 0x70; CNewFrontendGameComponent::Set((CNewFrontendGameComponent*)component); static long first[2] = { 1, 2 }, second[1] = { 3 };
    memset(g_group, 0, sizeof g_group); for (i = 0; i < 2; ++i) { g_group[i][0] = (long)table; g_group[i][1] = 2; } g_group[0][7] = (long)first; g_group[0][8] = (long)(first + 2); g_group[1][7] = (long)second; g_group[1][8] = (long)(second + 1); for (i = 0; i < 4; ++i) { g_entry[i][0] = (long)table; g_entry[i][1] = 1; }
#define TEXT(want) { CWideString s = p->GenerateAboutMessage(); CHECK(Same(s.p, want)); CHECK(g_live == live + 1); } CHECK(g_live == live)
#define SYMBOL(n) WAS 's', -1); WAS 'c', n); WAS 'f', 0x70, 0x100 + n)
#define ENTRY(n) WAS 't', 0x70, n, 1); WAS 'x', n); WAS 'D', (long)g_entry[n])
#define REGISTRY WAS 'r', 0x81, 1); WAS 'k', 0x82, 0)
    const NUISystem::CFrontEndManager* p = 0; TEXT(L""); SYMBOL(1); WAS '~', 1); REGISTRY; SYMBOL(2); WAS '~', 2); WAS 'q'); END;
    g_tag[0] = 11; g_tag[1] = 12; g_key = L"KEY"; for (i = 0; i < 4; ++i) g_entry[i][1] = 1; TEXT(L"one\n\ntwo\n\nKEY\n\nthree\n\n");
    SYMBOL(1); WAS '~', 1); WAS 'g', 0x70, 11, 1); ENTRY(1); ENTRY(2); REGISTRY; SYMBOL(2); WAS '~', 2); WAS 'g', 0x70, 12, 1); ENTRY(3); WAS 'q'); END; CHECK(g_group[0][1] == 1 && g_group[1][1] == 1);
    g_tag[0] = -1; g_key = L""; g_entry[3][1] = 2; TEXT(L"three\n\n"); SYMBOL(1); WAS '~', 1); REGISTRY; SYMBOL(2); WAS '~', 2); WAS 'g', 0x70, 12, 1); WAS 'D', (long)g_group[1]); WAS 't', 0x70, 3, 1); WAS 'x', 3); WAS 'q'); END; CHECK(g_entry[3][1] == 1 && g_group[1][1] == 0);
    g_tag[0] = 11; g_tag[1] = -1; g_group[0][1] = 1; g_entry[1][1] = g_entry[2][1] = 1; TEXT(L"one\n\ntwo\n\n"); SYMBOL(1); WAS '~', 1); WAS 'g', 0x70, 11, 1); WAS 'D', (long)g_group[0]); ENTRY(1); ENTRY(2); REGISTRY; SYMBOL(2); WAS '~', 2); WAS 'q'); END; CHECK(g_group[0][1] == 0);
    if (g_bad) { printf("00594fdb FAIL\n"); return 1; }
    printf("00594fdb_TEST PASS\n");
    return 0;
}
