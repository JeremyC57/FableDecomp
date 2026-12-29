// Behaviour test of 0x0093CAB0, run on the object of the row: the next node of the track (+0xd0) is taken, at the end of the track the start node, and without one nothing changes
#define ROW "0093cab0"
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
static long g_start;
class CAIStateGroup_NonVillageGuardPatrol;
class CBaseIntelligentPointer;
class CBaseObject;
class CThingTrackNode;
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: CBaseObject * GetPItem() const; public: void SetPItem(CBaseObject * a0); public: CBaseIntelligentPointer();  public: long Item; friend int __cdecl ::main(); };
class CAIStateGroup_NonVillageGuardPatrol { private: void FindNextGuardPatrolPosition();  friend int __cdecl ::main(); };
class CThingTrackNode { public: CThingTrackNode const * PeekTrackStartNode() const;  friend int __cdecl ::main(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Did('x', (long)this == g_temp); }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { if ((long)this == g_temp) Did('g'); else Did('G', (long)this); return (CBaseObject*)Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { if ((long)this == g_temp) { g_kind = *(long*)this; Did('s', 0, (long)a0); } else Did('S', (long)this, (long)a0); Item = (long)a0; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Item = 0x55555555; Did('c'); g_temp = (long)this; }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
CThingTrackNode const * CThingTrackNode::PeekTrackStartNode() const { Did('p', (long)this); return (const CThingTrackNode*)g_start; }
int main()
{
    static long raw[0x20], here[0x40], next[0x40], start[0x40]; int i; for (i = 0; i < 0x20; ++i) raw[i] = 0x55555555; W(raw, 0x18) = (long)here; W(here, 0xd0) = (long)next; g_start = (long)start;
#define GO ((CAIStateGroup_NonVillageGuardPatrol*)raw)->FindNextGuardPatrolPosition()
    GO; WAS 'G', (long)raw + 0x14); WAS 'c'); WAS 's', 0, (long)next); WAS 'g'); WAS 'S', (long)raw + 0x14, (long)next); WAS 'x', 1); END; CHECK(W(raw, 0x18) == (long)next); GO; WAS 'G', (long)raw + 0x14); WAS 'G', (long)raw + 0x14); WAS 'p', (long)next); WAS 'c'); WAS 's', 0, (long)start); WAS 'g'); WAS 'S', (long)raw + 0x14, (long)start); WAS 'x', 1); END; CHECK(W(raw, 0x18) == (long)start);
    g_start = 0; GO; WAS 'G', (long)raw + 0x14); WAS 'G', (long)raw + 0x14); WAS 'p', (long)start); END; for (i = 0; i < 0x20; ++i) CHECK(raw[i] == (i == 6 ? (long)start : 0x55555555));
    long m[2] = { 0, 0 }; g_temp = (long)m; ((*(void (__fastcall**)(void*, int, unsigned))g_kind)(m, 0, 0)); WAS 'x', 1); END;
    if (g_bad) { printf("0093cab0 FAIL\n"); return 1; }
    printf("0093cab0_TEST PASS\n");
    return 0;
}
