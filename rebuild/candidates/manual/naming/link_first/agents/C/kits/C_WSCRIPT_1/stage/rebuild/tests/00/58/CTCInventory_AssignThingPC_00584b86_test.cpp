// Behaviour test of 0x00584B86, run on the object of the row: the slot takes the thing; the old contents (the empty item, or the icon of the thing that was there) are marked for deletion; a new icon gets the picture and its actions: unassign, assign again, assign swapping with the thing or with the ability of its definition; the icon goes into the container and every handle lets go
#define ROW "00584b86"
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
static long g_icon[0x20], g_old[0x20], g_sprite[2], g_def[8], g_ability[12], g_index[2], g_world; static long* g_box; static long* g_items; static long* g_made[4]; static bool g_oldFound, g_spriteFound; static int g_fail, g_small, g_actions, g_blocks, g_kind;
static int Which(const char* text) { return !strcmp(text, "PC_EXPRESSION_ITEM_INSIDE_CONTAINER") ? 0 : !strcmp(text, "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER") ? 1 : !strcmp(text, "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE") ? 2 : -1; }
static int Number(void* action) { for (int i = 0; i < 3; ++i) if (g_made[i] == action) return i; return -1; }
// the parameters of an action are three words each: class table (its first entry deletes them), kind (3 = signed number, 5 = unsigned number), value
static void Drop(long* action) { Did('~', Number(action)); long* head = (long*)action[1]; for (long* n = (long*)head[0]; n != head; ) { long* next = (long*)n[0]; if (n[2]) { void** table = *(void***)n[2]; ((void* (__fastcall*)(void*, int, unsigned int))table[0])((void*)n[2], 0, 1); } free(n); n = next; } free(head); }
static void __fastcall GoneAction(void* p) { Drop((long*)p); free(p); --g_blocks; }
static void __fastcall GoneIcon(void* p) { Did('g', (long)p); }
static void Hold(void* handle, void* object, void (__fastcall* gone)(void*)) { long* info = (long*)malloc(12); ++g_blocks; info[0] = 1; info[1] = (long)gone; info[2] = (long)object; ((void**)handle)[0] = object; ((void**)handle)[1] = info; }
static long __fastcall Find(void* self, int, const char* text) { --g_live; int which = Which(text); Did('F', (long)self, which); return which == 2 ? (g_spriteFound ? (long)g_sprite : 0) : g_oldFound ? (long)g_old : 0; }
static void __fastcall Delete(void* self, int, long method, long* list) { Did('D', (long)self, method); CHECK(list[0] == (long)list && list[1] == (long)list); free(list); }
static void Tell(char what, void* self, long** handle)
{
    Did(what, (long)self); long* action = handle[0]; CHECK(handle[1] && handle[1][0] == 1 || (g_fail & 2) && !handle[1]); Did('a', action[0]); long* head = (long*)action[1]; long* back = head;
    for (long* n = (long*)head[0]; n != head; n = (long*)n[0]) { CHECK(n[1] == (long)back); back = n; long* p = (long*)n[2]; if (p) { static long tables[2]; long& table = tables[p[1] == 5]; if (!table) table = p[0]; CHECK(p[0] == table && tables[0] != tables[1]); Did('p', p[1], p[2]); } else Did('p'); }
    CHECK(head[1] == (long)back); Did('.');
}
static void Is(int line, long type, int block, long kind, long first, long second = -1) { Was(line, 'a', type); for (int i = 0; i < (second == -1 ? 1 : 2); ++i) { const bool none = (g_fail >> (block + i) & 1) != 0; Was(line, 'p', none ? 0 : kind, none ? 0 : i ? second : first); } Was(line, '.'); }
static void __fastcall Nowhere(void* self, int, long** handle) { Tell('N', self, handle); }
static void __fastcall Dropped(void* self, int, long** handle) { Tell('R', self, handle); }
static void __fastcall Child(void* self, int, long** handle) { Did('c', (long)self, (long)handle[0]); CHECK(handle[1][0] == 1); }
static void __fastcall Observe(void* self, int, long event) { Did('O', (long)self, event); }
static void __fastcall Destroy(void* self, int) { Did('Z', (long)self); }
static long* __fastcall Lookup(void* self, int, const char** name) { Did('L', (long)self); CHECK(!strcmp(*name, "CAbilityDef")); return g_kind == 2 ? g_index : 0; }
static void Dirty() { char room[0x800]; memset(room, 0x5a, sizeof room); CHECK(room[g_actions] == 0x5a); }
class CTCInventory;
namespace NUISystem { class CComponent; }
class CCharString;
namespace NUISystem { class CAction; }
class CDefinitionManager;
class CDefClassBase;
template <class> class CDefPointer;
namespace NUISystem { class CActionParam; }
class CTCBase;
class CWorld;
template <class> class CCountedPointer;
class CTCInventoryItem;
class CEngineGraphic;
namespace NUISystem { class CManager; }
class CCharString { public: CCharString(char const * a0, long a1); public: ~CCharString();  public: const char* Text; friend int __cdecl ::main(); };
class CTCInventory { public: void AssignThingPC(long a0, unsigned long a1, NUISystem::CComponent * a2); public: void SetThingAsQuickAccessItem(long a0, long a1, bool a2);  friend int __cdecl ::main(); };
namespace NUISystem { class CAction { public: ~CAction(); public: void AddParam(NUISystem::CActionParam * a0); public: void AddParam(NUISystem::CActionParam * a0, CCountedPointer<NUISystem::CAction> & a1); public: CAction();  friend int __cdecl ::main(); }; }
class CDefinitionManager { public: CDefPointer<CDefClassBase const> GetPDefFromGlobalIndex(long a0) const; protected: CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long a0);  friend int __cdecl ::main(); };
template<> class CDefPointer<CDefClassBase const> {  public: long* Object; explicit CDefPointer(long* object) : Object(object) { } friend int __cdecl ::main(); };
template<> class CDefPointer<CDefClassBase> {  public: long* Object; explicit CDefPointer(long* object) : Object(object) { } friend int __cdecl ::main(); };
class CTCBase { protected: CWorld const & PeekWorld() const;  friend int __cdecl ::main(); };
template<> class CCountedPointer<NUISystem::CAction> { public: CCountedPointer(NUISystem::CAction * a0);  friend int __cdecl ::main(); };
class CTCInventoryItem { public: static CEngineGraphic __fastcall GetEngineGraphic(long a0);  friend int __cdecl ::main(); };
class CEngineGraphic {  public: long Bank; explicit CEngineGraphic(long bank) : Bank(bank) { } friend int __cdecl ::main(); };
template<> class CCountedPointer<NUISystem::CComponent> { public: CCountedPointer(NUISystem::CComponent * a0);  friend int __cdecl ::main(); };
namespace NUISystem { class CManager { public: NUISystem::CComponent * CreateComponent(CCharString const & a0, bool a1); public: static NUISystem::CManager * __fastcall GetInstance();  friend int __cdecl ::main(); }; }
void __cdecl operator delete(void * a0) { if (a0) --g_blocks; free(a0); }
CCharString::CCharString(char const * a0, long a1) { Text = a0; ++g_live; CHECK(a1 == -1); }
NUISystem::CAction::~CAction() { Drop((long*)this); }
void * __cdecl operator new(unsigned int a0) { Did('n', a0); if (a0 == 12 && (g_fail >> g_small++ & 1)) return 0; ++g_blocks; void* p = malloc(a0); memset(p, 0x5a, a0); return p; }
CDefPointer<CDefClassBase const> CDefinitionManager::GetPDefFromGlobalIndex(long a0) const { Did('t', (long)this, a0); if (g_kind) ++g_def[1]; return CDefPointer<CDefClassBase const>(g_kind ? g_def : 0); }
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long a0) { Did('u', (long)this, a0); ++g_ability[1]; return CDefPointer<CDefClassBase>(g_ability); }
CCharString::~CCharString() { --g_live; }
void NUISystem::CAction::AddParam(NUISystem::CActionParam * a0) { Did('Q', Number(this), (long)a0); }
CWorld const & CTCBase::PeekWorld() const { Did('w', (long)this); return *(const CWorld*)g_world; }
void NUISystem::CAction::AddParam(NUISystem::CActionParam * a0, CCountedPointer<NUISystem::CAction> & a1) { Did('P', Number(this), (long)a0, *(void**)&a1 == (void*)this); }
CCountedPointer<NUISystem::CAction>::CCountedPointer(NUISystem::CAction * a0) { Hold(this, a0, GoneAction); }
NUISystem::CAction::CAction() { Did('k', g_actions); g_made[g_actions++ & 3] = (long*)this; long* n = (long*)malloc(12); n[0] = n[1] = (long)n; W(this, 0) = 0; W(this, 4) = (long)n; W(this, 8) = 0; W(this, 12) = 1; }
CEngineGraphic __fastcall CTCInventoryItem::GetEngineGraphic(long a0) { Did('G', a0); return CEngineGraphic(a0 + 0x1000); }
CCountedPointer<NUISystem::CComponent>::CCountedPointer(NUISystem::CComponent * a0) { Hold(this, a0, GoneIcon); }
NUISystem::CComponent * NUISystem::CManager::CreateComponent(CCharString const & a0, bool a1) { Did('C', (long)this, Which(a0.Text), a1); return (NUISystem::CComponent*)g_icon; }
NUISystem::CManager * __fastcall NUISystem::CManager::GetInstance() { Did('M'); return (NUISystem::CManager*)0x660; }
void CTCInventory::SetThingAsQuickAccessItem(long a0, long a1, bool a2) { Did('q', (long)this, a0, a1, a2); g_items[a1] = a0; }
int main()
{
    static void* tc[0x60]; static void* ti[0x60]; static void* to[4]; static void* ts[0x92]; static void* tl[0x40]; static void* td[0x10]; static void* tm[4]; int m;
    Clear(tc, 0x60); tc[3] = (void*)Find; tc[60] = (void*)Child; Clear(ti, 0x60); ti[3] = (void*)Find; ti[74] = (void*)Dropped; ti[75] = (void*)Nowhere; Clear(to, 4); to[3] = (void*)Observe;
    Clear(ts, 0x92); SLOT(ts, 145, 1); Clear(tl, 0x40); tl[62] = (void*)Delete; Clear(td, 0x10); td[1] = (void*)Destroy; td[14] = (void*)Lookup; Clear(tm, 4);
    // bits of m: something was in the slot, the old contents are found, the picture is found; then the definition: none, one without an ability, one with an ability. fails: which of the five small blocks get no memory
    static const int fails[7] = { 0, 0x1f, 1, 2, 4, 8, 0x10 };
    for (int mode = 0; mode < 7; ++mode) for (m = 0; m < 8 * 3; ++m) for (int kept = 0; kept < 2; ++kept) {
        static long raw[0x80], box[0x20], items[6], world[8], defs[2]; const bool before = (m & 1) != 0, found = (m & 2) != 0, picture = (m & 4) != 0; const int kind = m / 8; const long slot = m % 5, thing = kind || (m & 1) ? 0x1230 + m : 0; int i;
        for (i = 0; i < 0x80; ++i) raw[i] = 0x55555555; for (i = 0; i < 0x20; ++i) box[i] = 0x55555555; for (i = 0; i < 6; ++i) items[i] = before ? 0 : 0x4444; items[slot] = before ? 0x3333 : 0; W(raw, 0x148) = (long)items; box[0] = (long)tc; world[4] = (long)defs;
        g_icon[0] = (long)ti; g_icon[1] = (long)to; g_old[0] = (long)tl; g_sprite[0] = (long)ts; g_oldFound = found; g_spriteFound = picture; g_fail = fails[mode]; g_small = 0; g_box = box; g_items = items; g_world = (long)world; g_actions = 0; g_blocks = 0; g_live = 0;
        g_def[0] = (long)td; g_def[1] = kept ? 3 : 0; g_def[7] = 0x770; g_ability[0] = (long)td; g_ability[1] = kept ? 5 : 0; g_ability[9] = 0x2929; g_ability[10] = 0x2a; g_ability[11] = 0x2b2b; g_kind = kind; g_index[0] = 0x99; g_index[1] = 0x98;
        Dirty(); ((CTCInventory*)raw)->AssignThingPC(thing, slot, (NUISystem::CComponent*)box);
        WAS 'q', (long)raw, thing, slot, 1); WAS 'M'); WAS 'F', (long)box, before ? 1 : 0); if (found) WAS 'D', (long)g_old, 1); WAS 'C', 0x660, 1, 0); WAS 'F', (long)g_icon, 2); if (picture) { WAS 'G', thing); WAS 'v', (long)g_sprite, 145, thing + 0x1000); }
        WAS 'n', 16); WAS 'k', 0); WAS 'P', 0, (long)box + 0x18, 1); WAS 'n', 12); WAS 'N', (long)g_icon); Is(__LINE__, 0xfc, 0, 5, slot);
        WAS 'w', (long)raw); if (thing > 0) WAS 't', (long)defs, thing); if (kind) WAS 'L', (long)g_def); if (kind == 2) WAS 'u', 0x770, 0x99);
        WAS 'n', 16); WAS 'k', 1); WAS '~', 0); WAS 'n', 12); WAS 'n', 12); WAS 'N', (long)g_icon); Is(__LINE__, kind == 2 ? 0xf6 : 0xfd, 2, 3, 0); WAS 'O', (long)(g_icon + 1), 0x19);
        WAS 'n', 16); WAS 'k', 2); WAS 'n', 12); WAS 'n', 12); WAS 'Q', 2, (long)box + 0x18); WAS 'R', (long)g_icon); Is(__LINE__, kind == 2 ? 0x149 : 0x147, 3, 3, kind == 2 ? 0x2a : thing, slot); WAS 'c', (long)box, (long)g_icon);
        WAS '~', 2); if (kind == 2 && !kept) WAS 'Z', (long)g_ability); if (kind && !kept) WAS 'Z', (long)g_def); if (!(g_fail & 2)) WAS '~', 1); WAS 'g', (long)g_icon); END;
        if (g_fail & 2) { Drop(g_made[1]); free(g_made[1]); --g_blocks; WAS '~', 1); END; }      // without its count block the second action has nobody who deletes it
        CHECK(g_blocks == 0); CHECK(g_live == 0); CHECK(g_def[1] == (kept ? 3 : 0) && g_ability[1] == (kept ? 5 : 0)); for (i = 0; i < 6; ++i) CHECK(items[i] == (i == slot ? thing : before ? 0 : 0x4444)); for (i = 0; i < 0x80; ++i) CHECK(raw[i] == (i == 0x148 / 4 ? (long)items : 0x55555555));
    }
    if (g_bad) { printf("00584b86 FAIL\n"); return 1; }
    printf("00584b86_TEST PASS\n");
    return 0;
}
