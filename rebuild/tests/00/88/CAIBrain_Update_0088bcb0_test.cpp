// Behaviour test of 0x0088BCB0, run on the object of the row: the zone gives the two frequencies; a creature that needs it is placed once; the active group ends when it can not go on, makes room for one with a higher priority, and runs; its answer goes out
#define ROW "0088bcb0"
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
static long g_frame; static void* g_zone; static void* g_next; static bool g_place, g_clean, g_work; static char* g_flag; static void __fastcall Start(void* self, int) { Did('S', (long)self); } static bool __fastcall Runs(long* self, int) { Did('V', (long)self); return self[5] != 0; } static bool __fastcall Every(long* self, int) { Did('E', (long)self); return self[6] != 0; } static void __fastcall Work(void* self, int) { Did('U', (long)self); if (g_work) *g_flag = 1; }
class CAIBrain;
class CBrainOutput;
class CCharString;
class CAIStateGroupBase;
class CMainGameComponent;
class CThingAICreature;
class CBrainUpdateZone;
class CAIBrain { public: bool Update(long a0, CBrainOutput & a1); private: CAIStateGroupBase * FindNextStateGroupToUse(long a0); public: void InitCreaturePosition(); private: CBrainUpdateZone const * GetUpdateZone(long a0) const;  friend int __cdecl ::main(); };
class CBrainOutput { public: CBrainOutput & operator=(CBrainOutput const & a0);  friend int __cdecl ::main(); };
class CCharString { public: ~CCharString(); public: CCharString(CCharString const & a0);  public: long v; CCharString() : v(0) { } friend int __cdecl ::main(); };
class CAIStateGroupBase { public: void ClearTerminateFlag(); public: void CleanupMain(); public: void Terminate();  friend int __cdecl ::main(); };
class CMainGameComponent { public: long GetCurrentWorldFrame() const;  friend int __cdecl ::main(); };
class CThingAICreature { public: bool RequiresAutoPlacement();  friend int __cdecl ::main(); };
CCharString::~CCharString() { --g_live; }
CCharString::CCharString(CCharString const & a0) { v = 0; ++g_live; Did('N', (long)&a0); }
void CAIStateGroupBase::ClearTerminateFlag() { Did('c', (long)this); }
CBrainOutput & CBrainOutput::operator=(CBrainOutput const & a0) { Did('=', (long)this, (long)&a0); return *this; }
void CAIStateGroupBase::CleanupMain() { Did('X', (long)this); if (g_clean) *g_flag = 1; }
CAIStateGroupBase * CAIBrain::FindNextStateGroupToUse(long a0) { Did('F', (long)this, a0); return (CAIStateGroupBase*)g_next; }
void CAIStateGroupBase::Terminate() { Did('t', (long)this); ((char*)this)[0x10] = 1; }
long CMainGameComponent::GetCurrentWorldFrame() const { if ((long)this != 0x70) ++g_bad; return g_frame; }
void CAIBrain::InitCreaturePosition() { Did('I', (long)this); }
bool CThingAICreature::RequiresAutoPlacement() { Did('R', (long)this); return g_place; }
CBrainUpdateZone const * CAIBrain::GetUpdateZone(long a0) const { Did('z', (long)this, a0); return (const CBrainUpdateZone*)g_zone; }
int main()
{
    static long brain[0x30], creature[0x80], group[3][8], zone[3], map[2]; static void* gt[10]; static void* bt[3]; gt[2] = (void*)Start; gt[5] = (void*)Runs; gt[7] = (void*)Every; bt[1] = (void*)Work; for (int i = 0; i < 3; ++i) { group[i][0] = (long)gt; group[i][3] = 0x40 + i; ((unsigned char*)group[i])[0x11] = (unsigned char)(200 + i); group[i][5] = 1; }
    long me = (long)brain, c = (long)creature, a = (long)group[0], b = (long)group[1], in = me + 0x44, out = 0x5550; char* flag = (char*)brain + 0x8c; g_flag = flag; brain[0] = (long)bt; brain[5] = 0x70; brain[6] = c; brain[10] = (long)map; brain[11] = (long)(map + 2); zone[0] = 1; zone[1] = 4; zone[2] = 10; flag[3] = 1;
    CAIBrain* s = (CAIBrain*)brain; CBrainOutput& o = *(CBrainOutput*)out; bool got;
    #define RUN got = (Dirty(), s)->Update(55, o); CHECK(g_live == 0); WAS 'z', me, 55)
    #define SET(active, pending) brain[14] = active; brain[15] = 0x99; brain[16] = pending; ((char*)group[0])[0x10] = ((char*)group[1])[0x10] = 0
    #define IS(active, last, pending) CHECK(brain[14] == active && brain[15] == last && brain[16] == pending)
    // no zone, no group that wants to run
    SET(0, 0); g_frame = 6; flag[0] = flag[2] = 1; RUN; WAS 'F', me, -1); END; CHECK(!got && brain[0x28] == 0 && !flag[0] && !flag[2]); IS(0, 0x99, 0); brain[11] = (long)map; RUN; END; CHECK(!got); brain[11] = (long)(map + 2);
    flag[3] = 0; RUN; WAS 'R', c); WAS 'F', me, -1); END; CHECK(!flag[3]); g_place = true; RUN; WAS 'R', c); WAS 'I', me); WAS 'F', me, -1); END; CHECK(flag[3] == 1); RUN; WAS 'F', me, -1); END;
    // the frequencies of the zone
    g_zone = zone; RUN; END; CHECK(!got && brain[0x28] == (long)zone); creature[6] = 2; RUN; WAS 'F', me, -1); END; creature[7] = 1; RUN; WAS 'F', me, -1); END; creature[6] = 0; RUN; END; creature[7] = 0; SET(a, 0); RUN; WAS 'E', a); END; CHECK(!got); IS(a, 0x99, 0);
    group[0][6] = 1; RUN; WAS 'E', a); WAS 'V', a); WAS 'N', a + 12); WAS 'U', me); END; CHECK(!got && flag[2] == 1); IS(a, 0x99, 0); creature[6] = 14; RUN; WAS 'V', a); WAS 'F', me, 200); WAS 'N', a + 12); WAS 'U', me); END; IS(a, 0x99, 0); creature[0x72] = 2; RUN; WAS 'V', a); WAS 'F', me, 200); END; CHECK(!got && !flag[2]); creature[0x72] = 0x1fd; g_zone = 0;
    // the answer of the work goes out; a terminated group is cleaned up and gone
    g_work = true; RUN; WAS 'V', a); WAS 'F', me, 200); WAS 'N', a + 12); WAS 'U', me); WAS '=', out, in); END; CHECK(got); g_work = false; group[0][5] = 0; RUN; WAS 'V', a); WAS 't', a); WAS 'N', a + 12); WAS 'U', me); WAS 'X', a); END; CHECK(!got); IS(0, a, 0);
    SET(a, 0); g_clean = true; RUN; WAS 'V', a); WAS 't', a); WAS 'N', a + 12); WAS 'U', me); WAS 'X', a); WAS '=', out, in); END; CHECK(got && !flag[0]); IS(0, a, 0); SET(a, 0); flag[1] = 1; RUN; WAS 'V', a); WAS 't', a); WAS 'N', a + 12); WAS 'U', me); END; CHECK(!got); IS(a, 0x99, 0); flag[1] = 0; group[0][5] = 1;
    // a better group takes over
    g_next = group[1]; SET(a, 0); RUN; WAS 'V', a); WAS 'F', me, 200); WAS 'X', a); WAS '=', out, in); WAS 'c', b); WAS 'S', b); END; CHECK(got && !flag[0]); IS(b, a, 0); g_clean = false; SET(a, 0); RUN; WAS 'V', a); WAS 'F', me, 200); WAS 'X', a); WAS 'c', b); WAS 'S', b); WAS 'N', b + 12); WAS 'U', me); END; CHECK(!got); IS(b, a, 0);
    flag[1] = 1; SET(a, 0); RUN; WAS 'V', a); WAS 'F', me, 200); WAS 't', a); WAS 'N', a + 12); WAS 'U', me); END; IS(a, 0x99, b); ((char*)group[0])[0x10] = 1; RUN; WAS 'V', a); WAS 'N', a + 12); WAS 'U', me); END; IS(a, 0x99, b); brain[14] = 0; RUN; END; CHECK(!got); IS(0, 0x99, b); flag[1] = 0; SET(0, 0); RUN; WAS 'F', me, -1); WAS 'c', b); WAS 'S', b); WAS 'N', b + 12); WAS 'U', me); END; IS(b, 0, 0);
    SET(a, 0); ((char*)group[0])[0x10] = 1; RUN; WAS 'V', a); WAS 'F', me, -1); WAS 'X', a); WAS 'c', b); WAS 'S', b); WAS 'N', b + 12); WAS 'U', me); END; IS(b, a, 0);
    if (g_bad) { printf("0088bcb0 FAIL\n"); return 1; }
    printf("0088bcb0_TEST PASS\n");
    return 0;
}
