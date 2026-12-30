// Behaviour test of 0x0083C690, run on the object of the row: every player whose living hero stands in the square is counted, and the events of the switch hear of it
#define ROW "0083c690"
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
static void *g_self, *g_hero[4]; static float g_at; static int g_valid; static long g_event[4];
class CThingSwitch;
class CTCEntityEvents;
namespace NEntityEvents { class CEventBase; }
namespace NEntityEvents { class CEventTriggered; }
class CThing;
class CPlayer;
class CThingPlayerCreature;
class CPlayerManager;
class CInitBaseClass;
class CThingPhysical;
class C3DVector;
class CThingSwitch { protected: void SwitchTriggerPlayerOnlyMultipleTimesInArea();  friend int __cdecl ::main(); };
class CTCEntityEvents { public: void AddEvent(NEntityEvents::CEventBase * a0);  friend int __cdecl ::main(); };
namespace NEntityEvents { class CEventTriggered { public: CEventTriggered(CThing & a0);  friend int __cdecl ::main(); }; }
class CThing { protected: CPlayerManager & GetPlayerManager(); protected: CPlayerManager const & PeekPlayerManager() const;  friend int __cdecl ::main(); };
class CPlayer { public: CThingPlayerCreature * GetPControlledCreature() const;  friend int __cdecl ::main(); };
class CPlayerManager { public: CPlayer & GetPlayer(long a0); public: CPlayer const & GetPlayer(long a0) const;  friend int __cdecl ::main(); };
class CInitBaseClass { public: bool IsValid() const;  friend int __cdecl ::main(); };
class CThingPhysical { public: C3DVector const & PeekPos() const;  friend int __cdecl ::main(); };
void CTCEntityEvents::AddEvent(NEntityEvents::CEventBase * a0) { Did('a', (long)this, (long)a0); }
NEntityEvents::CEventTriggered::CEventTriggered(CThing & a0) { Did('c', (long)this, (long)&a0); }
void * __cdecl operator new(unsigned int a0) { Did('n', a0); return g_event; }
CThingPlayerCreature * CPlayer::GetPControlledCreature() const { return (CThingPlayerCreature*)g_hero[(long)this & 15]; }
CPlayer & CPlayerManager::GetPlayer(long a0) { CHECK((long)this == 0x70); return *(CPlayer*)(0x100 + a0); }
CPlayerManager & CThing::GetPlayerManager() { return *(CPlayerManager*)0x70; }
bool CInitBaseClass::IsValid() const { return (g_valid >> ((long)this & 15) & 1) != 0; }
CPlayer const & CPlayerManager::GetPlayer(long a0) const { CHECK((long)this == 0x70); return *(CPlayer*)(0x100 + a0); }
CPlayerManager const & CThing::PeekPlayerManager() const { return *(const CPlayerManager*)0x70; }
C3DVector const & CThingPhysical::PeekPos() const { if ((void*)this == g_self) { static float at[3]; at[0] = g_at; at[1] = 2 * g_at; return *(const C3DVector*)at; } return *(const C3DVector*)((const char*)this + 4); }
int main()
{
    static long m[0xf0 / 4], hero[3][0xa0 / 4], entries[3][2] = { { 0x42, 0x1234 }, { 0x50, 0x5678 }, { 0, 0x777 } }; CThingSwitch* p = (CThingSwitch*)m; int i; g_self = m; g_at = 10.0f; F(m, 0xd0) = 2.0f; for (i = 0; i < 3; ++i) g_hero[i] = hero[i]; g_valid = 7;
#define RUN p->CThingSwitch::SwitchTriggerPlayerOnlyMultipleTimesInArea()
    static const struct { float X, Y; int In; } c[] = { { 10, 20, 1 }, { 8, 20, 1 }, { 12, 20, 0 }, { 11.75f, 20, 1 }, { 7.75f, 20, 0 }, { 10, 18, 1 }, { 10, 22, 0 }, { 10, 17.75f, 0 }, { 10, 21.75f, 1 } };
    for (i = 0; i < 9; ++i) { F(hero[0], 4) = c[i].X; F(hero[0], 8) = c[i].Y; m[0xe4 / 4] = 0; RUN; if (m[0xe4 / 4] != c[i].In) { CHECK(!"place"); printf("case %d %ld\n", i, m[0xe4 / 4]); } } END;
    for (i = 0; i < 3; ++i) { F(hero[i], 4) = 10; F(hero[i], 8) = 20; } m[0xe4 / 4] = 5; RUN; CHECK(m[0xe4 / 4] == 8); ((char*)hero[1])[0x91] = 1; RUN; CHECK(m[0xe4 / 4] == 10); ((char*)hero[1])[0x91] = 2; g_valid = 5; RUN; CHECK(m[0xe4 / 4] == 12); g_valid = 15; RUN; CHECK(m[0xe4 / 4] == 15); END;
    m[0x44 / 4] = (long)entries; m[0x48 / 4] = (long)(entries + 2); m[0x4c / 4] = (long)entries; m[0x28 / 4] = 4; g_valid = 1; RUN; WAS 'n', 0x10); WAS 'c', (long)g_event, (long)hero[0]); WAS 'a', 0x1234, (long)g_event); END;
    entries[0][0] = 0x43; RUN; WAS 'n', 0x10); WAS 'c', (long)g_event, (long)hero[0]); WAS 'a', 0x777, (long)g_event); END;   // not in the map: the entry at the end
    m[0x28 / 4] = ~4; RUN; END;
    if (g_bad) { printf("0083c690 FAIL\n"); return 1; }
    printf("0083c690_TEST PASS\n");
    return 0;
}
