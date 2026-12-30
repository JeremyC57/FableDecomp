// Behaviour test of 0x0094FEB0, run on the object of the row: every round the creature waits and turns a tenth of the way, until the time is over; without a living enemy, or when it has to stop, the group ends
#define ROW "0094feb0"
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
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static long g_frame; static bool g_stop; static int g_turn; static void* __fastcall GetSet(void* self, int) { Did('G', (long)self); return (void*)0x500; } static void __fastcall SetSet(void* self, int, const float* v) { Did('S', (long)self, (long)v[0], (long)v[5]); }
class CAIStateGroup_JackDragon;
class C3DVector;
class CMainGameComponent;
class CBaseIntelligentPointer;
class CBaseObject;
class CAIStateGroupBase;
class CRightHandedSet;
enum EAIActionReturn { };
class CWorld;
class CAIStateGroup_JackDragon { private: void StayIdleAndTurnToFace(float a0, C3DVector const & a1);  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static long ConstantFPS;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CAIStateGroupBase { public: void Terminate(); protected: bool IsStopping() const; protected: EAIActionReturn AIAction_DoNothing(); protected: CWorld & GetWorld() const;  friend int __cdecl ::main(); };
class CRightHandedSet { public: CRightHandedSet Interpolate(CRightHandedSet const & a0, float a1) const;  public: float v[6]; friend int __cdecl ::main(); };
class CWorld { public: static long __fastcall GetFrame();  friend int __cdecl ::main(); };
long CMainGameComponent::ConstantFPS;
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
void CAIStateGroupBase::Terminate() { Did('t', (long)this); }
bool CAIStateGroupBase::IsStopping() const { Did('i', (long)this); return g_stop; }
CRightHandedSet CRightHandedSet::Interpolate(CRightHandedSet const & a0, float a1) const { const float* v = (const float*)&a0; if (!g_turn && (((const long*)v)[0] || ((const long*)v)[1] || v[2] != 1)) ++g_bad; Did('I', (long)this, (long)v[0], (long)v[2], (long)(v[3] + 100 * v[1] + 10000 * v[4] + 1000000 * v[5])); if (a1 != 0.1f) ++g_bad; CRightHandedSet r; ++g_turn; for (int i = 0; i < 6; ++i) r.v[i] = g_turn * 10.0f + 1 + i; return r; }
EAIActionReturn CAIStateGroupBase::AIAction_DoNothing() { Did('n', (long)this); return *(EAIActionReturn*)this; }
long __fastcall CWorld::GetFrame() { Did('f'); long f = g_frame; g_frame += 15; return f; }
CWorld & CAIStateGroupBase::GetWorld() const { Did('W', (long)this); return *(CWorld*)0x600; }
int main()
{
    static long self[8], brain[8], creature[0x60], enemy[0x60], body[2]; static void* table[80]; table[72] = (void*)GetSet; table[75] = (void*)SetSet; body[0] = (long)table; self[1] = (long)brain; brain[6] = (long)creature; creature[0x18] = (long)body; self[6] = (long)enemy; float to[3] = { 1, 2, 3 }; g_frame = 100; CMainGameComponent::ConstantFPS = 30;
    long me = (long)self, b = (long)body; CAIStateGroup_JackDragon* s = (CAIStateGroup_JackDragon*)self; const C3DVector& face = *(const C3DVector*)to; (Dirty(), s)->StayIdleAndTurnToFace(1.5f, face); WAS 'W', me); WAS 'f'); for (int i = 0; i < 3; ++i) { WAS 'n', me); WAS 'G', b); WAS 'I', 0x500, i ? i * 10 + 1 : 0, i ? i * 10 + 3 : 1, i ? (i * 10 + 4) + 100 * (i * 10 + 2) + 10000 * (i * 10 + 5) + 1000000 * (i * 10 + 6) : 3020001); WAS 'S', b, i * 10 + 11, i * 10 + 16); WAS 'i', me); WAS 'W', me); WAS 'f'); } END;
    (Dirty(), s)->StayIdleAndTurnToFace(1.51f, face); CHECK(g_did == 2 + 4 * 7); g_did = 0; g_turn = 0; g_stop = true; (Dirty(), s)->StayIdleAndTurnToFace(9, face); WAS 'W', me); WAS 'f'); WAS 'n', me); WAS 'G', b); WAS 'I', 0x500, 0, 1, 3020001); WAS 'S', b, 11, 16); WAS 'i', me); WAS 't', me); END;
    ((char*)enemy)[0x91] = 1; (Dirty(), s)->StayIdleAndTurnToFace(9, face); CHECK(g_did == 7 && g_calls[6].What == 't'); g_did = 0; self[6] = 0; (Dirty(), s)->StayIdleAndTurnToFace(0, face); CHECK(g_did == 7 && g_calls[6].What == 't');
    if (g_bad) { printf("0094feb0 FAIL\n"); return 1; }
    printf("0094feb0_TEST PASS\n");
    return 0;
}
