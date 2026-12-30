// Behaviour test of 0x007CC4D0, run on the object of the row: the def of the spell is fetched, the level of the hero picks arrows and volleys, the bow is lit, the first arrows come, the cast effect starts when the def has it and the sound of the def is played; each component only when it is there
#define ROW "007cc4d0"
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
static long* g_def; static long* g_effects; static long* g_found; static long g_level, g_strings, g_text[16][2], g_index = 0x321; static int g_next; static bool g_sub;
static long* __fastcall SubDef(void* self, int, const long* name) { Did('S', (long)self); if (strcmp(*(const char**)*name, "CSpecialEffectsDef")) ++g_bad; return g_sub ? &g_index : 0; }
class CTCMultiArrow;
class CCharString;
class CDefStringTable;
class CMainGameComponent;
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Const_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
class CBaseIntelligentPointer;
class CBaseObject;
class CDefinitionManager;
class CDefClassBase;
template <class> class CDefPointer;
class CCRC;
class CTCSoundPlayer;
class CTCSpecialAbilities;
class CThing;
class C3DVector;
class CThingCreatureBase;
class CTCInventoryAbilities;
enum EHeroAbility { };
class CSpecialAbilitiesMultiArrowDef;
class CGameDefinitionManager;
class CTCMultiArrow { public: void Init(); protected: void CreateAmmoEffect(); public: void ApplyEffectOnWeapon(CThing * a0);  friend int __cdecl ::main(); };
class CCharString { public: CCharString(char const * a0, long a1); public: ~CCharString(); protected: static char const NullChar;  public: long v; CCharString(const CCharString& o) : v(o.v) { ++g_strings; } friend int __cdecl ::main(); };
class CDefStringTable { public: CCharString GetString(long a0) const;  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static long ConstantFPS;  friend int __cdecl ::main(); };
namespace std { template<> class _Rb_tree<unsigned long, std::pair<unsigned long const, long>, std::_Select1st<std::pair<unsigned long const, long> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, long> > > { public: std::_Rb_tree_iterator<std::pair<unsigned long const, long>, std::_Const_traits<std::pair<unsigned long const, long> > > find(unsigned long const & a0) const;  friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<unsigned long const, long>, std::_Const_traits<std::pair<unsigned long const, long> > > {  public: void* Node; _Rb_tree_iterator(void* node) : Node(node) { } ~_Rb_tree_iterator() { } friend int __cdecl ::main(); }; }
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CDefinitionManager { protected: CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long a0); public: template <class A0> bool GetDef(long a0, CDefPointer<CSpecialAbilitiesMultiArrowDef const> * a1) const; public: long GetGlobalIndexFromClassIndex(CCharString const & a0, long a1) const;  friend int __cdecl ::main(); };
template<> class CDefPointer<CDefClassBase> {  public: long v; CDefPointer(long value, int) : v(value) { } CDefPointer(const CDefPointer& o) : v(o.v) { } ~CDefPointer() { } friend int __cdecl ::main(); };
class CCRC { public: static unsigned long __fastcall Calc(unsigned long a0, void const * a1, unsigned long a2);  friend int __cdecl ::main(); };
class CTCSoundPlayer { public: unsigned long PlayAttachedCriteria(CCharString const & a0, bool a1, bool a2, bool a3, long a4);  friend int __cdecl ::main(); };
class CTCSpecialAbilities { public: static CThing * __fastcall CreateParticleEffect(long a0, C3DVector const & a1);  friend int __cdecl ::main(); };
class CThing { public: C3DVector const & GetPos() const;  friend int __cdecl ::main(); };
class CThingCreatureBase { public: void MakeNoise(CCharString const & a0);  friend int __cdecl ::main(); };
class CTCInventoryAbilities { public: long GetAbilityLevel(EHeroAbility a0) const;  friend int __cdecl ::main(); };
class CGameDefinitionManager { public: static CGameDefinitionManager & __fastcall Get();  friend int __cdecl ::main(); };
CCharString::CCharString(char const * a0, long a1) { long* s = g_text[g_next++ & 15]; s[0] = (long)a0; s[1] = strlen(a0); v = (long)s; ++g_strings; if (a1 != -1) ++g_bad; }
CCharString CDefStringTable::GetString(long a0) const { Did('T', a0); return CCharString("SOUND", -1); }
CDefStringTable GDefStringTable;
long CMainGameComponent::ConstantFPS;
std::_Rb_tree_iterator<std::pair<unsigned long const, long>, std::_Const_traits<std::pair<unsigned long const, long> > > std::_Rb_tree<unsigned long, std::pair<unsigned long const, long>, std::_Select1st<std::pair<unsigned long const, long> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, long> > >::find(unsigned long const & a0) const { Did('F', (long)this, a0); return std::_Rb_tree_iterator<std::pair<unsigned long const, long>, std::_Const_traits<std::pair<unsigned long const, long> > >(g_found); }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)W((void*)this, 4); }
char const CCharString::NullChar = 0;
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long a0) { Did('P', (long)this, a0); ++g_effects[1]; return CDefPointer<CDefClassBase>((long)g_effects, 0); }
CCharString::~CCharString() { --g_strings; ((long*)v)[1] = 1; }
unsigned long __fastcall CCRC::Calc(unsigned long a0, void const * a1, unsigned long a2) { Did('H', a0, a2); if (strcmp((const char*)a1, "CAST_EFFECT")) ++g_bad; return 0x9999; }
unsigned long CTCSoundPlayer::PlayAttachedCriteria(CCharString const & a0, bool a1, bool a2, bool a3, long a4) { Did('Y', (long)this, a1 << 16 | a2 << 8 | (int)a3, a4); if (strcmp(*(const char**)a0.v, "SOUND")) ++g_bad; return 0; }
CThing * __fastcall CTCSpecialAbilities::CreateParticleEffect(long a0, C3DVector const & a1) { Did('E', a0, (long)&a1); return 0; }
C3DVector const & CThing::GetPos() const { Did('p', (long)this); return *(C3DVector*)0x7000; }
void CTCMultiArrow::CreateAmmoEffect() { Did('C', (long)this); }
void CTCMultiArrow::ApplyEffectOnWeapon(CThing * a0) { Did('W', (long)this, (long)a0); }
void CThingCreatureBase::MakeNoise(CCharString const & a0) { Did('N', (long)this); if (strcmp(*(const char**)a0.v, "SIMPLE_NOISE")) ++g_bad; }
long CTCInventoryAbilities::GetAbilityLevel(EHeroAbility a0) const { Did('L', (long)this, a0); return g_level; }
template<> bool CDefinitionManager::GetDef<CSpecialAbilitiesMultiArrowDef>(long a0, CDefPointer<CSpecialAbilitiesMultiArrowDef const> * a1) const { Did('G', (long)this, a0, (long)a1); *(long*)a1 = (long)g_def; return true; }
long CDefinitionManager::GetGlobalIndexFromClassIndex(CCharString const & a0, long a1) const { Did('I', (long)this, a1); if (strcmp(*(const char**)a0.v, "SPECIAL_ABILITIES_MULTI_ARROW_DEF")) ++g_bad; return 0x123; }
CGameDefinitionManager & __fastcall CGameDefinitionManager::Get() { return *(CGameDefinitionManager*)0x74; }
int main()
{
    g_read = g_did = 0;
    static long parent[0x80], def[0x24], effects[0x10], weapons[0x60], manager; long pairs[4][2] = { { 0x10, 0x1000 }, { 0x13, (long)weapons }, { 0x6f, 0x6f00 }, { 0, 0x13 } }, arrow[0x14], head[6], node[6]; int i, k; static void* table[15]; table[1] = (void*)Gone; table[14] = (void*)SubDef;
    g_def = def; g_effects = effects; g_found = node; CMainGameComponent::ConstantFPS = 25; def[0] = (long)table; def[1] = 1; def[7] = (long)&manager; effects[0] = (long)table; effects[10] = (long)head; node[5] = 0x5000; W(weapons, 0x145) = 0x44; W(weapons, 0x13c) = W(weapons, 0x138) = 0x45; def[0x18] = 0x60; F(def, 0x5c) = 0.5f; F(def, 0x58) = 9;
    for (i = 0; i < 4; ++i) { def[0xf + i] = 11 + 10 * i; def[0x13 + i] = 2 + i; }
    for (k = 0; k < 192; ++k) { g_fill = k < 64 ? 0x5a : k < 128 ? 0xa5 : 0;
        bool hero = (k & 1) != 0, sound = (k & 2) != 0, sub = (k & 4) != 0, effect = (k & 8) != 0; int level = k >> 4 & 3; g_level = hero ? level : 77; g_sub = sub; g_found = effect ? node : head; effects[1] = 1; memset(parent, 0, sizeof parent); parent[0x11] = (long)pairs; parent[0x12] = (long)(pairs + 3); parent[8] = 1 << 19 | (sound ? 1 << 16 : 0); parent[11] = hero ? 1 << 15 : ~(1 << 15);
        memset(arrow, 0x55, sizeof arrow); arrow[1] = (long)parent; arrow[7] = hero ? 3 - level : level; FILL; ((CTCMultiArrow*)arrow)->Init();
        WAS 'I', 0x74, 1); WAS 'G', 0x74, 0x123, (long)(arrow + 3)); if (hero) WAS 'L', 0x6f00, 0x11); WAS 'N', (long)parent); WAS 'W', (long)arrow, 0x44); WAS 'C', (long)arrow); WAS 'S', (long)def); if (sub) { WAS 'P', (long)&manager, 0x321); WAS 'H', 0, 11); WAS 'F', (long)(effects + 10), 0x9999); if (effect) { WAS 'p', (long)parent); WAS 'E', 0x5000, 0x7000); } } if (sound) { WAS 'T', 0x60); WAS 'Y', 0x1000, 0x010000, -1); } END;
        int shots = 11 + 10 * level, volley = 2 + level; CHECK(arrow[4] == shots && arrow[5] == volley && arrow[6] == shots / volley && arrow[7] == level && arrow[9] == shots / volley && arrow[10] == 12 && arrow[11] == 12 && arrow[8] == 0x55555555 && arrow[2] == 0x55555555 && arrow[12] == 0x55555555); CHECK(effects[1] == 1 && g_strings == 0);
    }
    g_fill = 0x5a; effects[1] = 0; g_sub = true; g_found = node; arrow[1] = (long)parent; parent[8] = 1 << 19; FILL; ((CTCMultiArrow*)arrow)->Init(); CHECK(g_calls[g_did - 1].What == 'r' && g_calls[g_did - 1].A[0] == (long)effects); g_read = g_did; END;
    long one[2][2] = { { 0x70, 0x7000 }, { 0, 0x7001 } }; parent[0x11] = (long)one; parent[0x12] = (long)(one + 1); one[1][1] = (long)weapons; parent[8] = 1 << 19 | 1 << 16; parent[11] = 1 << 15; g_sub = false; FILL; ((CTCMultiArrow*)arrow)->Init(); WAS 'I', 0x74, 1); WAS 'G', 0x74, 0x123, (long)(arrow + 3)); WAS 'L', (long)weapons, 0x11); WAS 'N', (long)parent); WAS 'W', (long)arrow, 0x44); g_read += 3; WAS 'Y', (long)weapons, 0x010000, -1); END;
    long high[4][2] = { { 0x11, 0x7100 }, { 0x14, 0x7200 }, { 0x70, 0x7300 }, { 0, (long)weapons } }; parent[0x11] = (long)high; parent[0x12] = (long)(high + 3); FILL; ((CTCMultiArrow*)arrow)->Init(); g_read = 2; WAS 'L', (long)weapons, 0x11); WAS 'N', (long)parent); WAS 'W', (long)arrow, 0x44); g_read += 3; WAS 'Y', (long)weapons, 0x010000, -1); END;
    if (g_bad) { printf("007cc4d0 FAIL\n"); return 1; }
    printf("007cc4d0_TEST PASS\n");
    return 0;
}
