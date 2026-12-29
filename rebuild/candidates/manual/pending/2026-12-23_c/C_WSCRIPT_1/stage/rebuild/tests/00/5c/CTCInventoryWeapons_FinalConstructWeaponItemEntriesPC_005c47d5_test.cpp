// Behaviour test of 0x005C47D5, run on the object of the row: for every weapon of the list: the entry to wield it, its own entry, the icon and the default place when it is the one in use, and the five actions with their parameters; the list, the names of the entries and the owners are right at the end
#define ROW "005c47d5"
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
#include <stdarg.h>
static void __cdecl None() { printf("%s: an entry of the table that is not expected\n", ROW); fflush(stdout); exit(1); }
static long g_ret[0x100];                                                                        // the answer of an entry
template <int S> static long __fastcall V0(void* self, int) { Did('v', (long)self, S); return g_ret[S]; }
template <int S> static long __fastcall V1(void* self, int, long a) { Did('v', (long)self, S, a); return g_ret[S]; }
template <int S> static long __fastcall V2(void* self, int, long a, long b) { Did('v', (long)self, S, a, b); return g_ret[S]; }
template <int S> static long __fastcall V4(void* self, int, long a, long b, long c, long d) { Did('v', (long)self, S, a, b); Did('+', c, d); return g_ret[S]; }
template <int S> static long __fastcall V5(void* self, int, long a, long b, long c, long d, long e) { Did('v', (long)self, S, a, b); Did('+', c, d, e); return g_ret[S]; }
typedef long (__fastcall* P0)(void*, int); typedef long (__fastcall* P1)(void*, int, long); typedef long (__fastcall* P2)(void*, int, long, long); typedef long (__fastcall* P4)(void*, int, long, long, long, long); typedef long (__fastcall* P5)(void*, int, long, long, long, long, long);
#define SLOT(table, n, kind) { P##kind entry = V##kind<n>; table[n] = (void*)entry; }
static void Clear(void** table, int count) { for (int i = 0; i < count; ++i) table[i] = (void*)None; }

struct L { L* Next; L* Prev; long Value; };
static L* Ring() { L* n = (L*)malloc(sizeof(L)); n->Next = n->Prev = n; n->Value = 0x55555555; return n; }
static L* Add(L* ring, long value) { L* n = (L*)malloc(sizeof(L)); n->Value = value; n->Next = ring; n->Prev = ring->Prev; ring->Prev->Next = n; ring->Prev = n; return n; }
static bool Holds(L* ring, int count, long a = 0, long b = 0, long c = 0, long d = 0, long e = 0)    // these values in this order, both ways, and no more
{
    long v[5] = { a, b, c, d, e }; L* n = ring->Next; int i; for (i = 0; i < count; ++i, n = n->Next) if (n == ring || n->Value != v[i] || n->Next->Prev != n || n->Prev->Next != n) return false;
    return n == ring && ring->Value == 0x55555555;
}

