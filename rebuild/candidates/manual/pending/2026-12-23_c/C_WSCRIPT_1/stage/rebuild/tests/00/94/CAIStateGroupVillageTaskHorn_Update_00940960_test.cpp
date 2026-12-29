// Behaviour test of 0x00940960, run on the object of the row: the horn task is accepted, the thing walks to the action point of the horn, uses it three times and reports the task done; whatever ends it early only ends the group
#define ROW "00940960"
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
static bool g_accept; static int g_ask, g_moves, g_acts, g_lose; static const long* g_move; static const long* g_act; static long* g_task; static long g_made;
static bool __fastcall Assigned(void* self, int, long creature) { Did('?', (long)self, creature); return g_ask-- > 0; }
class CAIStateGroup_VillageTaskHorn;
class CBaseIntelligentPointer;
class CCreatureActionBase;
class CBaseObject;
class CAIStateGroupBase;
class CTCVillage;
class CVillageTaskHorn;
template <class> class CIntelligentPointer;
enum EAIActionReturn { };
class CCreatureAction_UseObject;
class CThingCreatureBase;
class CThing;
enum EAIActionRepeat { };
class C3DVector;
enum EMovementType { };
namespace NGraphicAppearance { class CTCGraphicAppearance; }
class CCharString;
class CRightHandedSet;
class CTCVillageMember;
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: CBaseObject * GetPItem() const; public: void SetPItem(CBaseObject * a0); public: CBaseIntelligentPointer();  public: long Item; friend int __cdecl ::main(); };
template<> class CIntelligentPointer<CVillageTaskHorn> : public CBaseIntelligentPointer {  friend int __cdecl ::main(); };
class C3DVector {  public: long X, Y, Z; friend int __cdecl ::main(); };
class CAIStateGroup_VillageTaskHorn { public: virtual void Update();  friend int __cdecl ::main(); };
class CCreatureActionBase { public: virtual ~CCreatureActionBase();  friend int __cdecl ::main(); };
class CAIStateGroupBase { public: void Terminate(); protected: EAIActionReturn AIAction_PerformActionAndWait(CCreatureActionBase const & a0, bool a1); protected: EAIActionReturn AIAction_MoveToPosProximity(EAIActionRepeat a0, C3DVector a1, float a2, bool & a3, EMovementType a4, bool a5, bool a6, bool a7, CThing const * a8, bool a9, float a10);  friend int __cdecl ::main(); };
class CTCVillage { public: void SetHornTaskAsCompleted(CIntelligentPointer<CVillageTaskHorn> a0); public: bool SetHornTaskAsAcceptedByThing(CVillageTaskHorn & a0, CThing const & a1);  friend int __cdecl ::main(); };
class CCreatureAction_UseObject { public: CCreatureAction_UseObject(CThingCreatureBase & a0, CThing & a1, bool a2);  friend int __cdecl ::main(); };
class CThing { public: C3DVector const & GetPos() const;  friend int __cdecl ::main(); };
namespace NGraphicAppearance { class CTCGraphicAppearance { public: bool GetDummyObject(CCharString const & a0, long a1, unsigned long a2, C3DVector & a3, CRightHandedSet & a4, float a5) const;  friend int __cdecl ::main(); }; }
class CCharString {  public: long Id; CCharString() : Id(0x41) { } friend int __cdecl ::main(); };
class CTCVillageMember { public: CTCVillage * GetPVillage() const;  friend int __cdecl ::main(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Did('x', Item); --g_live; }
CCreatureActionBase::~CCreatureActionBase() { Did('b', (long)this == g_made); --g_live; }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { Did('G', Item); return (CBaseObject*)Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { Did('s', (long)a0); Item = (long)a0; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Item = 0; Did('c'); ++g_live; }
void __cdecl operator delete(void * a0) { }
void CAIStateGroupBase::Terminate() { Did('T', (long)this); }
void CTCVillage::SetHornTaskAsCompleted(CIntelligentPointer<CVillageTaskHorn> a0) { Did('C', (long)this, a0.Item); }
EAIActionReturn CAIStateGroupBase::AIAction_PerformActionAndWait(CCreatureActionBase const & a0, bool a1) { Did('w', (long)this, (long)&a0 == g_made, a1); long r = g_act[g_acts++]; if (g_lose == 1000 + g_acts) *g_task = 0; return (EAIActionReturn)r; }
CCreatureAction_UseObject::CCreatureAction_UseObject(CThingCreatureBase & a0, CThing & a1, bool a2) { g_made = (long)this; memset(this, 0, 0xb0); W(this, 0xa8 + 4) = 0x55; ++g_live; ++g_live; Did('u', (long)&a0, (long)&a1, a2); }
EAIActionReturn CAIStateGroupBase::AIAction_MoveToPosProximity(EAIActionRepeat a0, C3DVector a1, float a2, bool & a3, EMovementType a4, bool a5, bool a6, bool a7, CThing const * a8, bool a9, float a10) { Did('m', (long)this, a0, a1.X, a1.Y); Did('n', a1.Z, *(long*)&a2, a3, a4); Did('o', a5 * 0x1000 + a6 * 0x100 + a7 * 0x10, (long)a8, a9 * 0x100, *(long*)&a10); a3 = true; long r = g_move[g_moves++]; if (g_lose == g_moves) *g_task = 0; return (EAIActionReturn)r; }
extern float const DELTA_NOTIONAL_ZERO = 0.1f;
bool NGraphicAppearance::CTCGraphicAppearance::GetDummyObject(CCharString const & a0, long a1, unsigned long a2, C3DVector & a3, CRightHandedSet & a4, float a5) const { Did('d', (long)this, a0.Id == 0x41 && a1 == 0 && a2 == 0 && a5 == 1.0f); a3.X = 0x11; a3.Y = 0x12; a3.Z = 0x13; return true; }
extern CCharString const ACTION_POINT = CCharString();
C3DVector const & CThing::GetPos() const { Did('p', (long)this); return *(C3DVector*)0; }
bool CTCVillage::SetHornTaskAsAcceptedByThing(CVillageTaskHorn & a0, CThing const & a1) { Did('H', (long)this, (long)&a0, (long)&a1); return g_accept; }
CTCVillage * CTCVillageMember::GetPVillage() const { Did('V', (long)this); return (CTCVillage*)0x900; }
int main()
{
    static long raw[0x10], brain[0x10], task[8], horn[0x40]; static void* table[0x10]; Clear(table, 0x10); table[7] = (void*)Assigned; int k, n; raw[1] = (long)brain; brain[6] = 0x600; raw[5] = 0x500; task[0] = (long)table; task[3] = (long)horn; W(horn, 0x64) = 0x640;
    // Accept: the village takes it. Ask: how often the task still says yes. Move, Act: the answers
    struct SCase { bool Task, Accept; int Ask; long Move[3]; long Act[3]; int Moves, Acts; bool Lost; }; static const SCase cases[] = { { false }, { true, false }, { true, true, 99, { 2 }, { 2, 2, 2 }, 1, 3 }, { true, true, 99, { 4, 4, 2 }, { 2, 2, 2 }, 3, 3 }, { true, true, 0, { 2 }, { 0 }, 1, 0 }, { true, true, 1, { 4, 4 }, { 0 }, 2, 0 },
        { true, true, 99, { 3 }, { 0 }, 1, 0 }, { true, true, 99, { 2 }, { 4 }, 1, 1 }, { true, true, 99, { 2 }, { 2, 3 }, 1, 2 }, { true, true, 2, { 2 }, { 2, 2, 2 }, 1, 2 }, { true, true, 99, { 4, 2 }, { 0 }, 2, 0, true }, { true, true, 99, { 2 }, { 2, 2 }, 1, 2, true } };
    for (k = 0; k < (int)(sizeof cases / sizeof cases[0]); ++k) {
        const SCase& q = cases[k]; raw[7] = q.Task ? (long)task : 0; g_accept = q.Accept; g_ask = q.Ask; g_move = q.Move; g_act = q.Act; g_moves = g_acts = 0; g_lose = q.Lost ? q.Acts ? 1000 + q.Acts : q.Moves : 0; g_task = raw + 7;
        ((CAIStateGroup_VillageTaskHorn*)raw)->CAIStateGroup_VillageTaskHorn::Update(); int asked = 0;
        WAS 'G', raw[7] || q.Lost ? (long)task : 0); if (q.Task) { WAS 'V', 0x500); WAS 'G', (long)task); WAS 'H', 0x900, (long)task, 0x600);
            if (q.Accept) { WAS 'G', (long)task); WAS 'G', (long)horn); WAS 'p', (long)horn); WAS 'd', 0x640, 1); bool on = true;
                for (n = 0; n < q.Moves; ++n) { WAS 'm', (long)raw, 2, 0x11, 0x12); WAS 'n', 0x13, 0x3dcccccd, 0, 3); WAS 'o', 0x1010, 0, 0x100, 0); bool lost = q.Lost && !q.Acts && n == q.Moves - 1; WAS 'G', lost ? 0 : (long)task); if (lost) { on = false; break; } WAS 'G', (long)task); WAS '?', (long)task, 0x600); if (++asked > q.Ask) { on = false; break; } }
                for (n = 0; on && n < q.Acts; ++n) { WAS 'u', 0x600, (long)horn, 1); WAS 'w', (long)raw, 1, 0); WAS 'x', 0x55); WAS 'b', 1); if (q.Act[n] != 2) { on = false; break; } bool lost = q.Lost && n == q.Acts - 1; WAS 'G', lost ? 0 : (long)task); if (lost) { on = false; break; } WAS 'G', (long)task); WAS '?', (long)task, 0x600); if (++asked > q.Ask) on = false; }
                if (on && q.Acts == 3) { WAS 'c'); WAS 'G', (long)task); WAS 's', (long)task); WAS 'C', 0x900, (long)task); WAS 'x', (long)task); }
        } } WAS 'T', (long)raw); END; CHECK(g_moves == q.Moves && g_acts == q.Acts && g_live == 0); if (g_bad) { printf("case %d\n", k); break; }
    }
    if (g_bad) { printf("00940960 FAIL\n"); return 1; }
    printf("00940960_TEST PASS\n");
    return 0;
}
