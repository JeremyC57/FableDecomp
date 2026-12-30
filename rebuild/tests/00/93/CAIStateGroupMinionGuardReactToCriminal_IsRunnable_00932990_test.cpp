// Behaviour test of 0x00932990, run on the object of the row: only for a criminal hero of the village whom the guard perceives: yes without a warning text, else when nobody alive deals with him
#define ROW "00932990"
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
static long g_hero, g_village, g_seen, g_text; static bool g_criminal, g_same, g_perceived, g_empty;
class CAIStateGroup_MinionGuardReactToCriminal;
template <class> class CBasicString;
class CBaseIntelligentPointer;
class CBaseObject;
class CCharString;
class CTCVillage;
class CTCPerceiveThing;
class CThingPlayerCreature;
template <class> class CIntelligentPointer;
class CThing;
class CPlayer;
class CPlayerManager;
class CAIStateGroupBase;
class CTCVillageMember;
class CAIStateGroup_MinionGuardReactToCriminal { public: virtual bool IsRunnable();  friend int __cdecl ::main(); };
template<> class CBasicString<char> { public: bool operator==(char const * a0) const;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: CBaseObject * GetPItem() const; public: void SetPItem(CBaseObject * a0); public: CBaseIntelligentPointer();  public: long Item; friend int __cdecl ::main(); };
class CCharString { public: ~CCharString();  public: long Id; explicit CCharString(long id) : Id(id) { } CCharString(const CCharString& other) : Id(other.Id) { } friend int __cdecl ::main(); };
class CTCVillage { public: CCharString GetWarningStringForCurrentCrimes(long a0, bool & a1, long & a2) const; public: bool IsHeroCriminal();  friend int __cdecl ::main(); };
class CTCPerceiveThing { public: bool IsThingPerceived() const; public: CThing const * GetPerceivedThing() const;  friend int __cdecl ::main(); };
class CPlayer { public: CThingPlayerCreature * GetPControlledCreature() const;  friend int __cdecl ::main(); };
class CPlayerManager { public: CPlayer & GetMainPlayer();  friend int __cdecl ::main(); };
class CAIStateGroupBase { protected: CPlayerManager & GetPlayerManager() const;  friend int __cdecl ::main(); };
class CTCVillageMember { public: CTCVillage * GetPVillage() const;  friend int __cdecl ::main(); };
bool CBasicString<char>::operator==(char const * a0) const { Did('e', (long)this); CHECK(*a0 == 0); return g_empty; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { --g_live; }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { Item = (long)a0; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Item = 0; ++g_live; }
void __cdecl operator delete(void * a0) { }
CCharString::~CCharString() { Did('x'); }
CCharString CTCVillage::GetWarningStringForCurrentCrimes(long a0, bool & a1, long & a2) const { Did('w', (long)this, a0); return CCharString(g_text); }
bool CTCPerceiveThing::IsThingPerceived() const { Did('?', (long)this); return g_perceived; }
template <class A0> bool __fastcall operator==(CBaseObject const * a0, CIntelligentPointer<CThingPlayerCreature> const & a1);
template<> bool __fastcall operator==<CThingPlayerCreature>(CBaseObject const * a0, CIntelligentPointer<CThingPlayerCreature> const & a1) { Did('=', (long)a0, (long)&a1); return g_same; }
CThing const * CTCPerceiveThing::GetPerceivedThing() const { Did('t', (long)this); return (const CThing*)g_seen; }
CThingPlayerCreature * CPlayer::GetPControlledCreature() const { Did('h', (long)this); return (CThingPlayerCreature*)g_hero; }
CPlayer & CPlayerManager::GetMainPlayer() { Did('p', (long)this); return *(CPlayer*)0x72; }
CPlayerManager & CAIStateGroupBase::GetPlayerManager() const { Did('m', (long)this); return *(CPlayerManager*)0x71; }
bool CTCVillage::IsHeroCriminal() { Did('c', (long)this); return g_criminal; }
CTCVillage * CTCVillageMember::GetPVillage() const { Did('v', (long)this); return (CTCVillage*)g_village; }
int main()
{
    static long m[0x20 / 4], brain[7], creature[0x60 / 4], village[0x100 / 4], hero[1], guard[0xa0 / 4]; long entries[4][2] = { { 0x23, 0x111 }, { 0x30, 0x999 }, { 0x34, 0x222 }, { 0x40, 0x333 } }; m[1] = (long)brain; brain[6] = (long)creature; creature[0x44 / 4] = (long)entries; creature[0x48 / 4] = (long)(entries + 3); creature[0x4c / 4] = (long)(entries + 4);
    CAIStateGroup_MinionGuardReactToCriminal* p = (CAIStateGroup_MinionGuardReactToCriminal*)m; g_hero = (long)hero; creature[0x24 / 4] = 0x100008; village[0xe0 / 4] = (long)guard; char* dead = (char*)guard + 0x91; *dead = 1;
#define RUN p->CAIStateGroup_MinionGuardReactToCriminal::IsRunnable()
#define SEEN WAS 'v', 0x111); WAS 'c', (long)village); WAS 'm', (long)m); WAS 'p', 0x71); WAS 'h', 0x72)
#define NEAR SEEN; WAS 't', 0x222); WAS 't', 0x222); WAS '=', 0x555, (long)m + 0x14); WAS '?', 0x222); WAS 'w', (long)village, 0)
    CHECK(!RUN); WAS 'v', 0x111); END; g_village = (long)village; CHECK(!RUN); WAS 'v', 0x111); WAS 'c', (long)village); END; g_criminal = true;
    creature[0x24 / 4] = 8; CHECK(!RUN); WAS 'v', 0x111); WAS 'c', (long)village); END; creature[0x24 / 4] = 0x100008; CHECK(m[0x18 / 4] == 0);
    CHECK(!RUN); SEEN; WAS 't', 0x222); END; CHECK(m[0x18 / 4] == (long)hero); g_seen = 0x555; CHECK(!RUN); SEEN; WAS 't', 0x222); WAS 't', 0x222); WAS '=', 0x555, (long)m + 0x14); END;
    g_same = true; CHECK(!RUN); SEEN; WAS 't', 0x222); WAS 't', 0x222); WAS '=', 0x555, (long)m + 0x14); WAS '?', 0x222); END; g_perceived = true;
    CHECK(RUN); NEAR; WAS 'x'); END; g_text = 0x666; g_empty = true; CHECK(RUN); NEAR; WAS 'e', 0x666); WAS 'x'); END;
    g_empty = false; CHECK(RUN); NEAR; WAS 'e', 0x666); WAS 'x'); END; village[0xe0 / 4] = 0; CHECK(RUN); NEAR; WAS 'e', 0x666); WAS 'x'); END; village[0xe0 / 4] = (long)guard; *dead = 2; CHECK(!RUN); NEAR; WAS 'e', 0x666); WAS 'x'); END;
    g_hero = 0; CHECK(!RUN); SEEN; END; CHECK(m[0x18 / 4] == 0 && g_live == 0);
    creature[0x24 / 4] = 0x100008; entries[0][0] = 0x24; g_village = 0; CHECK(!RUN); WAS 'v', 0x333); END;   // not in the map: the entry at the end
    if (g_bad) { printf("00932990 FAIL\n"); return 1; }
    printf("00932990_TEST PASS\n");
    return 0;
}
