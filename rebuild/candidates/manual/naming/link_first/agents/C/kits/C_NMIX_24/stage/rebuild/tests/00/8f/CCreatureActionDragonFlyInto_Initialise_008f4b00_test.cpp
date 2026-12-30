// Behaviour test of 0x008F4B00: the dragon takes the animation of the flight, shows it as far as the action has run, and gets the flying mode with its route, its speed and its last action
// The source of the row is compiled here: names of its unnamed namespace hold the path of the file, so no other object can bind them.
#define FABLE_RETAIL_CMODEBASE_CTOR
#include "../src/compiled/00/8f/CCreatureActionDragonFlyInto_Initialise_008f4b00.cpp"
#define ROW "008f4b00"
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
static void Entry(long* thing, int key, long component, bool over) { long* p = (long*)thing[0x11]; int n = (thing[0x12] - thing[0x11]) / 8, i; for (i = 0; i < n; ++i) if (p[2 * i] == key) { if (over) p[2 * i + 1] = component; return; } long* q = (long*)calloc(40, 8); if (!n) { q[0] = -5; q[1] = 0x660; n = 1; } else memcpy(q, p, n * 8); for (i = n; q[2 * i - 2] > key; --i) { q[2 * i] = q[2 * i - 2]; q[2 * i + 1] = q[2 * i - 1]; } q[2 * i] = key; q[2 * i + 1] = component; thing[0x11] = (long)q; thing[0x12] = (long)(q + 2 * n + 2); }
// the bit of the component and its entry in the sorted list, with a strange entry just below and just above it
static void Components(long* thing, int key, void* component) { Entry(thing, key - 1, 0x661, false); Entry(thing, key + 1, 0x662, false); Entry(thing, key, (long)component, true); thing[8 + key / 32] |= 1L << key % 32; }
static float g_time; static long g_delay; static void* g_new; static void* g_set; static long g_place[0x40]; static float __fastcall Frame(void* self, int) { Did('f', (long)self); return g_time; } static long __fastcall Delay(void* self, int) { Did('6', (long)self); return g_delay; }
long CMainGameComponent::ConstantFPS = 20;
CCharString::CCharString(const char* text, long) { *(const char**)this = text; ++g_live; }
CCharString::~CCharString() { --g_live; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
void CCombatActionBase::SetCombatAnimation(const CCharString& name) { Did('A', (long)this, !strcmp(*(const char* const*)&name, "FLY_INTO")); }
void CCombatActionBase::Initialise() { Did('i', (long)this); }
namespace { CAnimSet* __fastcall GetPActionAnimSet(CThingCreatureBase& creature, long action) { Did('s', (long)&creature, action); return (CAnimSet*)g_set; } }
void* __cdecl operator new(unsigned int size) { Did('n', size); return g_new; }
void __cdecl operator delete(void* p) { if (p) Did('d', (long)p); }
template<> CCountedPointer<CTCCreatureModeManager::CModeBase>::CCountedPointer(CTCCreatureModeManager::CModeBase* mode) { Did('p', (long)mode); ((long*)this)[0] = (long)mode; ((long*)this)[1] = 0x33; }
bool CTCCreatureModeManager::AddMode(CCountedPointer<CModeBase> mode) { Did('a', (long)this, ((long*)&mode)[0], ((long*)&mode)[1]); ((long*)&mode)[1] = 0; return true; }
// the mode is only looked at from outside: its constructor writes down what it is given
CTCCreatureModeManager::CModeBase::CModeBase(CThing& thing) : ParentThing(thing) { }
CTCCreatureModeManager::CModeBase::~CModeBase() { }
CCardinalSpline::~CCardinalSpline() { }
CAnimFilterOfGroup::~CAnimFilterOfGroup() { }
bool CAnimFilterOfGroup::operator()(const CAnimationEntry&) const { return false; }
CAnimFilterBase* CAnimFilterOfGroup::Clone() const { return 0; }
CCharString::CCharString() { ++g_live; }
namespace NCreatureMode {
CModeDragonFlyingBase::CModeDragonFlyingBase(CThing& thing) : CTCCreatureModeManager::CModeBase(thing) { }
CModeDragonFlyingBase::~CModeDragonFlyingBase() { }
void CModeDragonFlyingBase::AnimUpdate(CAnimateThing&) { }
unsigned long CModeDragonFlying::GetType() const { return 0; }
const CAnimFilterBase& CModeDragonFlying::GetAnimFilter() const { return *(const CAnimFilterBase*)0; }
void CModeDragonFlying::OnActivate() { }
void CModeDragonFlying::FrameUpdate() { }
void CModeDragonFlying::OnDeactivate() { }
CModeDragonFlying::~CModeDragonFlying() { }
CModeDragonFlying::CModeDragonFlying(CThing& thing, std::vector<C3DVector>& points, const C3DVector& previous, float speed, CCountedPointer<CCreatureActionBase> action) : CModeDragonFlyingBase(thing) { long* a = (long*)&action; Did('m', (long)&thing, (long)&points, (long)&previous, (long)(speed * 4)); Did('o', (long)this, a[0], a[1], a[1] ? *(long*)a[1] : -1); --g_live; }   // the name in its filter does not count
}
int main()
{
    static long self[0x60], dragon[0x60], entry[1] = { 17 }, info[1], set[10]; static void* table[64]; table[62] = (void*)Frame; table[6] = (void*)Delay; float route[6] = { 21, 22, 23, 24, 25, 26 }; long me = (long)self, d = (long)dragon; self[0] = (long)table; self[3] = d; self[0x1d] = (long)entry; self[0x4e] = (long)route; F(self, 0x144) = 2.5f; self[0x53] = 0x44; self[0x54] = (long)info; info[0] = 3; g_new = (void*)g_place;
    CCreatureAction_DragonFlyInto* s = (CCreatureAction_DragonFlyInto*)self;
    #define RUN(time, all, wait) g_time = time; self[4] = all; g_delay = wait; (Dirty(), s)->CCreatureAction_DragonFlyInto::Initialise(); CHECK(g_live == 0 && F(self, 0x40) == time); WAS 'A', me, 1); WAS 'i', me); WAS 'f', me); WAS 's', d, 17)
    #define PART(x) CHECK(F(set, 0x1c) == x && F(set, 0x20) == x)
    RUN(1, 80, 0); END; g_set = set; RUN(1, 80, 0); WAS '6', me); END; PART(0.25f); RUN(1.5f, 50, 10); WAS '6', me); END; PART(0.5f); RUN(0.25f, 50, 10); WAS '6', me); END; PART(0); RUN(9, 50, 10); WAS '6', me); END; PART(1); CHECK(self[0x4b] == 0 && set[6] == 0 && set[9] == 0);
    Components(dragon, 0x31, (void*)0x800); g_set = 0; RUN(1, 80, 0); WAS 'n', 0x94); WAS 'm', d, me + 0x138, me + 0x12c, 10); WAS 'o', (long)g_place, 0x44, (long)info, 4); WAS 'p', (long)g_place); WAS 'a', 0x800, (long)g_place, 0x33); END; CHECK(F(self, 0x12c) == 21 && F(self, 0x130) == 22 && F(self, 0x134) == 23 && info[0] == 3);
    ((char*)self)[0x148] = 1; route[0] = 77; g_new = 0; RUN(1, 80, 0); WAS 'n', 0x94); WAS 'p', 0); WAS 'a', 0x800, 0, 0x33); END; CHECK(F(self, 0x12c) == 21);
    if (g_bad) { printf("008f4b00 FAIL\n"); return 1; }
    printf("008f4b00_TEST PASS\n");
    return 0;
}
