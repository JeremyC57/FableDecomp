// Behaviour test of 0x00933310, run on the object of the row: with an open bribe the living hero is taken; within four seconds of a bribe, and seven after the last answer, he counts as having paid
#define ROW "00933310"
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
static long g_hero, g_frame;
class CAIStateGroup_MinionGuardReactToBribe;
class CMainGameComponent;
class CBaseIntelligentPointer;
class CBaseObject;
class CWorld;
class CPlayer;
class CThingPlayerCreature;
class CPlayerManager;
class CAIStateGroupBase;
class CAIStateGroup_MinionGuardReactToBribe { public: virtual bool IsRunnable();  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static long ConstantFPS;  public: static void Set(long frames) { ConstantFPS = frames; } friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: void SetPItem(CBaseObject * a0); public: CBaseObject * GetPItem() const; public: CBaseIntelligentPointer();  public: long Item; friend int __cdecl ::main(); };
class CWorld { public: static long __fastcall GetFrame();  friend int __cdecl ::main(); };
class CPlayer { public: CThingPlayerCreature * GetPControlledCreature() const;  friend int __cdecl ::main(); };
class CPlayerManager { public: CPlayer & GetMainPlayer();  friend int __cdecl ::main(); };
class CAIStateGroupBase { protected: CPlayerManager & GetPlayerManager() const;  friend int __cdecl ::main(); };
long CMainGameComponent::ConstantFPS;
CBaseIntelligentPointer::~CBaseIntelligentPointer() { --g_live; }
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { Item = (long)a0; }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)Item; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Item = 0; ++g_live; }
void __cdecl operator delete(void * a0) { }
long __fastcall CWorld::GetFrame() { Did('f'); return g_frame; }
CThingPlayerCreature * CPlayer::GetPControlledCreature() const { Did('h', (long)this); return (CThingPlayerCreature*)g_hero; }
CPlayer & CPlayerManager::GetMainPlayer() { Did('p', (long)this); return *(CPlayer*)0x72; }
CPlayerManager & CAIStateGroupBase::GetPlayerManager() const { Did('m', (long)this); return *(CPlayerManager*)0x71; }
int main()
{
    static long m[0x24 / 4], brain[7], creature[0x60 / 4], bribe[0x44 / 4], hero[0xa0 / 4]; long entries[3][2] = { { 0xb0, 0 }, { 0xb4, (long)bribe }, { 0xb8, 0 } }; m[1] = (long)brain; brain[6] = (long)creature; creature[0x44 / 4] = (long)entries; creature[0x48 / 4] = (long)(entries + 3); creature[0x4c / 4] = (long)entries; g_hero = (long)hero;
    CAIStateGroup_MinionGuardReactToBribe* p = (CAIStateGroup_MinionGuardReactToBribe*)m; CMainGameComponent::Set(30); long& pending = bribe[0x10 / 4]; long& offered = bribe[0x40 / 4]; long& reacted = m[0x1c / 4]; char* paid = (char*)m + 0x20; *paid = 5; char* dead = (char*)hero + 0x91;
#define RUN p->CAIStateGroup_MinionGuardReactToBribe::IsRunnable()
#define HERO WAS 'm', (long)m); WAS 'p', 0x71); WAS 'h', 0x72)
    CHECK(!RUN); END; creature[0x34 / 4] = 0x100000; pending = -1; CHECK(RUN); HERO; END; CHECK(*paid == 0 && m[0x18 / 4] == (long)hero);
    pending = 0; offered = 1000; reacted = 909; *paid = 5; g_frame = 1119; CHECK(RUN); WAS 'f'); HERO; END; CHECK(*paid == 1);
    *paid = 5; g_frame = 1120; CHECK(!RUN); WAS 'f'); END; g_frame = 1000; reacted = 910; CHECK(!RUN); WAS 'f'); END; reacted = 909; *dead = 1; CHECK(!RUN); WAS 'f'); HERO; END; CHECK(*paid == 5);
    pending = -1; CHECK(!RUN); HERO; WAS 'f'); HERO; END; CHECK(*paid == 5); g_hero = 0; g_frame = 5000; CHECK(!RUN); HERO; WAS 'f'); END; CHECK(m[0x18 / 4] == 0 && g_live == 0);
    entries[1][0] = 0xb5; creature[0x48 / 4] = (long)(entries + 2); static long other[0x44 / 4]; entries[2][1] = (long)other; other[0x40 / 4] = 9000; g_hero = (long)hero; *dead = 2; CHECK(RUN); WAS 'f'); HERO; END; CHECK(*paid == 1);   // not in the map: the entry at the end
    if (g_bad) { printf("00933310 FAIL\n"); return 1; }
    printf("00933310_TEST PASS\n");
    return 0;
}
