// Behaviour test of 0x00950C30, run on the object of the row: a creature with modes gets the flying mode with the route, the last point and the action, then waits; the action is given back
#define ROW "00950c30"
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
class CAIStateGroup_JackDragon;
class CThingCreatureBase;
class C3DVector;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CCreatureActionBase;
template <class> class CCountedPointer;
class CAIStateGroupBase;
enum EAIActionReturn { };
class CTCCreatureModeManager;
namespace NCreatureMode { class CModeDragonFlying; }
class CThing;
class CAIStateGroup_JackDragon { private: void StartFlying(CThingCreatureBase & a0, std::vector<C3DVector, std::allocator<C3DVector> > & a1, C3DVector & a2, CCountedPointer<CCreatureActionBase> a3);  friend int __cdecl ::main(); };
template<> class CCountedPointer<CCreatureActionBase> {  public: void* Object; long* Info; friend int __cdecl ::main(); };
class CAIStateGroupBase { protected: EAIActionReturn AIAction_DoNothing();  friend int __cdecl ::main(); };
class CTCCreatureModeManager { public: class CModeBase; public: bool AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase> a0);  friend int __cdecl ::main(); };
template<> class CCountedPointer<CTCCreatureModeManager::CModeBase> { public: CCountedPointer(CTCCreatureModeManager::CModeBase * a0);  public: void* Object; long* Info; friend int __cdecl ::main(); };
namespace NCreatureMode { class CModeDragonFlying { public: CModeDragonFlying(CThing & a0, std::vector<C3DVector, std::allocator<C3DVector> > & a1, C3DVector const & a2, float a3, CCountedPointer<CCreatureActionBase> a4);  friend int __cdecl ::main(); }; }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
EAIActionReturn CAIStateGroupBase::AIAction_DoNothing() { Did('N', (long)this); return *(EAIActionReturn*)this; }
bool CTCCreatureModeManager::AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase> a0) { Did('a', (long)this, (long)a0.Object, (long)a0.Info); return true; }
CCountedPointer<CTCCreatureModeManager::CModeBase>::CCountedPointer(CTCCreatureModeManager::CModeBase * a0) { Object = a0; Info = (long*)0x33; }
NCreatureMode::CModeDragonFlying::CModeDragonFlying(CThing & a0, std::vector<C3DVector, std::allocator<C3DVector> > & a1, C3DVector const & a2, float a3, CCountedPointer<CCreatureActionBase> a4) { Did('m', (long)&a0, (long)&a1, (long)&a2, *(long*)&a3); Did('o', (long)this, (long)a4.Object, (long)a4.Info, a4.Info ? *a4.Info : -1); }
void * __cdecl operator new(unsigned int a0) { Did('n', a0); return g_new; }
int main()
{
    static long self[8], brain[8], creature[0x60], info[3]; info[0] = 5; info[1] = (long)DeleteAction; info[2] = 0x1234; self[1] = (long)brain; brain[6] = (long)creature; g_new = (void*)0x7000; CCountedPointer<CCreatureActionBase> act; act.Object = (void*)0x44; act.Info = info; long me = (long)self;
    CAIStateGroup_JackDragon* s = (CAIStateGroup_JackDragon*)self; CThingCreatureBase& c = *(CThingCreatureBase*)0x100; std::vector<C3DVector>& r = *(std::vector<C3DVector>*)0x200; C3DVector& v = *(C3DVector*)0x300; creature[9] = ~0x20000L; (Dirty(), s)->StartFlying(c, r, v, act); END; CHECK(info[0] == 4); creature[9] = 0; Components(creature, 0x31, (void*)0x800);
    (Dirty(), s)->StartFlying(c, r, v, act); WAS 'n', 0x94); WAS 'm', 0x100, 0x200, 0x300, 0x41200000); WAS 'o', 0x7000, 0x44, (long)info, 5); WAS 'a', 0x800, 0x7000, 0x33); WAS 'N', me); END; CHECK(info[0] == 4); g_new = 0; (Dirty(), s)->StartFlying(c, r, v, act); WAS 'n', 0x94); WAS 'a', 0x800, 0, 0x33); WAS 'N', me); END; CHECK(info[0] == 3);
    creature[9] = ~0x20000L; info[0] = 1; (Dirty(), s)->StartFlying(c, r, v, act); WAS 'D', 0x1234); WAS 'd', (long)info); END; act.Info = 0; (Dirty(), s)->StartFlying(c, r, v, act); END;
    if (g_bad) { printf("00950c30 FAIL\n"); return 1; }
    printf("00950c30_TEST PASS\n");
    return 0;
}
