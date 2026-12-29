// Behaviour test of 0x0093CB20, run on the object of the row: the guard walks to the node; busy (4) asks again, arrived (2) goes on to the next node or the start node until there is none, any other answer ends the group
#define ROW "0093cb20"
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
static long g_temp, g_kind;    // the pointer made last, and its table when its item is set
static long g_start, g_pos[3], g_result[4], g_to[4]; static int g_move;
class CAIStateGroup_NonVillageGuardPatrol;
class CBaseIntelligentPointer;
class CBaseObject;
class CAIStateGroupBase;
class CThingTrackNode;
enum EAIActionReturn { };
enum EAIActionRepeat { };
class C3DVector;
enum EMovementType { };
class CThing;
class CThingPhysical;
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: CBaseObject * GetPItem() const; public: void SetPItem(CBaseObject * a0); public: CBaseIntelligentPointer();  public: long Item; friend int __cdecl ::main(); };
class C3DVector {  public: float X, Y, Z; friend int __cdecl ::main(); };
class CAIStateGroup_NonVillageGuardPatrol { public: virtual void Update();  friend int __cdecl ::main(); };
class CAIStateGroupBase { public: void Terminate(); protected: EAIActionReturn AIAction_MoveToPos(EAIActionRepeat a0, C3DVector a1, bool & a2, EMovementType a3, bool a4, bool a5, CThing const * a6, bool a7, float a8);  friend int __cdecl ::main(); };
class CThingTrackNode { public: CThingTrackNode const * PeekTrackStartNode() const;  friend int __cdecl ::main(); };
class CThingPhysical { public: C3DVector const & PeekPos() const;  friend int __cdecl ::main(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Did('x', (long)this == g_temp); }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { if ((long)this == g_temp) Did('g'); else Did('G', (long)this); return (CBaseObject*)Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { if ((long)this == g_temp) { g_kind = *(long*)this; Did('s', 0, (long)a0); } else Did('S', (long)this, (long)a0); Item = (long)a0; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Item = 0x55555555; Did('c'); g_temp = (long)this; }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
void CAIStateGroupBase::Terminate() { Did('T', (long)this); }
CThingTrackNode const * CThingTrackNode::PeekTrackStartNode() const { Did('p', (long)this); return (const CThingTrackNode*)g_start; }
EAIActionReturn CAIStateGroupBase::AIAction_MoveToPos(EAIActionRepeat a0, C3DVector a1, bool & a2, EMovementType a3, bool a4, bool a5, CThing const * a6, bool a7, float a8) { Did('m', (long)this, a0, *(long*)&a1.X, *(long*)&a1.Y); Did('n', *(long*)&a1.Z, a3, a4 * 2 + a5, (long)a6); Did('v', a7, *(long*)&a8, a2); a2 = true; long to = g_to[g_move]; if (to != 1) *(long*)((char*)this + 0x18) = to; return (EAIActionReturn)g_result[g_move++]; }
C3DVector const & CThingPhysical::PeekPos() const { Did('o', (long)this); return *(const C3DVector*)g_pos; }
int main()
{
    static long raw[0x20], here[0x40], next[0x40]; const long P = (long)raw + 0x14; g_pos[0] = 0x3f800000; g_pos[1] = 0x40000000; g_pos[2] = 0x40400000; g_start = 0;
#define GO(a, b, c) g_move = 0; g_result[0] = a; g_result[1] = b; g_result[2] = c; g_to[0] = g_to[1] = g_to[2] = 1; ((CAIStateGroup_NonVillageGuardPatrol*)raw)->CAIStateGroup_NonVillageGuardPatrol::Update()
    W(raw, 0x18) = 0; GO(0, 0, 0); WAS 'G', P); END; W(raw, 0x18) = (long)here; W(here, 0xd0) = (long)next;
    GO(1, 0, 0); WAS 'G', P); WAS 'G', P); WAS 'o', (long)here); WAS 'm', (long)raw, 2, g_pos[0], g_pos[1]); WAS 'n', g_pos[2], 3, 3, 0); WAS 'v', 1, 0, 0); WAS 'G', P); WAS 'T', (long)raw); END; CHECK(g_move == 1);
    GO(4, 4, 3); WAS 'G', P); WAS 'G', P); WAS 'o', (long)here); WAS 'm', (long)raw, 2, g_pos[0], g_pos[1]); WAS 'n', g_pos[2], 3, 3, 0); WAS 'v', 1, 0, 0); WAS 'G', P); WAS 'G', P); WAS 'o', (long)here); WAS 'm', (long)raw, 2, g_pos[0], g_pos[1]); WAS 'n', g_pos[2], 3, 3, 0); WAS 'v', 1, 0, 1); WAS 'G', P); WAS 'G', P); WAS 'o', (long)here); WAS 'm', (long)raw, 2, g_pos[0], g_pos[1]); WAS 'n', g_pos[2], 3, 3, 0); WAS 'v', 1, 0, 1); WAS 'G', P); WAS 'T', (long)raw); END; CHECK(g_move == 3);
    GO(4, 2, 0); WAS 'G', P); WAS 'G', P); WAS 'o', (long)here); WAS 'm', (long)raw, 2, g_pos[0], g_pos[1]); WAS 'n', g_pos[2], 3, 3, 0); WAS 'v', 1, 0, 0); WAS 'G', P); WAS 'G', P); WAS 'o', (long)here); WAS 'm', (long)raw, 2, g_pos[0], g_pos[1]); WAS 'n', g_pos[2], 3, 3, 0); WAS 'v', 1, 0, 1); WAS 'G', P); WAS 'G', P); WAS 'c'); WAS 's', 0, (long)next); WAS 'g'); WAS 'S', (long)raw + 0x14, (long)next); WAS 'x', 1); WAS 'G', P); WAS 'G', P); WAS 'o', (long)next); WAS 'm', (long)raw, 2, g_pos[0], g_pos[1]); WAS 'n', g_pos[2], 3, 3, 0); WAS 'v', 1, 0, 1); WAS 'G', P); WAS 'T', (long)raw); END; CHECK(W(raw, 0x18) == (long)next && g_move == 3);
    g_start = (long)here; GO(2, 0, 0); WAS 'G', P); WAS 'G', P); WAS 'o', (long)next); WAS 'm', (long)raw, 2, g_pos[0], g_pos[1]); WAS 'n', g_pos[2], 3, 3, 0); WAS 'v', 1, 0, 0); WAS 'G', P); WAS 'G', P); WAS 'G', P); WAS 'p', (long)next); WAS 'c'); WAS 's', 0, (long)here); WAS 'g'); WAS 'S', (long)raw + 0x14, (long)here); WAS 'x', 1); WAS 'G', P); WAS 'G', P); WAS 'o', (long)here); WAS 'm', (long)raw, 2, g_pos[0], g_pos[1]); WAS 'n', g_pos[2], 3, 3, 0); WAS 'v', 1, 0, 1); WAS 'G', P); WAS 'T', (long)raw); END; CHECK(W(raw, 0x18) == (long)here);
    W(here, 0xd0) = 0; g_start = 0; GO(2, 5, 0); WAS 'G', P); WAS 'G', P); WAS 'o', (long)here); WAS 'm', (long)raw, 2, g_pos[0], g_pos[1]); WAS 'n', g_pos[2], 3, 3, 0); WAS 'v', 1, 0, 0); WAS 'G', P); WAS 'G', P); WAS 'G', P); WAS 'p', (long)here); WAS 'G', P); WAS 'G', P); WAS 'o', (long)here); WAS 'm', (long)raw, 2, g_pos[0], g_pos[1]); WAS 'n', g_pos[2], 3, 3, 0); WAS 'v', 1, 0, 1); WAS 'G', P); WAS 'T', (long)raw); END; CHECK(g_move == 2);
    long m[2] = { 0, 0 }; g_temp = (long)m; ((*(void (__fastcall**)(void*, int, unsigned))g_kind)(m, 0, 0)); WAS 'x', 1); END;
    if (g_bad) { printf("0093cb20 FAIL\n"); return 1; }
    printf("0093cb20_TEST PASS\n");
    return 0;
}
