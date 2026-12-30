// Behaviour test of 0x00A36DF0, run on the object of the row: the animation of the first base state, its statistics, the time of the event in them
#define ROW "00a36df0"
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
static float g_stats[4]; static long* g_info; static void __fastcall DeleteStats(void* data, int) { Did('D', (long)data); }
static float g_time; static void* g_first; static void* __fastcall First(void* self, int) { Did('F', (long)self); return g_first; }
class C3DMeshObject;
class CCharString;
class C3DAnimationBlendState;
class C3DAnimationManager;
class C3DAnimationStats;
class C3DAnimationInfo;
template <class> class CCountedPointer;
class CMeshDataBank;
class C3DMeshObject { public: float GetEventTime(CCharString const & a0, C3DAnimationBlendState const & a1, C3DAnimationManager const & a2) const;  friend int __cdecl ::main(); };
class CCharString {  public: long v; CCharString() : v(0) { } friend int __cdecl ::main(); };
class C3DAnimationStats { public: float GetEventTime(CCharString const & a0) const;  friend int __cdecl ::main(); };
class C3DAnimationInfo { public: CCountedPointer<C3DAnimationStats const> GetAnimationStats() const;  friend int __cdecl ::main(); };
template<> class CCountedPointer<C3DAnimationStats const> {  public: void* Object; long* Info; CCountedPointer(void* o, long* i) : Object(o), Info(i) { } CCountedPointer(const CCountedPointer& o) : Object(o.Object), Info(o.Info) { } friend int __cdecl ::main(); };
class CMeshDataBank { public: C3DAnimationInfo const * PeekAnimation(unsigned long a0) const;  friend int __cdecl ::main(); };
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
float C3DAnimationStats::GetEventTime(CCharString const & a0) const { Did('e', (long)this, (long)&a0); return g_time; }
CCountedPointer<C3DAnimationStats const> C3DAnimationInfo::GetAnimationStats() const { Did('s', (long)this); if (g_info) ++g_info[0]; return CCountedPointer<C3DAnimationStats const>(g_stats, g_info); }
C3DAnimationInfo const * CMeshDataBank::PeekAnimation(unsigned long a0) const { Did('a', (long)this, a0); return (C3DAnimationInfo*)0x80; }
int main()
{
    static long blend[4], first[4], group[4], man[4], info[3] = { 1, (long)DeleteStats, 0x1234 }; static void* table[8]; table[3] = (void*)First; group[0] = (long)table; first[2] = 21; g_first = first; blend[1] = (long)(blend + 0); static long base[4]; blend[1] = (long)base; base[2] = (long)group; man[1] = 0x70; g_info = info; g_time = 2.5f;
    const C3DMeshObject* o = (const C3DMeshObject*)0x50; const CCharString& name = *(const CCharString*)0x60; const C3DAnimationBlendState& b = *(const C3DAnimationBlendState*)blend; const C3DAnimationManager& m = *(const C3DAnimationManager*)man;
    CHECK((Dirty(), o)->GetEventTime(name, b, m) == 2.5f); WAS 'F', (long)group); WAS 'a', 0x70, 21); WAS 's', 0x80); WAS 'e', (long)g_stats, 0x60); END; CHECK(info[0] == 1); info[0] = 0; CHECK((Dirty(), o)->GetEventTime(name, b, m) == 2.5f); WAS 'F', (long)group); WAS 'a', 0x70, 21); WAS 's', 0x80); WAS 'e', (long)g_stats, 0x60); WAS 'D', 0x1234); WAS 'd', (long)info); END;
    g_info = 0; CHECK((Dirty(), o)->GetEventTime(name, b, m) == 2.5f);
    if (g_bad) { printf("00a36df0 FAIL\n"); return 1; }
    printf("00a36df0_TEST PASS\n");
    return 0;
}
