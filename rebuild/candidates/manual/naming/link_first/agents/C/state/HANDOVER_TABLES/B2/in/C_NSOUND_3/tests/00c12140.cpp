// Behaviour test of 0x00C12140, run on the object of the row: events with a sample of the bank stop, the cached buffer of each of its samples goes, the loading buffers are told, every waiting resource of the bank is put away and forgets it
#define ROW "00c12140"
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
#define DEPTH g_depth == 1
struct CSoundEventManager; struct CSoundEventStats; class CString; struct CStreamBuffer { ~CStreamBuffer(); void Release(CSoundEventManager*); long m_words[11]; }; class CStreamSoundBank; class CPooledResource { public: void Deactivate(CSoundEventManager*); long m_words[0x78 / 4]; }; struct CSoundEventSet { CPooledResource* FindWithBank(CStreamSoundBank*); void ReleaseBankBuffers(CStreamSoundBank*); };
struct CSoundEvent { long IsActive() const; bool IsPlaying(CSoundEventManager*); void Stop(CSoundEventManager*); void Restart(CSoundEventManager*); void Update(CSoundEventManager*, unsigned long); void CountInto(CSoundEventStats*); CString Describe(CSoundEventManager*); long m_words[0xb4 / 4]; };
template <class T> class PKCFrallocStatic { public: T* Get(unsigned long index); }; static long g_m[0x890 / 4]; static CSoundEvent g_e[5]; static int g_active[5]; static char g_seen[16];
template<> CSoundEvent* PKCFrallocStatic<CSoundEvent>::Get(unsigned long index) { CHECK((void*)this == g_m + 23 && index < (unsigned long)g_m[24] && DEPTH); Throw(); return &g_e[index]; }
static void Seen(const CSoundEvent* e, char what) { char b[3] = { what, (char)('0' + (e - g_e)), 0 }; Step(b); }
long CSoundEvent::IsActive() const { return g_active[this - g_e]; }
struct CSoundEventManager { void ReleaseBank(CStreamSoundBank*); }; static long g_b[0x80 / 4], g_smp[3][3], g_other[3]; static long* g_data[3] = { g_smp[0], g_smp[1], g_smp[2] }; static CStreamBuffer* g_buf; static CPooledResource g_res[2]; static int g_found; static Table g_t; static char g_heap[0x2c]; static void* g_freed;
void CSoundEvent::Stop(CSoundEventManager* m) { Fuse(); CHECK((void*)m == g_m && g_depth == 1); Seen(this, 's'); } void CStreamBuffer::Release(CSoundEventManager* m) { Fuse(); CHECK((void*)m == g_m && (void*)this == g_heap); Step("R"); } CStreamBuffer::~CStreamBuffer() { CHECK((void*)this == g_heap || !"the buffer"); Step("~"); } void __cdecl operator delete(void* p) { g_freed = p; Step("d"); }
static void* __fastcall Find(void* self, int, void* sample) { Fuse(); CHECK(self == g_m + 0x284 / 4 && g_depth == 1); Step(*(long**)sample == g_smp[0] ? "0" : *(long**)sample == g_smp[1] ? "1" : *(long**)sample == g_smp[2] ? "2" : "!"); return *(long**)sample == g_smp[1] ? g_heap : 0; }
void CSoundEventSet::ReleaseBankBuffers(CStreamSoundBank* b) { Fuse(); CHECK((void*)this == g_m + 11 && (void*)b == g_b); Step("b"); } CPooledResource* CSoundEventSet::FindWithBank(CStreamSoundBank* b) { Fuse(); CHECK((void*)this == g_m + 11 && (void*)b == g_b); Step("f"); return g_found < 2 ? &g_res[g_found++] : 0; }
void CPooledResource::Deactivate(CSoundEventManager* m) { Fuse(); CHECK((void*)m == g_m && m_words[8] == (long)g_b); Step("D"); }
int main()
{
    CSoundEventManager* m = (CSoundEventManager*)g_m; CStreamSoundBank* b = (CStreamSoundBank*)g_b; *(void**)(g_m + 0x284 / 4) = &g_t; g_t.slot[17] = Find; g_found = 2; Dirty(m)->ReleaseBank(b); ORDER("LbfU");
    g_m[24] = 5; for (int i = 0; i < 5; ++i) g_active[i] = i != 1; for (int k = 0; k < 3; ++k) g_smp[k][1] = (long)g_b; g_other[1] = 5; g_e[0].m_words[6] = (long)g_smp[2]; g_e[1].m_words[6] = (long)g_smp[0]; g_e[3].m_words[6] = (long)g_other; g_e[4].m_words[6] = (long)g_smp[0]; g_b[11] = (long)g_data; g_b[13] = 3; g_found = 0; g_res[0].m_words[8] = g_res[1].m_words[8] = (long)g_b;
    Dirty(m)->ReleaseBank(b); ORDER("Ls0s401R~d2bfDfDfU"); CHECK(g_freed == g_heap && !g_res[0].m_words[8] && !g_res[1].m_words[8]); UNW(Dirty(m)->ReleaseBank(b), "LU"); CHECK(!g_depth);
    SWEEP(Dirty(m)->ReleaseBank(b), !g_depth, 40); LATE(Dirty(m)->ReleaseBank(b), !g_depth);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c12140_TEST FAIL\n"); return 1; }
    printf("00c12140_TEST PASS\n");
    return 0;
}
