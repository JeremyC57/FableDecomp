// Behaviour test of 0x00969470, run on the object of the row: the whole day of a tavern keeper: he opens his shop, goes to his pub, is paid, fills empty jugs, leans on the bar or waits, and stops at every place where he has to
#define ROW "00969470"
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
static void Entry(long* thing, int key, long component, bool over) { long* p = (long*)thing[0x11]; int n = (thing[0x12] - thing[0x11]) / 8, i; for (i = 0; i < n; ++i) if (p[2 * i] == key) { if (over) p[2 * i + 1] = component; return; } long* q = (long*)calloc(40, 8); if (!n) { q[0] = -5; q[1] = 0x660; n = 1; } else memcpy(q, p, n * 8); for (i = n; q[2 * i - 2] > key; --i) { q[2 * i] = q[2 * i - 2]; q[2 * i + 1] = q[2 * i - 1]; } q[2 * i] = key; q[2 * i + 1] = component; thing[0x11] = (long)q; thing[0x12] = (long)(q + 2 * n + 2); }
// the bit of the component and its entry in the sorted list, with a strange entry just below and just above it
static void Components(long* thing, int key, void* component) { Entry(thing, key - 1, 0x661, false); Entry(thing, key + 1, 0x662, false); Entry(thing, key, (long)component, true); thing[8 + key / 32] |= 1L << key % 32; }
static const int* g_say; static int g_left, g_turn; static long g_rot[8]; static unsigned long g_seed; static float g_move[5]; static void Say(const int* what, int n) { g_say = what; g_left = n; g_turn = 0; } static long Next() { if (!g_left) { printf("a question too many, call %d %c\n", g_did, g_calls[g_did - 1].What); exit(1); } --g_left; return *g_say++; }
static void __fastcall Wait(void* self, int) { Did('w', (long)self); }
class CAIStateGroup_TavernKeeper;
class CBaseIntelligentPointer;
class CBaseObject;
class CAIStateGroupBase;
enum EAIActionReturn { };
class C3DVector;
class CRightHandedSet;
class CTCTavernBar;
class CThingObject;
template <class> class CIntelligentPointer;
class CThing;
enum EAIActionRepeat { };
enum EMovementType { };
class CThingBuilding;
class CTCVillageMember;
class CTCVillage;
class CTCShop;
class CTCShopKeeper;
class CAIStateGroup_TavernKeeper { protected: virtual void Update(); public: bool LeanOnBar(); public: void FreeBarPoint(); public: bool FillJug(); public: bool WalkToPoint(C3DVector const & a0, CRightHandedSet const & a1); public: bool ReceivePayment(); public: bool GetPaymentPoint(); public: bool GetPaymentRequest();  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: void SetPItem(CBaseObject * a0); public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CAIStateGroupBase { protected: EAIActionReturn AIAction_DoNothing(); protected: unsigned long * GetPWorldSeed() const; public: void Terminate(); protected: bool IsStopping() const; protected: EAIActionReturn AIAction_MoveToPosProximity(EAIActionRepeat a0, C3DVector a1, float a2, bool & a3, EMovementType a4, bool a5, bool a6, bool a7, CThing const * a8, bool a9, float a10);  friend int __cdecl ::main(); };
class C3DVector {  public: float v[3]; friend int __cdecl ::main(); };
class CTCTavernBar { public: CIntelligentPointer<CThingObject> GetJug(long a0); public: bool GetEmptyJugSlot(CThing & a0, C3DVector & a1, CRightHandedSet & a2, long & a3, long & a4);  friend int __cdecl ::main(); };
template<> class CIntelligentPointer<CThingObject> {  public: long v[2]; CIntelligentPointer() { } CIntelligentPointer(const CIntelligentPointer& o) { v[0] = o.v[0]; v[1] = o.v[1]; } friend int __cdecl ::main(); };
class CThing { public: C3DVector GetPhysPos() const; public: C3DVector const & GetPos() const;  friend int __cdecl ::main(); };
class CThingBuilding { public: bool IsPointInside(C3DVector const & a0) const;  friend int __cdecl ::main(); };
class CTCVillageMember { public: CTCVillage * GetPVillage() const;  friend int __cdecl ::main(); };
class CTCShop { public: enum ESTOCK_STATE { }; public: void SetStockState(CTCShop::ESTOCK_STATE a0);  friend int __cdecl ::main(); };
class CTCShopKeeper { public: CTCShop * GetShopTC() const;  friend int __cdecl ::main(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { Did('s', (long)this, (long)a0); ((long*)this)[1] = (long)a0; }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
EAIActionReturn CAIStateGroupBase::AIAction_DoNothing() { Did('n', (long)this); long r = Next(); return *(EAIActionReturn*)&r; }
bool CAIStateGroup_TavernKeeper::LeanOnBar() { Did('l', (long)this); return Next() != 0; }
long __fastcall GFROR13(unsigned long a0) { if ((long)a0 != g_seed) ++g_bad; Did('R', a0); return g_rot[g_turn++]; }
unsigned long * CAIStateGroupBase::GetPWorldSeed() const { Did('S', (long)this); return &g_seed; }
void CAIStateGroup_TavernKeeper::FreeBarPoint() { Did('F', (long)this); }
bool CAIStateGroup_TavernKeeper::FillJug() { Did('f', (long)this); return Next() != 0; }
bool CAIStateGroup_TavernKeeper::WalkToPoint(C3DVector const & a0, CRightHandedSet const & a1) { Did('g', (long)this, (long)&a0, (long)&a1); return Next() != 0; }
CIntelligentPointer<CThingObject> CTCTavernBar::GetJug(long a0) { Did('j', (long)this, a0); CIntelligentPointer<CThingObject> r; r.v[1] = 0x777; return r; }
bool CTCTavernBar::GetEmptyJugSlot(CThing & a0, C3DVector & a1, CRightHandedSet & a2, long & a3, long & a4) { Did('e', (long)this, (long)&a0, (long)&a1, (long)&a2); a3 = 0x34; if (&a4 != &a3 + 10) ++g_bad; return Next() != 0; }
bool CAIStateGroup_TavernKeeper::ReceivePayment() { Did('r', (long)this); return Next() != 0; }
void CAIStateGroupBase::Terminate() { Did('t', (long)this); }
bool CAIStateGroupBase::IsStopping() const { Did('i', (long)this); return Next() != 0; }
bool CAIStateGroup_TavernKeeper::GetPaymentPoint() { Did('p', (long)this); return Next() != 0; }
bool CAIStateGroup_TavernKeeper::GetPaymentRequest() { Did('q', (long)this); return Next() != 0; }
EAIActionReturn CAIStateGroupBase::AIAction_MoveToPosProximity(EAIActionRepeat a0, C3DVector a1, float a2, bool & a3, EMovementType a4, bool a5, bool a6, bool a7, CThing const * a8, bool a9, float a10) { Did('M', (long)this, (long)a0, (long)a4, a5 + a6 * 2 + a7 * 4); g_move[0] = a1.v[0]; g_move[1] = a1.v[1]; g_move[2] = a1.v[2]; g_move[3] = a2; g_move[4] = a10; a3 = true; if (a8 || !a9) ++g_bad; long r = Next(); return *(EAIActionReturn*)&r; }
C3DVector CThing::GetPhysPos() const { Did('Y', (long)this); C3DVector v; v.v[0] = 1; v.v[1] = 2; v.v[2] = 3; return v; }
bool CThingBuilding::IsPointInside(C3DVector const & a0) const { Did('I', (long)this, (long)&a0); return Next() != 0; }
C3DVector const & CThing::GetPos() const { Did('G', (long)this); return *(C3DVector*)0xd00; }
CTCVillage * CTCVillageMember::GetPVillage() const { Did('V', (long)this); return 0; }
void CTCShop::SetStockState(CTCShop::ESTOCK_STATE a0) { Did('O', (long)this, (long)a0); }
CTCShop * CTCShopKeeper::GetShopTC() const { Did('K', (long)this); return *(CTCShop**)this; }
int main()
{
    static long self[0x20], brain[8], keeper[0x60], pub[0x60], bar[0x60], body[0x10], trade[2], member[2]; static void* table[8]; table[2] = (void*)Wait; brain[0] = (long)table; self[1] = (long)brain; brain[6] = (long)keeper; self[8] = (long)bar; self[10] = (long)pub; pub[0x18] = (long)body; F(body, 0x34) = 2.5f; self[0x17] = 61; long me = (long)self, k = (long)keeper, b = (long)brain, p = (long)pub, place = (long)(self + 0xe), set = (long)(self + 0x11);
    Components(bar, 0xb9, (void*)0xb00); Components(keeper, 0x23, (void*)0xc00); CAIStateGroup_TavernKeeper* s = (CAIStateGroup_TavernKeeper*)self; g_seed = 10;
    #define RUN (Dirty(), s)->CAIStateGroup_TavernKeeper::Update()
    #define IN(x) WAS 'V', 0xc00); WAS 'G', k); WAS 'I', p, 0xd00); if (!x) { WAS 'Y', p); WAS 'M', me, 1, 3, 5); }
    // in the pub: asked to be paid without a place, then without success, then paid and a jug filled; then he waits, leans on the bar, and at last does not lean any more
    { static const int r[] = { 1, 1,0,0, 1,1,0,0,0, 1,1,1,1,1,1, 0,0,0, 0,0,1, 0,0,0 }; Say(r, 24); g_rot[0] = 6; g_rot[1] = 9; g_rot[2] = 3; } RUN; IN(1); WAS 'q', me); WAS 'p', me); WAS 'w', b); WAS 'i', me); WAS 'q', me); WAS 'p', me); WAS 'r', me); WAS 'i', me); WAS 'w', b); WAS 'i', me);
    WAS 'q', me); WAS 'p', me); WAS 'r', me); WAS 'e', 0xb00, k, place, set); WAS 'j', 0xb00, 61); WAS 's', me + 0x14, 0x777); WAS 'g', me, place, set); WAS 'f', me); WAS 'F', me);
    WAS 'q', me); WAS 'e', 0xb00, k, place, set); WAS 'S', me); WAS 'R', 10 * 0x24a1 + 0x24df); WAS 'n', me); WAS 'q', me); WAS 'e', 0xb00, k, place, set); WAS 'S', me); WAS 'R', 6 * 0x24a1 + 0x24df); WAS 'l', me); WAS 'q', me); WAS 'e', 0xb00, k, place, set); WAS 'S', me); WAS 'R', 9 * 0x24a1 + 0x24df); WAS 'l', me); WAS 't', me); END; CHECK(self[6] == 0x777 && g_seed == 3 && self[0xd] == 0x34 && self[0x17] == 61);
    Components(keeper, 0x90, trade); trade[0] = 0xe00; { static const int r[] = { 0, 1 }; Say(r, 2); } RUN; WAS 'K', (long)trade); WAS 'K', (long)trade); WAS 'O', 0xe00, 0); IN(0); WAS 't', me); END; CHECK(g_move[0] == 1 && g_move[1] == 2 && g_move[2] == 3 && g_move[3] == 2.5f && g_move[4] == 0); trade[0] = 0;
    { static const int r[] = { 0, 2, 1,0,1 }; Say(r, 5); } RUN; WAS 'K', (long)trade); IN(0); WAS 'q', me); WAS 'p', me); WAS 'w', b); WAS 'i', me); WAS 't', me); END; keeper[12] = 0; { static const int r[] = { 1, 1,1,0,1 }; Say(r, 5); } RUN; IN(1); WAS 'q', me); WAS 'p', me); WAS 'r', me); WAS 'i', me); WAS 't', me); END;
    { static const int r[] = { 1, 1,1,0,0,1 }; Say(r, 6); } RUN; IN(1); WAS 'q', me); WAS 'p', me); WAS 'r', me); WAS 'i', me); WAS 'w', b); WAS 'i', me); WAS 't', me); END; { static const int r[] = { 1, 0,1,0 }; Say(r, 4); } RUN; IN(1); WAS 'q', me); WAS 'e', 0xb00, k, place, set); WAS 'j', 0xb00, 61); WAS 's', me + 0x14, 0x777); WAS 'g', me, place, set); WAS 'F', me); WAS 't', me); END;
    { static const int r[] = { 1, 0,1,1,0 }; Say(r, 5); } RUN; IN(1); WAS 'q', me); WAS 'e', 0xb00, k, place, set); WAS 'j', 0xb00, 61); WAS 's', me + 0x14, 0x777); WAS 'g', me, place, set); WAS 'f', me); WAS 'F', me); WAS 't', me); END; { static const int r[] = { 1, 0,0,1 }; Say(r, 4); g_rot[0] = 4; } RUN; CHECK(g_calls[g_did - 2].What == 'n' && g_calls[g_did - 1].What == 't' && g_did == 9);
    if (g_bad) { printf("00969470 FAIL\n"); return 1; }
    printf("00969470_TEST PASS\n");
    return 0;
}
