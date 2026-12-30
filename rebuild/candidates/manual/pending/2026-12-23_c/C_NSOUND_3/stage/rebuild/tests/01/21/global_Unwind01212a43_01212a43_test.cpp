// Behaviour test of 0x00C21780, the parent of the unwind row 0x01212A43, run on the object of the row: every way of the start: no sample, still loading, a cached buffer, no memory, streaming, loading, their failures, with and without a free player
#define ROW "01212a43"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// the stack below every call of the row's function is filled with 0x5A: a start value that it does not store is noticed
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*Fill)() = FillStack; template <class P> static P Dirty(P p) { Fill(); return p; }
static int g_fuse, g_text; static void Fuse() { if (g_fuse && !--g_fuse) throw 2; }   // the callee at which the fuse has burnt down throws
static int Cnt(char c) { int n = 0; for (const char* p = g_log; *p; ++p) n += *p == c; return n; }
#define SWEEP(call, gone, most) do { int k = 1; for (; k <= most; ++k) { int caught = 0; g_log[0] = 0; g_fuse = k; try { call; } catch (int) { caught = 1; } if (g_fuse) { g_fuse = 0; break; } if (!caught || !(gone)) printf("throw at callee %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 2); g_log[0] = 0; } while (0)
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
typedef void* (__fastcall* SLOT)(void* self, int, void* argument); static void* __fastcall Wrong(void*, int, void*) { CHECK(!"another slot of the class table"); return 0; }
struct Table { SLOT slot[24]; Table() { for (int i = 0; i < 24; ++i) slot[i] = Wrong; } };
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
static int g_early;
#define EARLY(call, order) do { int caught = 0; g_log[0] = 0; g_early = 1; try { call; } catch (int) { caught = 1; } g_early = 0; CHECK(caught); ORDER(order); } while (0)   // the first call throws: nothing lives yet
struct CSoundEventManager; struct CStreamBuffer; struct CPhysicalPlayer; struct CSample { long GetPaddedSize(); long LoadData(CSoundEventManager*, CStreamBuffer*); }; static long g_e[0xb4 / 4], g_m[0x890 / 4], g_buf[11], g_cached[4], g_player[4]; static struct { Table* table; long w[7]; } g_smp; static Table g_t, g_st; static int g_streamed, g_read, g_load, g_finish, g_free, g_handle, g_hit; static bool g_nobuf;
struct CSoundEvent { void CheckState(long); void Stop(CSoundEventManager*); void WaitForData(CSoundEventManager*); void WaitForMemory(CSoundEventManager*); void WaitForPhysicalPlayer(CSoundEventManager*, CStreamBuffer*); void PlayPhysical(CSoundEventManager*, CStreamBuffer*, CPhysicalPlayer*); void Play(CSoundEventManager*); };
class CSampleRef { public: CSample* GetSample() const; }; struct CSoundEventSet { long AllocateHandle(CSoundEventManager*, long, long); }; struct CSoundEventManager { CPhysicalPlayer* GetPhysicalPlayer(unsigned long); }; struct CStreamBuffer { CStreamBuffer(); ~CStreamBuffer(); void Attach(CSoundEventManager*, CSample*, long, long); long FinishLoading(CSoundEventManager*, long); void Release(CSoundEventManager*); };
#define EM CHECK((void*)this == g_e && (void*)m == g_m)
void CSoundEvent::CheckState(long s) { Fuse(); CHECK((void*)this == g_e && s == 1); Step("c"); if (g_early) throw 1; } void CSoundEvent::Stop(CSoundEventManager* m) { Fuse(); EM; Step("X"); } void CSoundEvent::WaitForData(CSoundEventManager* m) { Fuse(); EM; Step("D"); } void CSoundEvent::WaitForMemory(CSoundEventManager* m) { Fuse(); EM; Step("M"); } void CSoundEvent::WaitForPhysicalPlayer(CSoundEventManager* m, CStreamBuffer* b) { Fuse(); EM; CHECK(b == (void*)(g_hit ? g_cached : g_buf)); Step("W"); } void CSoundEvent::PlayPhysical(CSoundEventManager* m, CStreamBuffer* b, CPhysicalPlayer* p) { Fuse(); EM; CHECK(b == (void*)(g_hit ? g_cached : g_buf) && p == (void*)g_player); Step("P"); }
CSample* CSampleRef::GetSample() const { CHECK((void*)this == g_e + 6); return (CSample*)&g_smp; } long CSample::GetPaddedSize() { CHECK(this == (void*)&g_smp); return 5000; } long CSample::LoadData(CSoundEventManager* m, CStreamBuffer* b) { Fuse(); CHECK(this == (void*)&g_smp && (void*)m == g_m && b == (void*)g_buf); Step("l"); return g_load; }
long CSoundEventSet::AllocateHandle(CSoundEventManager* m, long size, long priority) { Fuse(); CHECK((void*)this == g_m + 11 && (void*)m == g_m && size == 5000 && priority == 33); Step("h"); return g_handle; } CPhysicalPlayer* CSoundEventManager::GetPhysicalPlayer(unsigned long priority) { Fuse(); CHECK((void*)this == g_m && priority == 33); Step("g"); return g_free ? (CPhysicalPlayer*)g_player : 0; }
CStreamBuffer::CStreamBuffer() { Fuse(); CHECK((void*)this == g_buf); Step("b"); Throw(); } CStreamBuffer::~CStreamBuffer() { CHECK((void*)this == g_buf); Step("~"); } void CStreamBuffer::Attach(CSoundEventManager* m, CSample* s, long handle, long users) { Fuse(); CHECK((void*)this == g_buf && (void*)m == g_m && s == (void*)&g_smp && handle == g_handle && users == 33); Step("A"); } static long g_ok; long CStreamBuffer::FinishLoading(CSoundEventManager* m, long ok) { Fuse(); CHECK((void*)this == g_buf && (void*)m == g_m); g_ok = ok; Step("F"); return g_finish; } void CStreamBuffer::Release(CSoundEventManager* m) { Fuse(); CHECK((void*)this == g_buf && (void*)m == g_m); Step("R"); }
void* __cdecl operator new(unsigned int size) { Fuse(); CHECK(size == 0x2c); Step("n"); return g_buf; } void __cdecl operator delete(void* p) { CHECK(p == g_buf); Step("d"); }
static void* __fastcall Find(void* self, int, void* s) { Fuse(); CHECK(self == g_m + 0x284 / 4 && *(void**)s == &g_smp); Step("f"); return g_hit ? g_cached : 0; } static void* __fastcall Streamed(void* self) { Fuse(); CHECK(self == &g_smp); Step("s"); return (void*)g_streamed; } static void* __fastcall Read(void* self, int, void* m, void* b) { Fuse(); CHECK(self == &g_smp && m == g_m && b == g_buf); Step("r"); return (void*)g_read; }
static void Run(unsigned short status) { *(unsigned short*)((char*)&g_smp + 0x1c) = status; Dirty((CSoundEvent*)g_e)->Play((CSoundEventManager*)g_m); } static int Status() { return *(unsigned short*)((char*)&g_smp + 0x1c); }
int main()
{
    g_e[5] = 33; *(void**)(g_m + 0x284 / 4) = &g_t; g_t.slot[17] = Find; g_smp.table = &g_st; g_st.slot[3] = (SLOT)Streamed; g_st.slot[1] = (SLOT)Read;
    EARLY(Run(1), "c"); Run(0); ORDER("cX"); Run(2); ORDER("cD"); g_hit = 1; g_free = 1; Run(1); ORDER("cfgP"); g_free = 0; Run(1); ORDER("cfgW"); g_hit = 0; g_handle = -1; Run(1); ORDER("cfhM"); g_handle = 0;
    g_streamed = 1; Run(1); ORDER("cfhnbAsrD"); CHECK(Status() == 2); g_read = -1; Run(1); ORDER("cfhnbAsrFR~dX"); CHECK(Status() == 1 && g_ok == 0); g_streamed = 0;
    g_free = 1; Run(1); ORDER("cfhnbAslFgP"); CHECK(g_ok == 1 && Status() == 1); g_free = 0; g_load = -1; Run(1); ORDER("cfhnbAslFgW"); CHECK(g_ok == 0); g_load = 5; g_finish = -1; Run(1); ORDER("cfhnbAslFR~dX"); CHECK(g_ok == 1 && Status() == 0); UNW(Run(1), "cfhnbd");
    g_finish = 0; g_load = 0; g_free = 1; SWEEP(Run(1), Cnt('n') == Cnt('b') + Cnt('d') - Cnt('~'), 40);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("01212a43_TEST FAIL\n"); return 1; }
    printf("01212a43_TEST PASS\n");
    return 0;
}