// What the row does is written as text (0) and compared with what it has to do (1).
static char g_bytes[2][0x8000]; static int g_at[2];
static void Say(int which, const char* form, ...) { va_list list; va_start(list, form); g_at[which] += vsprintf(g_bytes[which] + g_at[which], form, list); va_end(list); }
static void Compare(int number)
{
    const char* a = g_bytes[0]; const char* b = g_bytes[1]; int line = 1; while (*a && *a == *b) { if (*a == '\n') ++line; ++a; ++b; } if (*a == *b) return;
    ++g_bad; while (a > g_bytes[0] && a[-1] != '\n') { --a; --b; } printf("%s case %d line %d: %.*s, not %.*s\n", ROW, number, line, (int)strcspn(a, "\n"), a, (int)strcspn(b, "\n"), b);
}
struct SName { long Object[0x10]; char Text[16]; }; static SName g_name[32]; static int g_names;                     // the components of the test and their names
static long* Make(const char* name, void** table, long id = 0) { SName& n = g_name[g_names++]; memset(&n, 0, sizeof n); n.Object[0] = (long)table; n.Object[7] = 102; if (id) sprintf(n.Text, "%s%ld", name, id); else strcpy(n.Text, name); return n.Object; }
static const char* Name(const void* object) { if (!object) return "none"; for (int i = 0; i < g_names; ++i) if (object == g_name[i].Object) return g_name[i].Text; return "?"; }
static long Named(const char* name, long id) { char text[16]; if (id) sprintf(text, "%s%ld", name, id); else strcpy(text, name); for (int i = 0; i < g_names; ++i) if (!strcmp(text, g_name[i].Text)) return (long)g_name[i].Object; return -1; }
static bool Same(const unsigned short* wide, const char* text) { while (*text && *wide == (unsigned char)*text) { ++wide; ++text; } return *wide == (unsigned char)*text; }
static long* g_raw; static long* g_frame; static void** g_defs; static void** g_comps; static bool g_pictures, g_hasHero; static long g_melee, g_ranged, g_id; static int g_open;    // g_open: definitions that are held
static void Release(long* data) { if (!strcmp(Name(data), "?")) Say(0, "release action%ld\n", data[0]); else Say(0, "release %s\n", Name(data)); }
static long* Def(long id) { static long pool[256][0x10]; static int used; long* d = pool[used++ & 255]; if (id < 100) g_id = id; d[0] = (long)g_defs; d[1] = 1; d[2] = id; d[7] = 0x880; d[8] = 100 + id; d[11] = id - 100; ++g_open; return d; }
static void Action(const char* what, const void* self, long* const* action)
{
    long* a = *action; Say(0, "%s %s %ld (", what, Name(self), a[0]); L* ring = (L*)a[1]; CHECK(((L*)a[2])->Next == (L*)a[2]);
    for (L* n = ring->Next; n != ring; n = n->Next) { long* p = (long*)n->Value; if (n != ring->Next) Say(0, ", "); if (!p) Say(0, "none"); else if (p[1] == 3) Say(0, "long %ld", p[2]); else if (p[1] == 8) Say(0, "bool %d", *(unsigned char*)(p + 2)); else if (p[1] == 100) Say(0, "text %s", Same((unsigned short*)p[2], "PC_MODEL") ? "PC_MODEL" : "?"); else if (p[1] == 101) Say(0, "counted %s", Name((void*)p[2])); else Say(0, "%s", Name(p - 6)); }
    Say(0, ")\n");
}
static void __fastcall Selected(void* self, int, long* const* action) { Action("selected", self, action); }
static void __fastcall Unselected(void* self, int, long* const* action) { Action("unselected", self, action); }
static void __fastcall Visible(void* self, int, long* const* action) { Action("visible", self, action); }
static void __fastcall ThingParam(void* self, int, long value) { Say(0, "thing %s %ld\n", Name(self), value); }
static void __fastcall UIParam(void* self, int, long* param) { Say(0, "ui %s %s\n", Name(self), param ? Name(param - 6) : "none"); }
static void __fastcall Child(void* self, int, void* const* child) { Say(0, "child %s %s\n", Name(self), Name(*child)); }
static void __fastcall Graphic(void* self, int, long value) { Say(0, "picture %s %ld\n", Name(self), value); }
static void __fastcall Default(void* self, int, long value) { Say(0, "default %s %ld\n", Name(self), value); }
static void __fastcall Scroll(void* self, int, void* const* child) { Say(0, "scroll %s\n", Name(*child)); }
static void __fastcall Gone(void* self, int) { Say(0, "let go %ld\n", ((long*)self)[2]); --g_open; }
class CTCInventoryWeapons;
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace NUISystem { class CList; }
namespace NUISystem { class CComponent; }
template <class> class CCountedPointer;
namespace NUISystem { class CManager; }
namespace NUISystem { class CViewport; }
namespace NUISystem { class CUIMiscThingsDef; }
template <class> class CDefPointer;
namespace std { template <int> class bitset; }
class CCharString;
class CBaseIntelligentPointer;
class CBaseObject;
namespace NUISystem { class CAction; }
class CDefinitionManager;
class CDefClassBase;
namespace NUISystem { template <class> class CActionParamCCountedPointer; }
namespace NUISystem { class CActionParamString; }
class CWideString;
namespace NUISystem { class CActionParam; }
class CTCInventoryItem;
class CEngineGraphic;
class CThing;
template <class> class CIntelligentPointer;
class CTCWeapon;
enum EWeaponClass { };
class CTCBase;
class CGameDefinitionManager;
template<> class CCountedPointer<NUISystem::CComponent> { public: void ReleaseData();  public: long* Data; long* Info; CCountedPointer(long* data, long* info) : Data(data), Info(info) { } friend int __cdecl ::main(); };
class CCharString { public: CCharString(char const * a0, long a1); public: ~CCharString();  public: const char* Text; friend int __cdecl ::main(); };
class CWideString { public: ~CWideString(); public: CWideString(unsigned short const * a0);  public: const unsigned short* Text; friend int __cdecl ::main(); };
class CEngineGraphic {  public: long Bank; explicit CEngineGraphic(long bank) : Bank(bank) { } friend int __cdecl ::main(); };
template<> class CDefPointer<CDefClassBase const> {  public: void* P; CDefPointer(void* p) : P(p) { } friend int __cdecl ::main(); };
template<> class CDefPointer<CDefClassBase> {  public: void* P; CDefPointer(void* p) : P(p) { } friend int __cdecl ::main(); };
class CTCInventoryWeapons { private: void FinalConstructWeaponItemEntriesPC(std::vector<std::pair<long, long>, std::allocator<std::pair<long, long> > > & a0, NUISystem::CList * a1, CCountedPointer<NUISystem::CComponent> & a2, NUISystem::CComponent * a3, NUISystem::CManager * a4, NUISystem::CViewport * a5, CDefPointer<NUISystem::CUIMiscThingsDef const> & a6, float a7, CCountedPointer<NUISystem::CComponent> & a8, CCountedPointer<NUISystem::CComponent> & a9, unsigned long a10); public: CCountedPointer<NUISystem::CComponent> ConstructWieldEntryPC(bool a0, NUISystem::CViewport * a1, NUISystem::CComponent * a2, long a3); public: void RefreshActiveWeaponData() const;  friend int __cdecl ::main(); };
namespace NUISystem { class CManager { public: NUISystem::CComponent * CreateComponent(CCharString const & a0, bool a1); public: NUISystem::CComponent * CreateMenuEntryComponent(CWideString const & a0, float a1, float a2, CCharString const & a3, float a4, const CCharString a5, float a6, CCharString a7);  friend int __cdecl ::main(); }; }
namespace std { template<> class bitset<274> { public: bool test(unsigned int a0) const;  friend int __cdecl ::main(); }; }
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
namespace NUISystem { class CAction { public: ~CAction(); public: void AddParam(NUISystem::CActionParam * a0, CCountedPointer<NUISystem::CAction> & a1); public: CAction();  friend int __cdecl ::main(); }; }
template<> class CCountedPointer<NUISystem::CAction> { public: void ReleaseData();  friend int __cdecl ::main(); };
class CDefinitionManager { public: CDefPointer<CDefClassBase const> GetPDefFromGlobalIndex(long a0) const; protected: CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long a0);  friend int __cdecl ::main(); };
namespace NUISystem { template<> class CActionParamCCountedPointer<NUISystem::CComponent> { public: CActionParamCCountedPointer(CCountedPointer<NUISystem::CComponent> & a0);  friend int __cdecl ::main(); }; }
namespace NUISystem { class CActionParamString { public: CActionParamString(CWideString & a0);  friend int __cdecl ::main(); }; }
class CTCInventoryItem { public: static CEngineGraphic __fastcall GetEngineGraphic(long a0);  friend int __cdecl ::main(); };
class CTCWeapon { public: static bool __fastcall IsMeleeWeaponClass(EWeaponClass a0);  friend int __cdecl ::main(); };
class CTCBase { protected: CGameDefinitionManager const & GetDefinitionManager() const;  friend int __cdecl ::main(); };
bool std::bitset<274>::test(unsigned int a0) const { CHECK(a0 == 0x29 && (long)this == g_raw[1] + 0x20); return g_hasHero; }
CCharString::CCharString(char const * a0, long a1) { Text = a0; CHECK(a1 == -1); ++g_live; }
void __cdecl operator delete(void * a0) { }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { static short thing[0x50]; thing[0x47] = 0x77; thing[0x46] = (short)((char*)this == (char*)g_raw + 0x134 ? g_melee : g_ranged); return (CBaseObject*)thing; }
void CCountedPointer<NUISystem::CComponent>::ReleaseData() { Release(*(long**)this); }
void CCountedPointer<NUISystem::CAction>::ReleaseData() { Release(*(long**)this); }
NUISystem::CAction::~CAction() { }
void * __cdecl operator new(unsigned int a0) { CHECK(a0 == 0x10 || a0 == 0xc); return malloc(a0); }
CDefPointer<CDefClassBase const> CDefinitionManager::GetPDefFromGlobalIndex(long a0) const { CHECK((long)this == 0x880); Say(0, "def %ld\n", a0); return CDefPointer<CDefClassBase const>(Def(a0)); }
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long a0) { CHECK((long)this == 0x880); Say(0, "def %ld\n", a0); return CDefPointer<CDefClassBase>(Def(a0)); }
CCharString::~CCharString() { --g_live; }
NUISystem::CActionParamCCountedPointer<NUISystem::CComponent>::CActionParamCCountedPointer(CCountedPointer<NUISystem::CComponent> & a0) { long* p = (long*)this; p[1] = 101; p[2] = *(long*)&a0; }
NUISystem::CActionParamString::CActionParamString(CWideString & a0) { long* p = (long*)this; p[1] = 100; p[2] = (long)a0.Text; }
void NUISystem::CAction::AddParam(NUISystem::CActionParam * a0, CCountedPointer<NUISystem::CAction> & a1) { CHECK(*(void**)&a1 == this); Add((L*)((long*)this)[1], (long)a0); }
NUISystem::CAction::CAction() { long* p = (long*)this; p[0] = p[3] = 0; p[1] = (long)Ring(); p[2] = (long)Ring(); }
NUISystem::CComponent * NUISystem::CManager::CreateComponent(CCharString const & a0, bool a1) { CHECK((long)this == 0x640 && !strcmp(a0.Text, "UI_ASSIGNED_WEAPON_ICON") && !a1); Say(0, "icon\n"); return (NUISystem::CComponent*)Make("icon", g_comps, g_id); }
CEngineGraphic __fastcall CTCInventoryItem::GetEngineGraphic(long a0) { return CEngineGraphic(g_pictures ? 11 * a0 : 0); }
template <class A0> bool __fastcall IS_THING_ALIVE(CIntelligentPointer<CThing> const & a0);
template<> bool __fastcall IS_THING_ALIVE<CIntelligentPointer<CThing> >(CIntelligentPointer<CThing> const & a0) { CHECK((char*)&a0 == (char*)g_raw + 0x134 || (char*)&a0 == (char*)g_raw + 0x141); return ((char*)&a0 == (char*)g_raw + 0x134 ? g_melee : g_ranged) != 0; }
CWideString::~CWideString() { --g_live; }
NUISystem::CComponent * NUISystem::CManager::CreateMenuEntryComponent(CWideString const & a0, float a1, float a2, CCharString const & a3, float a4, const CCharString a5, float a6, CCharString a7) { CHECK((long)this == 0x640 && Same(a0.Text, "INVALID NAME") && a1 == 0.0f && a2 == 1.0f && !strcmp(a3.Text, "PC_MENU_ENTRY_BRANCH_TEMPLATE") && a4 == 0.0f && !*a5.Text && a6 == 0.0f && !strcmp(a7.Text, "PC_BUTTON_BASTARD")); Say(0, "entry\n"); return (NUISystem::CComponent*)Make("entry", g_comps, g_id); }
CWideString::CWideString(unsigned short const * a0) { Text = a0; ++g_live; }
CCountedPointer<NUISystem::CComponent> CTCInventoryWeapons::ConstructWieldEntryPC(bool a0, NUISystem::CViewport * a1, NUISystem::CComponent * a2, long a3) { CHECK((long*)this == g_raw && (long*)a2 == g_frame); Say(0, "wield %d %s frame %ld\n", a0, Name(a1), a3); long* info = (long*)malloc(12); info[0] = 1; g_id = a3; return CCountedPointer<NUISystem::CComponent>(Make("wield", g_comps, a3), info); }
bool __fastcall CTCWeapon::IsMeleeWeaponClass(EWeaponClass a0) { return (long)a0 != 6; }
CGameDefinitionManager const & CTCBase::GetDefinitionManager() const { CHECK((long*)this == g_raw); return *(CGameDefinitionManager*)0x880; }
void CTCInventoryWeapons::RefreshActiveWeaponData() const { Say(0, "refresh\n"); }
static void* __fastcall Find(void* self, int, CCharString name) { CHECK(!strcmp(Name(self), "parent")); Say(0, "find %s\n", name.Text); return g_frame; }
static long* __fastcall Sub(void* self, int, const CCharString& name) { Say(0, "sub %s\n", name.Text); return (long*)self + 8; }
int main()
{
    static long raw[0x80], thing[0x40], hero[4], tcs[4]; static void* tp[4]; static void* te[0x9c]; static void* tl[0xa0]; static void* td[0x10]; int c, i, n; Clear(tp, 4); tp[3] = (void*)Find; Clear(te, 0x9c); te[67] = (void*)Selected; te[152] = (void*)Unselected; te[153] = (void*)Visible; te[150] = (void*)ThingParam; te[151] = (void*)UIParam; te[59] = (void*)Child; te[145] = (void*)Graphic;
    Clear(tl, 0xa0); tl[158] = (void*)Default; tl[152] = (void*)Scroll; Clear(td, 0x10); td[14] = (void*)Sub; td[1] = (void*)Gone; g_raw = raw; g_defs = td; g_comps = te; raw[1] = (long)thing;
    // Hero: 0 none, 1 may use weapons, 2 may not. Melee, Ranged: the numbers of the weapons in use, 0 = none alive
    struct SCase { int Count, Hero; long Melee, Ranged; bool Pictures, View; }; static const SCase cases[] = { { 0, 0, 5, 6, true, true }, { 3, 2, 5, 6, true, true }, { 3, 1, 5, 6, false, false }, { 1, 0, 0, 0, true, true }, { 3, 1, 9, 5, true, true }, { 2, 0, 6, 6, true, true }, { 1, 2, 0, 5, false, true } };
    for (c = 0; c < (int)(sizeof cases / sizeof cases[0]); ++c) {
        const SCase& q = cases[c]; long items[3][2] = { { 5, 0x66 }, { 6, 0x66 }, { 7, 0x66 } }, v[3] = { (long)items[0], (long)items[q.Count], 0 }; for (i = 2; i < 0x80; ++i) raw[i] = 0x55555555; g_at[0] = g_at[1] = 0; g_bytes[0][0] = g_bytes[1][0] = 0; g_names = 0; g_pictures = q.Pictures; g_melee = q.Melee; g_ranged = q.Ranged; g_hasHero = q.Hero != 0; g_live = 0; g_open = 0;
        long* parent = Make("parent", tp); long* frame = Make("frame", te); long* list = Make("list", tl); long* view = q.View ? Make("view", te) : 0; g_frame = frame; W(thing, 0x44) = (long)tcs; W(thing, 0x48) = (long)(tcs + 2 * (q.Hero != 0)); tcs[0] = 0x29; tcs[1] = (long)hero; hero[3] = q.Hero == 1 ? 0x7701 : 0x7700;
        long title[2] = { (long)Make("title", te), 0 }, augment[2] = { (long)Make("augment", te), 0 }, info[3] = { 2, 0, 0 }, wield[2] = { (long)Make("old", te), (long)info };
        ((CTCInventoryWeapons*)raw)->FinalConstructWeaponItemEntriesPC(*(std::vector<std::pair<long, long> >*)v, (NUISystem::CList*)list, *(CCountedPointer<NUISystem::CComponent>*)augment, (NUISystem::CComponent*)parent, (NUISystem::CManager*)0x640, (NUISystem::CViewport*)view, *(CDefPointer<const NUISystem::CUIMiscThingsDef>*)0, 0, *(CCountedPointer<NUISystem::CComponent>*)title, *(CCountedPointer<NUISystem::CComponent>*)wield, 10);
        Say(1, "refresh\nfind PC_UI_FRAME\n"); const char* vw = q.View ? "view" : "none"; const char* before = "old"; char now[16]; long entry[2] = { 0x55555555, 0x55555555 }, icon[2] = { 0x55555555, 0x55555555 };
        for (n = 0; n < q.Count; ++n) {
            long id = 5 + n; bool melee = q.Melee == id, ranged = !melee && q.Ranged == id; sprintf(now, "wield%ld", id);
            Say(1, "def %ld\nsub CWeaponDef\ndef %ld\nwield %d %s frame %ld\nrelease %s\nrelease %s\nentry\n", id, 100 + id, id != 6, vw, id, before, now); before = !strcmp(now, "wield5") ? "wield5" : !strcmp(now, "wield6") ? "wield6" : "wield7";
            if (melee || ranged) { Say(1, "default list %d\n", 10 + n); entry[ranged] = Named("entry", id); if (q.Pictures) { Say(1, "icon\npicture icon%ld %ld\nchild entry%ld icon%ld\nrelease icon%ld\n", id, 11 * id, id, id, id); icon[ranged] = Named("icon", id); } }
            Say(1, "find PC_UI_FRAME\nselected entry%ld 2000 (long %ld, entry%ld, text PC_MODEL, frame)\nunselected entry%ld 2015 (entry%ld)\n", id, id, id, id, id);
            Say(1, "selected entry%ld 2001 (long %ld, %s, entry%ld, frame)\nunselected entry%ld 2016 (entry%ld)\n", id, id, vw, id, id, id);
            Say(1, "visible entry%ld 2004 (long %ld, entry%ld, counted title, counted augment, bool %d, counted wield%ld, frame)\nscroll entry%ld\nthing entry%ld %ld\nui entry%ld entry%ld\n", id, id, id, q.Hero != 2, id, id, id, id, id, id);
            Say(1, "release action2004\nrelease action2016\nrelease action2001\nrelease action2015\nrelease action2000\nrelease entry%ld\nlet go %ld\nlet go %ld\n", id, 100 + id, id);
        }
        Compare(c); CHECK(g_live == 0 && g_open == 0); CHECK(W(raw, 0x18c) == entry[0] && W(raw, 0x188) == entry[1] && W(raw, 0x184) == icon[0] && W(raw, 0x180) == icon[1] && W(raw, 0x194) == (entry[0] == 0x55555555 ? entry[0] : (long)list) && W(raw, 0x190) == (entry[1] == 0x55555555 ? entry[1] : (long)list));
        CHECK(info[0] == 2 && wield[0] == (q.Count ? Named("wield", 4 + q.Count) : Named("old", 0)) && (!q.Count || *(long*)wield[1] == 2)); if (g_bad) break;
    }
    if (g_bad) { printf("005c47d5 FAIL\n"); return 1; }
    printf("005c47d5_TEST PASS\n");
    return 0;
}
