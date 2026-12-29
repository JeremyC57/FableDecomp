// Behaviour test of 0x005726A0, run on the object of the row: what can still be raised and costs more than its own points and the general ones goes: its line is told to end itself and leaves the map; then the four numbers are shown, and with both maps empty the screen closes
#define ROW "005726a0"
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

struct N { unsigned char Color; unsigned char Pad[3]; N* Parent; N* Left; N* Right; long Key; long Value[11]; };
static N h, a, b, c, d, e, f, g;                      // the header and the nodes 10 20 30 40 50 60; g is spare
static long g_tree[2];                                // the header pointer and the number of nodes
static void Link(N* n, N* parent, N* left, N* right, long key) { memset(n, 0, sizeof *n); n->Color = 1; n->Parent = parent; n->Left = left; n->Right = right; n->Key = key; }
static void Build(long bias)
{
    Link(&h, &d, &a, &f, 0x55555555); h.Color = 0; Link(&d, &h, &b, &f, 40 + bias); Link(&b, &d, &a, &c, 20 + bias); Link(&a, &b, 0, 0, 10 + bias);
    Link(&c, &b, 0, 0, 30 + bias); Link(&f, &d, &e, 0, 60 + bias); Link(&e, &f, 0, 0, 50 + bias); Link(&g, 0, 0, 0, 0); g_tree[0] = (long)&h; g_tree[1] = 6;
}
static void Empty() { Link(&h, 0, &h, &h, 0x55555555); h.Color = 0; g_tree[0] = (long)&h; g_tree[1] = 0; }
static void* g_self;
static long g_xp[3], g_level[7], g_max[7], g_cost[7], g_kind[7], g_open[7];                         // the answers, by statistic or by ability
struct SHero { long pad[5]; long General; }; static SHero g_hero;
static const char* const g_child[4] = { "UI_TEXT_EXPERIENCE_GENERAL_VALUE", "UI_TEXT_EXPERIENCE_STRENGTH_VALUE", "UI_TEXT_EXPERIENCE_DEXTERITY_VALUE", "UI_TEXT_EXPERIENCE_WILL_VALUE" };
static long g_text[4][1]; static void* g_screenTable[0x100];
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
class CTCInventoryExperience;
enum EHeroTrainableStatType { };
namespace NUISystem { class CComponent; }
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
enum EHeroAbility { };
class CWideString;
class CCharString;
class CTCInventoryAbilities;
enum EHeroExperienceStatCategory { };
class CTCHeroExperience;
namespace std { template<> struct _Rb_tree_iterator<std::pair<EHeroAbility const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<EHeroAbility const, NUISystem::CComponent *> > > {  public: void* Node; friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> > > {  public: void* Node; friend int __cdecl ::main(); }; }
class CWideString { public: ~CWideString();  public: long Value; explicit CWideString(long value) : Value(value) { } friend int __cdecl ::main(); };
class CCharString { public: CCharString(char const * a0, long a1);  public: const char* Text; friend int __cdecl ::main(); };
class CTCInventoryExperience { private: void RecheckAvailabilities(); private: CTCInventoryAbilities * GetTCInventoryAbilities(); private: CTCHeroExperience * GetTCHeroExperience();  friend int __cdecl ::main(); };
namespace std { template<> class _Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, NUISystem::CComponent *>, std::_Select1st<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> >, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> > > { public: void erase(std::_Rb_tree_iterator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> > > a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_tree<EHeroAbility, std::pair<EHeroAbility const, NUISystem::CComponent *>, std::_Select1st<std::pair<EHeroAbility const, NUISystem::CComponent *> >, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, NUISystem::CComponent *> > > { public: void erase(std::_Rb_tree_iterator<std::pair<EHeroAbility const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<EHeroAbility const, NUISystem::CComponent *> > > a0);  friend int __cdecl ::main(); }; }
class CTCInventoryAbilities { public: long GetExperienceCostToUpgradeAbility(EHeroAbility a0, long a1, bool a2) const; public: EHeroExperienceStatCategory GetAbilityStatType(EHeroAbility a0) const; public: long GetAbilityMaximumLevel(EHeroAbility a0) const; public: long GetAbilityLevel(EHeroAbility a0) const; public: bool IsAbilityPotentiallyAvailable(EHeroAbility a0) const;  friend int __cdecl ::main(); };
class CTCHeroExperience { public: long GetCostToUpgradeTrainableStat(EHeroTrainableStatType a0) const; public: long GetStatExperience(EHeroExperienceStatCategory a0) const; public: EHeroExperienceStatCategory GetCategoryTrainableStatIsIn(EHeroTrainableStatType a0) const; public: long GetTrainableStatLevel(EHeroTrainableStatType a0) const; public: long GetTrainableStatMaxLevel(EHeroTrainableStatType a0) const;  friend int __cdecl ::main(); };
void std::_Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, NUISystem::CComponent *>, std::_Select1st<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> >, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> > >::erase(std::_Rb_tree_iterator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<EHeroTrainableStatType const, NUISystem::CComponent *> > > a0) { Did('e', (long)this, (long)a0.Node); --((long*)this)[1]; }
void std::_Rb_tree<EHeroAbility, std::pair<EHeroAbility const, NUISystem::CComponent *>, std::_Select1st<std::pair<EHeroAbility const, NUISystem::CComponent *> >, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, NUISystem::CComponent *> > >::erase(std::_Rb_tree_iterator<std::pair<EHeroAbility const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<EHeroAbility const, NUISystem::CComponent *> > > a0) { Did('e', (long)this, (long)a0.Node); --((long*)this)[1]; }
CWideString::~CWideString() { Did('~', Value); }
CWideString __fastcall GFIntToWideString(long a0) { return CWideString(a0); }
CCharString::CCharString(char const * a0, long a1) { Text = a0; CHECK(a1 == -1); }
long CTCInventoryAbilities::GetExperienceCostToUpgradeAbility(EHeroAbility a0, long a1, bool a2) const { CHECK((long)this == 0x900 && a1 == 1 && a2); return g_cost[a0]; }
EHeroExperienceStatCategory CTCInventoryAbilities::GetAbilityStatType(EHeroAbility a0) const { return (EHeroExperienceStatCategory)g_kind[a0]; }
long CTCInventoryAbilities::GetAbilityMaximumLevel(EHeroAbility a0) const { return g_max[a0]; }
long CTCInventoryAbilities::GetAbilityLevel(EHeroAbility a0) const { return g_level[a0]; }
bool CTCInventoryAbilities::IsAbilityPotentiallyAvailable(EHeroAbility a0) const { return g_open[a0] != 0; }
CTCInventoryAbilities * CTCInventoryExperience::GetTCInventoryAbilities() { CHECK(this == g_self); return (CTCInventoryAbilities*)0x900; }
long CTCHeroExperience::GetCostToUpgradeTrainableStat(EHeroTrainableStatType a0) const { CHECK((void*)this == &g_hero); return g_cost[a0]; }
long CTCHeroExperience::GetStatExperience(EHeroExperienceStatCategory a0) const { CHECK((void*)this == &g_hero); return g_xp[a0]; }
EHeroExperienceStatCategory CTCHeroExperience::GetCategoryTrainableStatIsIn(EHeroTrainableStatType a0) const { return (EHeroExperienceStatCategory)g_kind[a0]; }
long CTCHeroExperience::GetTrainableStatLevel(EHeroTrainableStatType a0) const { return g_level[a0]; }
long CTCHeroExperience::GetTrainableStatMaxLevel(EHeroTrainableStatType a0) const { return g_max[a0]; }
CTCHeroExperience * CTCInventoryExperience::GetTCHeroExperience() { CHECK(this == g_self); return (CTCHeroExperience*)&g_hero; }
static void __fastcall End(void* self, int, long kind, void*) { Did('v', (long)self, 62, kind); }
static void* __fastcall Find(void* self, int, const char* name) { for (int i = 0; i < 4; ++i) if (!strcmp(name, g_child[i])) { Did('F', (long)self, i); return g_text[i]; } Did('F', (long)self, -1); return g_text[0]; }
static void __fastcall Show(void* self, int, const CWideString& value, long a, long b) { Did('S', (long*)self - g_text[0], value.Value, (a & 0xff) + 2 * (b & 0xff)); }
int main()
{
    static long raw[0xa0], screen[1], parts[2]; static void* table[0x40]; static void* line[0x40]; static void* text[0x100]; Clear(table, 0x40); SLOT(table, 32, 0); Clear(line, 0x40); line[62] = (void*)End; Clear(text, 0x100); text[144] = (void*)Show; Clear(g_screenTable, 0x100); g_screenTable[3] = (void*)Find; int k, i, m;
    g_self = raw; raw[0] = (long)table; screen[0] = (long)g_screenTable; parts[0] = 0; parts[1] = (long)screen; raw[3] = (long)parts; W(raw, 0x10) = (long)(parts + 2); for (i = 0; i < 4; ++i) g_text[i][0] = (long)text; g_hero.General = 100; g_xp[0] = 10; g_xp[1] = 20; g_xp[2] = 30;
    // the maps hold 0 .. n - 1. Goes: raised further is possible and the price is above General + own points
    struct SLine { long Open, Level, Max, Kind, Cost; bool GoesAsStat, GoesAsAbility; };
    static const SLine lines[7] = { { 1, 1, 5, 0, 111, true, true }, { 1, 1, 5, 0, 110, false, false }, { 1, 5, 5, 1, 999, false, false }, { 0, 4, 5, 1, 121, true, false }, { 1, 4, 5, 2, 130, false, false }, { 1, 0, 1, 2, 131, true, true }, { 1, 6, 5, 2, 500, false, false } };
    static const long sizes[4][2] = { { 6, 6 }, { 0, 0 }, { 1, 1 }, { 0, 6 } }; for (i = 0; i < 7; ++i) { const SLine& q = lines[i]; g_open[i] = q.Open; g_level[i] = q.Level; g_max[i] = q.Max; g_kind[i] = q.Kind; g_cost[i] = q.Cost; }
    static N heads[2], nodes[2][6]; static long ends[2][6][1];
    for (k = 0; k < 4; ++k) {
        for (m = 0; m < 2; ++m) {
            long n = sizes[k][m]; N* x = nodes[m]; N* hd = &heads[m]; for (i = 0; i < 6; ++i) { Link(&x[i], hd, 0, 0, i); ends[m][i][0] = (long)line; x[i].Value[0] = (long)ends[m][i]; }
            Link(hd, 0, hd, hd, 0); hd->Color = 0; if (n == 1) Link(hd, &x[0], &x[0], &x[0], 0); if (n == 6) { Link(hd, &x[3], &x[0], &x[5], 0); x[3].Left = &x[1]; x[3].Right = &x[5]; x[1].Parent = x[5].Parent = &x[3]; x[1].Left = &x[0]; x[1].Right = &x[2]; x[0].Parent = x[2].Parent = &x[1]; x[5].Left = &x[4]; x[4].Parent = &x[5]; }
            W(raw, 0x224 + 12 * m) = (long)hd; W(raw, 0x228 + 12 * m) = n;
        }
        ((CTCInventoryExperience*)raw)->RecheckAvailabilities(); long left[2] = { sizes[k][0], sizes[k][1] };
        for (m = 0; m < 2; ++m) for (i = 0; i < sizes[k][m]; ++i) if (m ? lines[i].GoesAsAbility : lines[i].GoesAsStat) { WAS 'v', (long)ends[m][i], 62, 1); WAS 'e', (long)raw + 0x224 + 12 * m, (long)&nodes[m][i]); --left[m]; }
        static const long shown[4] = { 100, 10, 20, 30 }; for (i = 0; i < 4; ++i) { WAS 'F', (long)screen, i); WAS 'S', i, shown[i], 3); WAS '~', shown[i]); } if (!left[0] && !left[1]) WAS 'v', (long)raw, 32, 0, 0); END; CHECK(W(raw, 0x228) == left[0] && W(raw, 0x234) == left[1]);
    }
    if (g_bad) { printf("005726a0 FAIL\n"); return 1; }
    printf("005726a0_TEST PASS\n");
    return 0;
}
