// Behaviour test of 0x00946850, run on the object of the row: the whole way to a used candle, and every place at which the group gives up
#define ROW "00946850"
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
static void Component(long* thing, int key, void* component) { static long pairs[8][6]; static int n; long* p = pairs[n++ & 7]; p[0] = key - 1; p[1] = 0x661; p[2] = key; p[3] = (long)component; p[4] = key + 1; p[5] = 0x662; thing[8 + key / 32] |= 1L << key % 32; thing[0x11] = (long)p; thing[0x12] = (long)(p + 6); }
static long* g_self; static void* g_action; static int g_need, g_walk, g_look, g_lose, g_end = 2, g_lookend = 2; static long g_used; static bool g_point;
class CAIStateGroup_LightHomeCandle;
class CBaseIntelligentPointer;
class CBaseObject;
class CAIStateGroupBase;
class CThing;
template <class> class CIntelligentPointer;
class CTCUserActionPointBase;
class CCreatureAction_UseObject;
enum EAIActionReturn { };
class CCreatureActionBase;
class CThingCreatureBase;
enum EAIActionRepeat { };
class C3DVector;
enum EMovementType { };
class CRightHandedSet;
class CAIStateGroup_LightHomeCandle { protected: virtual void Update(); public: bool IsCandleInNeedOfChanging(CThing const & a0) const;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CAIStateGroupBase { public: void Terminate(); protected: EAIActionReturn AIAction_PerformActionAndWait(CCreatureActionBase const & a0, bool a1); protected: EAIActionReturn AIAction_LookAtPos(EAIActionRepeat a0, C3DVector a1, long a2, float a3); protected: EAIActionReturn AIAction_MoveToPos(EAIActionRepeat a0, C3DVector a1, bool & a2, EMovementType a3, bool a4, bool a5, CThing const * a6, bool a7, float a8);  friend int __cdecl ::main(); };
class CThing { public: C3DVector const & GetPos() const;  friend int __cdecl ::main(); };
template<> class CIntelligentPointer<CThing> { public: CIntelligentPointer<CThing> & operator=(CIntelligentPointer<CThing> const & a0); public: CIntelligentPointer(CThing * a0);  public: long v[2]; friend int __cdecl ::main(); };
class CTCUserActionPointBase { public: void SetActionPointAsFree(long a0); public: bool GetFreeActionPoint(CThing & a0, C3DVector & a1, CRightHandedSet & a2, long & a3); public: long GetNumberOfActionPointsInUse() const;  friend int __cdecl ::main(); };
class CCreatureAction_UseObject { public: virtual ~CCreatureAction_UseObject(); public: CCreatureAction_UseObject(CThingCreatureBase & a0, CThing & a1, bool a2);  public: long v[60]; friend int __cdecl ::main(); };
class C3DVector {  public: float f[3]; friend int __cdecl ::main(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Did('x'); }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
void CAIStateGroupBase::Terminate() { Did('t', (long)this); }
CIntelligentPointer<CThing> & CIntelligentPointer<CThing>::operator=(CIntelligentPointer<CThing> const & a0) { Did('=', (void*)this == g_self + 5, a0.v[0] == 0x99); v[1] = a0.v[1]; return *this; }
CIntelligentPointer<CThing>::CIntelligentPointer(CThing * a0) { Did('c', (long)a0); v[0] = 0x99; v[1] = (long)a0; }
void CTCUserActionPointBase::SetActionPointAsFree(long a0) { Did('f', (long)this, a0); }
CCreatureAction_UseObject::~CCreatureAction_UseObject() { Did('~'); }
EAIActionReturn CAIStateGroupBase::AIAction_PerformActionAndWait(CCreatureActionBase const & a0, bool a1) { Did('a', (long)this, (void*)&a0 == g_action, a1); return (EAIActionReturn)2; }
CCreatureAction_UseObject::CCreatureAction_UseObject(CThingCreatureBase & a0, CThing & a1, bool a2) { g_action = this; Did('U', (long)&a0, (long)&a1, a2); }
EAIActionReturn CAIStateGroupBase::AIAction_LookAtPos(EAIActionRepeat a0, C3DVector a1, long a2, float a3) { Did('l', (long)this, a0, (long)(a1.f[0] * 100 + a1.f[1] * 10 + a1.f[2]), a2); if (a3 != 0.0027777f) ++g_bad; if (g_lose == 'l') { g_lose = 0; g_self[6] = 0; } return (EAIActionReturn)(g_look-- > 0 ? 4 : g_lookend); }
C3DVector const & CThing::GetPos() const { Did('G', (long)this); static float at[3] = { 4, 5, 6 }; return *(C3DVector*)at; }
EAIActionReturn CAIStateGroupBase::AIAction_MoveToPos(EAIActionRepeat a0, C3DVector a1, bool & a2, EMovementType a3, bool a4, bool a5, CThing const * a6, bool a7, float a8) { Did('m', (long)this, a0, (long)(a1.f[0] * 100 + a1.f[1] * 10 + a1.f[2]), a3); Did('M', a4 * 0x1000 + a5 * 0x100 + a7 * 1, (long)a6, *(long*)&a8); a2 = true; if (g_lose == 'm') { g_lose = 0; g_self[6] = 0; } return (EAIActionReturn)(g_walk-- > 0 ? 4 : g_end); }
bool CTCUserActionPointBase::GetFreeActionPoint(CThing & a0, C3DVector & a1, CRightHandedSet & a2, long & a3) { Did('g', (long)this, (long)&a0); float* f = (float*)&a1; f[0] = 1; f[1] = 2; f[2] = 3; a3 = 77; memset(&a2, 0x11, 0x18); return g_point; }
bool CAIStateGroup_LightHomeCandle::IsCandleInNeedOfChanging(CThing const & a0) const { Did('n', (long)this, (long)&a0); return g_need < 0 || g_need-- > 0; }
long CTCUserActionPointBase::GetNumberOfActionPointsInUse() const { Did('u', (long)this); return g_used; }
int main()
{
    static long self[8], brain[8], creature[0x40], candle[0x40], points[4]; self[1] = (long)brain; brain[6] = (long)creature; self[6] = (long)candle; Component(candle, 0x2d, points); g_self = self; long me = (long)self, c = (long)candle, p = (long)points, who = (long)creature; CAIStateGroup_LightHomeCandle* s = (CAIStateGroup_LightHomeCandle*)self;
    #define RUN (Dirty(), s)->CAIStateGroup_LightHomeCandle::Update()
    // two rounds of walking and two of looking; the changes asked for come one by one
    g_need = -1; g_point = true; g_walk = g_look = 1; RUN; WAS 'u', p); WAS 'n', me, c); WAS 'g', p, who); for (int i = 0; i < 2; ++i) { WAS 'n', me, c); WAS 'm', me, 2, 123, 3); WAS 'M', 0x1101, 0, 0); } WAS 'n', me, c); WAS 'G', c);
    for (int k = 0; k < 2; ++k) { WAS 'n', me, c); WAS 'l', me, 2, 456, 0x11); } WAS 'n', me, c); WAS 'U', who, c, 0); WAS 'a', me, 1, 0); WAS '~'); WAS 'f', p, 77); WAS 'c', 0); WAS '=', 1, 1); WAS 'x'); WAS 't', me); END; CHECK(self[6] == 0);
    RUN; WAS 't', me); END; self[6] = c; g_used = 1; RUN; WAS 'u', p); WAS 't', me); END; g_used = 0; g_need = 0; RUN; WAS 'u', p); WAS 'n', me, c); WAS 't', me); END; g_need = -1; g_point = false; RUN; WAS 'u', p); WAS 'n', me, c); WAS 'g', p, who); WAS 't', me); END; g_point = true;
    // the need ends: before the walk, in its second round, after it, before the look, in its second round, after it (then the group is not ended)
    static const int asks[6] = { 1, 2, 3, 4, 5, 6 }; for (int j = 0; j < 6; ++j) { g_need = asks[j]; g_walk = g_look = 1; RUN; CHECK(g_calls[g_did - (j == 5 ? 1 : 2)].What == 'f' && g_calls[g_did - (j == 5 ? 1 : 2)].A[1] == 77 && (j == 5 || g_calls[g_did - 1].What == 't' && g_calls[g_did - 2 - 1].What == 'n')); int walks = 0, looks = 0; for (int i = 0; i < g_did; ++i) { walks += g_calls[i].What == 'm'; looks += g_calls[i].What == 'l'; } CHECK(walks == (j < 2 ? j : 2) && looks == (j < 3 ? 0 : j - 3 < 2 ? j - 3 : 2)); g_did = 0; }
    // the walk and the look fail; the candle goes away in each of them
    g_need = -1; g_walk = 0; g_end = 3; RUN; CHECK(g_did == 8 && g_calls[6].What == 'f' && g_calls[7].What == 't'); g_did = 0; g_end = 2; g_look = 0; g_lookend = 3; RUN; CHECK(g_calls[g_did - 1].What == 'f' && g_calls[g_did - 2].What == 'l'); g_did = 0; g_lookend = 2;
    for (int e = 0; e < 2; ++e) { g_walk = g_look = e; g_lose = 'm'; RUN; CHECK(g_calls[g_did - 1].What == 't' && g_calls[g_did - 2].What == 'f' && g_calls[g_did - 3].What == 'M'); g_did = 0; self[6] = c; g_walk = 0; g_look = e; g_lose = 'l'; RUN; CHECK(e ? g_calls[g_did - 1].What == 't' && g_calls[g_did - 2].What == 'f' && g_calls[g_did - 3].What == 'l' : g_calls[g_did - 1].What == 'f' && g_calls[g_did - 2].What == 'l'); g_did = 0; self[6] = c; }
    if (g_bad) { printf("00946850 FAIL\n"); return 1; }
    printf("00946850_TEST PASS\n");
    return 0;
}
