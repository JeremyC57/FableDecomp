// Behaviour test of 0x008F47E0, run on the object of the row: the dragon can move again and is solid to the hero, is lifted by its height, starts its route there and gets the flying mode with its last action; then the action ends as every other
#define ROW "008f47e0"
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
static void* g_new; static void __fastcall DeleteAction(void* data, int) { Did('D', (long)data); }
static void* g_hero; static void __fastcall Enable(void* self, int, bool on) { Did('E', (long)self, on); } static void __fastcall Place(void* self, int, const float* at) { Did('P', (long)self, (long)at[0], (long)at[1], ((const long*)at)[2]); }
class CCreatureAction_DragonTakeOffIntoFlying;
class CMainGameComponent;
class CBaseIntelligentPointer;
class CBaseObject;
class CCombatActionBase;
class CTCCreatureModeManager;
template <class> class CCountedPointer;
namespace NCreatureMode { class CModeDragonFlying; }
class CThing;
class C3DVector;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CCreatureActionBase;
class CTCSolidToThing;
class CPlayer;
class CThingPlayerCreature;
class CPlayerManager;
enum ETCInterfaceType { };
class CCreatureAction_DragonTakeOffIntoFlying { public: virtual void FinishAction();  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static CMainGameComponent * PMainGameComponent;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CCombatActionBase { protected: virtual void FinishAction();  friend int __cdecl ::main(); };
class CTCCreatureModeManager { public: class CModeBase; public: bool AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase> a0);  friend int __cdecl ::main(); };
template<> class CCountedPointer<CTCCreatureModeManager::CModeBase> { public: CCountedPointer(CTCCreatureModeManager::CModeBase * a0);  public: void* Object; long* Info; friend int __cdecl ::main(); };
namespace NCreatureMode { class CModeDragonFlying { public: CModeDragonFlying(CThing & a0, std::vector<C3DVector, std::allocator<C3DVector> > & a1, C3DVector const & a2, float a3, CCountedPointer<CCreatureActionBase> a4);  friend int __cdecl ::main(); }; }
class CThing { public: C3DVector const & GetPos() const; public: void RemoveTC(ETCInterfaceType a0);  friend int __cdecl ::main(); };
namespace std { template<> class vector<C3DVector, std::allocator<C3DVector> > { public: C3DVector * insert(C3DVector * a0, C3DVector const & a1);  friend int __cdecl ::main(); }; }
template<> class CCountedPointer<CCreatureActionBase> {  public: void* Object; long* Info; friend int __cdecl ::main(); };
class CTCSolidToThing { public: void RemoveThingNotSolidTo(CThing const * a0);  friend int __cdecl ::main(); };
class CPlayer { public: CThingPlayerCreature * GetPControlledCreature() const;  friend int __cdecl ::main(); };
class CPlayerManager { public: CPlayer & GetMainPlayer();  friend int __cdecl ::main(); };
CMainGameComponent * CMainGameComponent::PMainGameComponent;
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
void CCombatActionBase::FinishAction() { Did('F', (long)this); }
bool CTCCreatureModeManager::AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase> a0) { Did('a', (long)this, (long)a0.Object, (long)a0.Info); return true; }
CCountedPointer<CTCCreatureModeManager::CModeBase>::CCountedPointer(CTCCreatureModeManager::CModeBase * a0) { Object = a0; Info = (long*)0x33; }
NCreatureMode::CModeDragonFlying::CModeDragonFlying(CThing & a0, std::vector<C3DVector, std::allocator<C3DVector> > & a1, C3DVector const & a2, float a3, CCountedPointer<CCreatureActionBase> a4) { Did('m', (long)&a0, (long)&a1, (long)&a2, (long)(a3 * 4)); Did('o', (long)this, (long)a4.Object, (long)a4.Info, a4.Info ? *a4.Info : -1); }
void * __cdecl operator new(unsigned int a0) { Did('n', a0); return g_new; }
C3DVector * std::vector<C3DVector, std::allocator<C3DVector> >::insert(C3DVector * a0, C3DVector const & a1) { const float* v = (const float*)&a1; static float to[6] = { 21, 22, 23, 24, 25, 26 }; Did('I', (long)this, (long)a0, (long)v[0], ((const long*)v)[2]); *(float**)this = to; return (C3DVector*)to; }
C3DVector const & CThing::GetPos() const { Did('G', (long)this); return *(C3DVector*)((char*)this + 8); }
void CTCSolidToThing::RemoveThingNotSolidTo(CThing const * a0) { Did('H', (long)this, (long)a0); }
CThingPlayerCreature * CPlayer::GetPControlledCreature() const { Did('C', (long)this); return (CThingPlayerCreature*)g_hero; }
CPlayer & CPlayerManager::GetMainPlayer() { Did('M', (long)this); return *(CPlayer*)0xa00; }
void CThing::RemoveTC(ETCInterfaceType a0) { Did('R', (long)this, (long)a0); }
int main()
{
    static long self[0x60], dragon[0x60], body[2], hero[0x60], game[8], info[1]; static void* table[40]; table[36] = (void*)Enable; table[31] = (void*)Place; body[0] = (long)table; dragon[0x18] = (long)body; long d = (long)dragon, b = (long)body, me = (long)self, route = me + 0x138, from[3]; CMainGameComponent::PMainGameComponent = (CMainGameComponent*)game; game[7] = 0x900; g_hero = hero; self[3] = d; float* at = (float*)(dragon + 2); at[0] = 4; at[1] = 5; at[2] = 6; self[0x4e] = (long)from;
    self[0x52] = 0x44; self[0x53] = (long)info; info[0] = 3; g_new = (void*)0x7000; CCreatureAction_DragonTakeOffIntoFlying* s = (CCreatureAction_DragonTakeOffIntoFlying*)self; float z = 6 + 31.148378f; long lift; memcpy(&lift, &z, 4);
    #define RUN self[0x4e] = (long)from; (Dirty(), s)->CCreatureAction_DragonTakeOffIntoFlying::FinishAction(); WAS 'E', b, 1); WAS 'R', d, 0x4d); WAS 'M', 0x900); WAS 'C', 0xa00)
    #define LIFT WAS 'G', d); WAS 'P', b, 4, 5, lift); WAS 'I', route, (long)from, 4, lift)
    RUN; LIFT; WAS 'F', me); END; CHECK(self[0x4b] == 0); Components(hero, 0x4d, (void*)0x700); Components(dragon, 0x31, (void*)0x800); RUN; WAS 'H', 0x700, d); LIFT; WAS 'n', 0x94); WAS 'm', d, route, me + 0x120, 4); WAS 'o', 0x7000, 0x44, (long)info, 4); WAS 'a', 0x800, 0x7000, 0x33); WAS 'F', me); END;
    CHECK(F(self, 0x12c) == 21 && F(self, 0x130) == 22 && F(self, 0x134) == 23 && self[0x48] == 0); g_new = 0; self[0x53] = 0; RUN; WAS 'H', 0x700, d); LIFT; WAS 'n', 0x94); WAS 'a', 0x800, 0, 0x33); WAS 'F', me); END; g_new = (void*)0x7000; RUN; WAS 'H', 0x700, d); LIFT; WAS 'n', 0x94); WAS 'm', d, route, me + 0x120, 4); WAS 'o', 0x7000, 0x44, 0, -1); WAS 'a', 0x800, 0x7000, 0x33); WAS 'F', me); END;
    if (g_bad) { printf("008f47e0 FAIL\n"); return 1; }
    printf("008f47e0_TEST PASS\n");
    return 0;
}
