// Behaviour test of 0x00C267E0, run on the object of the row: under the lock: a live request with more than its header finds or makes sample and driver and starts the event; every failure on the way; the request is always released and deleted
#define ROW "00c267e0"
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
// the first, second .. destructor of a lock or a text on the way throws when it is through: nothing is destroyed twice, everything else goes
static int g_late; static void Late() { if (g_late && !--g_late) throw 3; }
#define LATE(call, gone) do { int k = 1; for (;; ++k) { int caught = 0; g_log[0] = 0; g_late = k; try { call; } catch (int) { caught = 1; } if (g_late) { g_late = 0; break; } if (!caught || !(gone)) printf("throw in destructor %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 1); g_log[0] = 0; } while (0)
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
class PKCCriticalSection { public: PKCCriticalSection(); ~PKCCriticalSection(); long m_words[6]; }; PKCCriticalSection::PKCCriticalSection() { } PKCCriticalSection::~PKCCriticalSection() { }
class PKCProtectionInstance { public: PKCProtectionInstance(PKCCriticalSection* lock); ~PKCProtectionInstance(); long m_words[2]; };
PKCCriticalSection g_soundSystemLock; static int g_depth;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock) { Fuse(); CHECK(lock == &g_soundSystemLock); ++g_depth; m_words[0] = 0x4c4f434b; Step("L"); } PKCProtectionInstance::~PKCProtectionInstance() { CHECK(m_words[0] == 0x4c4f434b); --g_depth; Step("U"); Late(); }
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
typedef void* (__fastcall* SLOT)(void* self, int, void* argument); static void* __fastcall Wrong(void*, int, void*) { CHECK(!"another slot of the class table"); return 0; }
struct Table { SLOT slot[24]; Table() { for (int i = 0; i < 24; ++i) slot[i] = Wrong; } };
struct CSoundEventManager; class CStreamSoundBank; struct CSample; struct CDriver; struct CSoundEvent; struct CPKVoiceParams; struct CAudioFormat { long length, start, end; unsigned short channels, codec; unsigned long rate; }; struct CSoundPlayParameters { CSoundPlayParameters(); long w[5]; };
class PKCHandleBasedMemoryPool { public: void* GetPointerFromHandle(long); void Lock(long); void Unlock(long); }; class CPooledResource { public: long IsActive(); void Release(CSoundEventManager*); ~CPooledResource(); }; class CSampleHeader { public: long GetFormat(CAudioFormat*, unsigned long) const; long FillPlayParameters(CSoundPlayParameters&) const; long w[9]; }; class CStreamSoundBank { public: CSample* CreateBufferedSample(const CAudioFormat*, unsigned long, long, long); CDriver* CreateDriver(CSample*, const CSoundPlayParameters&); };
struct CStreamBuffer { CStreamBuffer(); ~CStreamBuffer(); void Attach(CSoundEventManager*, CSample*, long, long); long FinishLoading(CSoundEventManager*, long); void Release(CSoundEventManager*); }; struct CSoundEventManager { CSoundEvent* StartEvent(CDriver*, long, const CPKVoiceParams*, long*); }; struct CStreamLoadHandler { virtual void Process(CPooledResource*); };
static long g_h[2], g_m[0x890 / 4], g_r[0x78 / 4], g_bank[0x80 / 4], g_pool[20], g_smp[8], g_made[8], g_drv[4], g_buf[11]; static Table g_t[2]; static int g_active = 1, g_format, g_finish, g_fill; static CSample* g_hit; static CDriver *g_dhit, *g_new; static CSample* g_use;
#define POOL CHECK((void*)this == g_m + 0x360 / 4 && h == 5)
void PKCHandleBasedMemoryPool::Lock(long h) { Fuse(); POOL; Step("+"); } void PKCHandleBasedMemoryPool::Unlock(long h) { Fuse(); POOL; Step("-"); Throw(); } void* PKCHandleBasedMemoryPool::GetPointerFromHandle(long h) { POOL; return g_pool; } long CPooledResource::IsActive() { CHECK((void*)this == g_r); return g_active; } void CPooledResource::Release(CSoundEventManager* m) { Fuse(); CHECK((void*)this == g_r && (void*)m == g_m); Step("R"); } CPooledResource::~CPooledResource() { CHECK((void*)this == g_r); Step("~"); }
static void Header(const CSampleHeader* h) { for (int i = 0; i < 9; ++i) CHECK(h->w[i] == 900 + i); } long CSampleHeader::GetFormat(CAudioFormat* f, unsigned long size) const { Fuse(); Header(this); CHECK(size == 0x25 && !f->length && !f->start && !f->end && f->channels == 1 && !f->codec && f->rate == 44100); f->length = 1234; Step("f"); return g_format; } long CSampleHeader::FillPlayParameters(CSoundPlayParameters& p) const { Fuse(); Header(this); CHECK(p.w[0] == 4321); p.w[1] = 8; Step("p"); return g_fill; } CSoundPlayParameters::CSoundPlayParameters() { w[0] = 4321; }
CSample* CStreamSoundBank::CreateBufferedSample(const CAudioFormat* f, unsigned long key, long head, long one) { Fuse(); CHECK((void*)this == g_bank && f->length == 1234 && key == 700 && head == 0x24 && one == 1); Step("s"); return (CSample*)g_made; } CDriver* CStreamSoundBank::CreateDriver(CSample* s, const CSoundPlayParameters& p) { Fuse(); CHECK((void*)this == g_bank && s == g_use && p.w[1] == 8); Step("v"); return g_new; }
CStreamBuffer::CStreamBuffer() { Fuse(); CHECK((void*)this == g_buf); Step("b"); } CStreamBuffer::~CStreamBuffer() { CHECK((void*)this == g_buf); Step("x"); } void CStreamBuffer::Attach(CSoundEventManager* m, CSample* s, long handle, long users) { Fuse(); CHECK((void*)this == g_buf && (void*)m == g_m && (void*)s == g_made && handle == 5 && users == 33); Step("A"); } long CStreamBuffer::FinishLoading(CSoundEventManager* m, long one) { Fuse(); CHECK((void*)this == g_buf && (void*)m == g_m && one == 1 && g_r[1] == -1); Step("F"); return g_finish; } void CStreamBuffer::Release(CSoundEventManager* m) { Fuse(); CHECK((void*)this == g_buf && (void*)m == g_m); Step("r"); }
void* __cdecl operator new(unsigned int size) { Fuse(); CHECK(size == 0x2c); Step("n"); return g_buf; } void __cdecl operator delete(void* p) { CHECK(p == g_buf || p == g_r); Step(p == g_r ? "D" : "d"); } CSoundEvent* CSoundEventManager::StartEvent(CDriver* d, long zero, const CPKVoiceParams* p, long* id) { Fuse(); CHECK((void*)this == g_m && (d == g_dhit || d == g_new) && d && !zero && (void*)p == g_r + 9 && id == g_r + 2); Step("E"); return 0; }
static void* __fastcall Samples(void* self, int, void* key) { Fuse(); CHECK(self == g_bank + 0x38 / 4 && *(long*)key == 700); Step("S"); return g_hit; } static void* __fastcall Drivers(void* self, int, void* s) { Fuse(); CHECK(self == g_bank + 0x50 / 4 && *(CSample**)s == g_use); Step("V"); return g_dhit; }
static void Run(int size, int flag) { g_r[1] = 5; g_r[3] = 33; g_r[4] = size; g_r[5] = 8; g_r[7] = 700; g_r[8] = (long)g_bank; g_r[0x74 / 4] = flag << 16; Dirty((CStreamLoadHandler*)g_h)->CStreamLoadHandler::Process((CPooledResource*)g_r); }
int main()
{
    g_h[1] = (long)g_m; *(void**)(g_bank + 0x38 / 4) = &g_t[0]; *(void**)(g_bank + 0x50 / 4) = &g_t[1]; g_t[0].slot[17] = Samples; g_t[1].slot[17] = Drivers; for (int i = 0; i < 9; ++i) g_pool[2 + i] = 900 + i;
    Run(0x25, 0); ORDER("L-R~DU"); Run(0x24, 1); ORDER("L-R~DU"); g_active = 0; Run(0x25, 1); ORDER("L-R~DU"); g_active = 1;
    g_hit = g_use = (CSample*)g_smp; g_dhit = (CDriver*)g_drv; Run(0x25, 1); ORDER("L-+-SVER~DU"); CHECK(g_r[1] == 5); g_dhit = 0; g_new = (CDriver*)(g_drv + 1); Run(0x25, 1); ORDER("L-+-SVpvER~DU"); g_new = 0; Run(0x25, 1); ORDER("L-+-SVpvR~DU"); g_fill = -1; Run(0x25, 1); ORDER("L-+-SVpR~DU"); g_fill = 0;
    g_hit = 0; g_use = (CSample*)g_made; g_new = (CDriver*)g_drv; Run(0x25, 1); ORDER("L-+-SfsnbAFVpvER~DU"); CHECK(g_r[1] == -1); g_finish = -1; Run(0x25, 1); ORDER("L-+-SfsnbAFrxdR~DU"); g_format = -1; Run(0x25, 1); ORDER("L-+-SfR~DU"); UNW(Run(0x25, 1), "L-U");
    g_format = g_finish = 0; SWEEP(Run(0x25, 1), !g_depth && Cnt('n') == Cnt('b') + Cnt('d') - Cnt('x'), 40); LATE(Run(0x25, 1), !g_depth && Cnt('n') == Cnt('b') + Cnt('d') - Cnt('x'));
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c267e0_TEST FAIL\n"); return 1; }
    printf("00c267e0_TEST PASS\n");
    return 0;
}
