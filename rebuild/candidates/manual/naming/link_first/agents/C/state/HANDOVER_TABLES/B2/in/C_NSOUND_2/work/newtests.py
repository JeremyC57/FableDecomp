# --- rows that joined after the check
t('00c354a0','the semaphore is waited for, 20 ms of sleep, the thread handle closed and cleared, then the semaphore destroyed','''#include "libpk/PKCSemaphore.h"
struct PKCThreadManager { ~PKCThreadManager(); long word[3]; };
static const void* g_sem; void PKCSemaphore::Wait() { g_sem = this; Step("w"); } PKCSemaphore::~PKCSemaphore() { CHECK(g_sem == this); Step("x"); }
static unsigned long g_ms; static void* g_handle; static long* g_word; static void __stdcall FSleep(unsigned long ms) { g_ms = ms; Step("s"); } static int __stdcall FClose(void* h) { g_handle = h; CHECK(g_word[1] == 0x1234); Step("c"); return 1; }
extern "C" { void (__stdcall* _imp__Sleep)(unsigned long) = FSleep; int (__stdcall* _imp__CloseHandle)(void*) = FClose; }
#pragma comment(linker, "/alternatename:__imp__Sleep@4=__imp__Sleep")
INT_MAIN
    long raw[3] = { 5, 0x1234, 7 }; g_word = raw; ((PKCThreadManager*)raw)->~PKCThreadManager(); ORDER("wscx"); CHECK(g_sem == raw + 2 && g_ms == 20 && g_handle == (void*)0x1234); CHECK(raw[0] == 5 && raw[1] == 0 && raw[2] == 7);
''')
t('00c2d490','every busy instance is updated with the three counts; one that becomes idle while a request waits starts it, becomes the current one and is updated again','''class CInstance { public: bool IsIdle() const; void Update(unsigned long, unsigned long, unsigned long); }; struct SThemeRequest; struct CInstanceManager { void Update(); void UseInstance(unsigned int index, const SThemeRequest* request); };
static long g_m[0x344 / 4]; static int g_busy[2]; static int g_used = -1; static int At(const void* p) { long d = (const char*)p - (const char*)g_m - 0x18; CHECK(d == 0 || d == 0x180); return d != 0; }
bool CInstance::IsIdle() const { return g_busy[At(this)] == 0; }
void CInstance::Update(unsigned long a, unsigned long b, unsigned long c) { int i = At(this); CHECK(a == 4 && b == 512 && c == 2); Step(i ? "B" : "A"); if (g_busy[i] < 9) --g_busy[i]; }
void CInstanceManager::UseInstance(unsigned int index, const SThemeRequest* request) { CHECK((void*)this == g_m && (const char*)request == (const char*)g_m + 0x320 && ((char*)g_m)[0x33c] == 1); g_used = index; g_busy[index] = 9; Step("u"); }
INT_MAIN
    CInstanceManager* m = (CInstanceManager*)g_m; char* wait = (char*)g_m + 0x33c; g_m[3] = 4; g_m[4] = 512; g_m[5] = 2; g_m[0x318 / 4] = 7;
    m->Update(); ORDER(""); g_busy[0] = 9; m->Update(); ORDER("A"); g_busy[1] = 9; m->Update(); ORDER("AB"); *wait = 1; m->Update(); ORDER("AB"); CHECK(g_used == -1 && *wait == 1 && g_m[0x318 / 4] == 7);
    g_busy[1] = 1; m->Update(); ORDER("ABuB"); CHECK(g_used == 1 && g_m[0x318 / 4] == 1 && !*wait); g_busy[0] = 1; m->Update(); ORDER("AB"); CHECK(g_busy[0] == 0 && g_m[0x318 / 4] == 1); g_busy[0] = 1; *wait = 1; m->Update(); ORDER("AuAB"); CHECK(g_used == 0 && g_m[0x318 / 4] == 0 && !*wait);
''')
IM='#define FABLE_RETAIL_CINSTANCEMANAGER_INSTANCES\n#include "libpk/CInstanceManager.h"\n'
t('00c2d2f0','reader parameters, counts and file manager in their places, two instances built and given the gain, no request waiting','''#include <new>
struct PKCBufferedReaderParams { long a, b, c; }; class PKCFileManager; class CInstance { public: CInstance(); ~CInstance(); void SetScale(float scale); long body[0x60]; }; struct SThemeRequest { SThemeRequest(); long word[7]; };
struct CInstanceManager { CInstanceManager(PKCFileManager* files, const PKCBufferedReaderParams& segment, unsigned long frames, unsigned long samples, unsigned long prime, float gain); long word[0x340 / 4]; };
static long g_m[0x344 / 4]; static int At(const void* p) { long d = (const char*)p - (const char*)g_m - 0x18; CHECK(d == 0 || d == 0x180); return d != 0; }
CInstance::CInstance() { Throw(); Step(At(this) ? "B" : "A"); } CInstance::~CInstance() { Step("x"); } void CInstance::SetScale(float s) { CHECK(s == 0.25f); Step(At(this) ? "2" : "1"); } SThemeRequest::SThemeRequest() { CHECK((char*)this == (char*)g_m + 0x320); Step("r"); }
class PKCWideString { public: ~PKCWideString(); }; PKCWideString::~PKCWideString() { Step("n"); }
INT_MAIN
    memset(g_m, 0x55, sizeof g_m); PKCBufferedReaderParams p = { 21, 22, 23 }; void* q = new (g_m) CInstanceManager((PKCFileManager*)0x1234, p, 4, 512, 2, 0.25f); CHECK(q == g_m); ORDER("ABr12");
    CHECK(g_m[0] == 21 && g_m[1] == 22 && g_m[2] == 23 && g_m[3] == 4 && g_m[4] == 512 && g_m[5] == 2 && g_m[0x318 / 4] == 0 && g_m[0x31c / 4] == 0x1234 && W(g_m, 0x33c) == 0x55555500 && g_m[0x340 / 4] == 0x55555555);
    THROWS(new (g_m) CInstanceManager((PKCFileManager*)0x1234, p, 4, 512, 2, 0.25f));
''')
t('00c16050','system, send faders and gains in their places; the instance manager gets file manager, granularity and the two buffer counts, the three PCM counts and the gain; no memory leaves none','''#include <new>
#include "libpk/CSoundPlayer.h"
#include "engine/LHA_CSystem.h"
struct PKCBufferedReaderParams { long a, b, c; }; class PKCFileManager; struct CInstanceManager { CInstanceManager(PKCFileManager* files, const PKCBufferedReaderParams& segment, unsigned long frames, unsigned long samples, unsigned long prime, float gain); };
static long g_mem[0x340 / 4]; static int g_fail; static long g_a[7]; static float g_gain; static unsigned g_size; void* __cdecl operator new(unsigned int size) { g_size = size; Step("n"); return g_fail ? 0 : g_mem; } void __cdecl operator delete(void* p) { CHECK(p == g_mem); Step("d"); }
CInstanceManager::CInstanceManager(PKCFileManager* f, const PKCBufferedReaderParams& s, unsigned long a, unsigned long b, unsigned long c, float g) { CHECK(this == (void*)g_mem); long v[7] = { (long)f, s.a, s.b, s.c, a, b, c }; memcpy(g_a, v, sizeof v); g_gain = g; Step("m"); }
float CSoundPlayer::GetGain() { CHECK(Gain == 1.0f && Pitch == 1.0f && !Instances); Step("g"); return 0.25f; } CSoundPlayer::~CSoundPlayer() { }
static int g_slot; void CSoundPlayer::Play(const unsigned short*, const LHA::CMusicPlayOptions&) { g_slot = 1; } void CSoundPlayer::Stop(unsigned int) { g_slot = 2; } void CSoundPlayer::SetGlobalGain(float) { g_slot = 3; } void CSoundPlayer::SetGlobalPitch(float) { g_slot = 4; } void CSoundPlayer::SetGlobalPan(float) { g_slot = 5; }
LHA::CMusicSystem::EStatus CSoundPlayer::GetEngineStatus(float&) { g_slot = 6; return E_STATUS_STOPPED; } void CSoundPlayer::SetOutputPCMBufferCount(unsigned int) { g_slot = 7; } void CSoundPlayer::SetOutputPCMBufferSampleSize(unsigned int) { g_slot = 8; } void CSoundPlayer::SetOutputPCMPreloadBufferCount(unsigned int) { g_slot = 9; }
void CSoundPlayer::SetDiskByteGranularity(unsigned int) { g_slot = 10; } void CSoundPlayer::SetDiskFrontBufferCount(unsigned int) { g_slot = 11; } void CSoundPlayer::SetDiskBackBufferCount(unsigned int) { g_slot = 12; }
INT_MAIN
    static long system[0x20]; system[0x5c / 4] = 0x1234; LHA::CInitialiseMusicOptions o; o.GainSendFaders = 0x11; o.PitchSendFaders = 0x22; o.OutputPCMBufferCount = 4; o.OutputPCMBufferSampleSize = 512; o.OutputPCMPreloadBufferCount = 2; o.DiskByteGranularity = 21; o.DiskFrontBufferCount = 23; o.DiskBackBufferCount = 22;
    long raw[7]; memset(raw, 0x55, sizeof raw); CSoundPlayer* p = new (raw) CSoundPlayer((CSoundSystem*)system, o, 0); ORDER("gnm"); CHECK((void*)p == raw && raw[1] == (long)system && raw[2] == (long)g_mem && raw[3] == 0x220011 && F(raw, 0x10) == 1.0f && F(raw, 0x14) == 1.0f && raw[6] == 0x55555555 && g_size == 0x340);
    long want[7] = { 0x1234, 21, 22, 23, 4, 512, 2 }; CHECK(!memcmp(g_a, want, sizeof want) && g_gain == 0.25f); LHA::CMusicSystem* i = p; i->Stop(0); CHECK(g_slot == 2); i->SetDiskBackBufferCount(0); CHECK(g_slot == 12); i->SetGlobalPan(0); CHECK(g_slot == 5);
    g_fail = 1; new (raw) CSoundPlayer((CSoundSystem*)system, o, 0); ORDER("gn"); CHECK(raw[2] == 0);
''')
BR='''struct SStreamSegment { unsigned long granularity, behind, ahead; }; struct SReadRequest { unsigned long id; }; template<class T> class PKCStaticQueue { public: PKCStaticQueue(long capacity); ~PKCStaticQueue(); long word[5]; }; class PKCMailbox { public: PKCMailbox(void* queue, long capacity); long word[8]; };
class PKCCriticalSection { public: ~PKCCriticalSection(); }; class PKCSemaphore { public: ~PKCSemaphore(); };
class PKCBufferedReader { public: PKCBufferedReader(void* source, const SStreamSegment& segment); ~PKCBufferedReader(); virtual void OnReadComplete(bool success, unsigned char* id); void ReturnAllBuffers(); };
static int g_done; void PKCBufferedReader::OnReadComplete(bool success, unsigned char* id) { g_done = success && *id == 9; }
static const void* g_a[4]; PKCSemaphore::~PKCSemaphore() { g_a[0] = this; Step("S"); } PKCCriticalSection::~PKCCriticalSection() { g_a[1] = this; Step("L"); } template<> PKCStaticQueue<SReadRequest>::~PKCStaticQueue() { g_a[2] = this; Step("Q"); }
'''
t('00c4b300','the words of the segment, a free mark for every buffer, the memory of all buffers and the size of the source; four faults are reported with file and line','#include <new>\n'+STR+BR+'''static long g_cap[2]; static const void* g_q; template<> PKCStaticQueue<SReadRequest>::PKCStaticQueue(long c) { Throw(); g_a[3] = this; g_cap[0] = c; Step("q"); } PKCMailbox::PKCMailbox(void* q, long c) { g_a[0] = this; g_q = q; g_cap[1] = c; Step("m"); }
static unsigned char g_heap[2][8192]; static int g_n, g_fail; static unsigned g_size[2]; void* __cdecl operator new(unsigned int size) { int k = g_n++ & 1; g_size[k] = size; memset(g_heap[k], 0x66, 8192); return g_fail == k + 1 ? 0 : g_heap[k]; } void __cdecl operator delete(void*) { }
class Source { public: virtual bool GetSize(unsigned long* size) { *size = 1234; return ok; } bool ok; };
INT_MAIN
    static long raw[0x74 / 4]; memset(raw, 0x55, sizeof raw); Source s; s.ok = true; SStreamSegment g = { 512, 2, 6 }; void* p = new (raw) PKCBufferedReader(&s, g); CHECK(p == raw); ORDER("qm"); CHECK(g_a[3] == raw + 13 && g_a[0] == raw + 18 && g_q == raw + 13 && g_cap[0] == 8 && g_cap[1] == 8 && !g_breaks);
    CHECK(raw[1] == (long)g_heap[0] && raw[2] == 512 && raw[3] == 6 && raw[4] == 2 && raw[5] == 8 && raw[6] == (long)&s && raw[7] == (long)g_heap[1] && raw[8] == 1234); CHECK(!raw[9] && !raw[10] && !raw[11] && !raw[12] && !raw[26] && !raw[27] && raw[28] == 0x55555555); CHECK(g_size[0] == 8 && g_size[1] == 4096);
    for (int i = 0; i < 8; ++i) CHECK(g_heap[0][i] == 0xff); CHECK(g_heap[0][8] == 0x66); unsigned char id = 9; void (__fastcall* slot)(void*, int, bool, unsigned char*) = *(void (__fastcall**)(void*, int, bool, unsigned char*))raw[0]; slot(raw, 0, true, &id); CHECK(g_done);
    s.ok = false; g.granularity = 16; g.behind = 200; g.ahead = 55; new (raw) PKCBufferedReader(&s, g); CHECK(raw[8] == 0 && g_breaks == 1 && g_hooks == 1 && !strcmp(g_line, ".\\\\PKCBufferedReader.cpp(34) : Error: Num buffers must be less than 255 and non zero (255)\\n")); g.ahead = 54; g_breaks = 0; new (raw) PKCBufferedReader(&s, g); CHECK(!g_breaks);
    g.behind = g.ahead = 0; new (raw) PKCBufferedReader(&s, g); CHECK(g_breaks == 1 && !strcmp(g_line, ".\\\\PKCBufferedReader.cpp(34) : Error: Num buffers must be less than 255 and non zero (0)\\n")); g_breaks = 0; g.granularity = 0; g.behind = 1; new (raw) PKCBufferedReader(&s, g); CHECK(g_breaks == 1 && !strcmp(g_line, ".\\\\PKCBufferedReader.cpp(35) : Error: Granularity cannot be 0\\n"));
    g_breaks = 0; g.granularity = 16; g_fail = 2; new (raw) PKCBufferedReader(&s, g); CHECK(g_breaks == 1 && !raw[7] && !strcmp(g_line, ".\\\\PKCBufferedReader.cpp(44) : Error: EMEM\\n")); g_breaks = 0; g_pfnAssertHook = 0; int hooks = g_hooks; g_fail = 0; g.granularity = 0; new (raw) PKCBufferedReader(&s, g); CHECK(g_breaks == 1 && g_hooks == hooks);
    g_log[0] = 0; THROWS(new (raw) PKCBufferedReader(&s, g));
''')
t('00c4b270','the class table is stored, the buffers handed back, marks and memory freed, then semaphore, lock and queue destroyed',BR+'''static long g_raw[0x70 / 4]; static int g_ret; static void* g_f[2]; static int g_n; void PKCBufferedReader::ReturnAllBuffers() { CHECK((void*)this == g_raw && g_raw[0]); Throw(); ++g_ret; Step("r"); } void __cdecl operator delete(void* p) { g_f[g_n++ & 1] = p; Step("d"); }
struct Holder { PKCBufferedReader part; ~Holder() { } };
INT_MAIN
    g_raw[1] = 0x1111; g_raw[7] = 0x7777; ((Holder*)g_raw)->~Holder(); ORDER("rddSLQ"); CHECK(g_f[0] == (void*)0x1111 && g_f[1] == (void*)0x7777 && g_a[0] == (char*)g_raw + 0x64 && g_a[1] == g_raw + 18 && g_a[2] == g_raw + 13);
    unsigned char id = 9; void (__fastcall* slot)(void*, int, bool, unsigned char*) = *(void (__fastcall**)(void*, int, bool, unsigned char*))g_raw[0]; slot(g_raw, 0, true, &id); CHECK(g_done);
    int caught = 0; g_throw = 1; try { ((Holder*)g_raw)->~Holder(); } catch (int) { caught = 1; } CHECK(caught); ORDER("SLQ");   // the members go even when a buffer cannot be handed back
''')
