// Behaviour test of 0x00C11D00, run on the object of the row: the listener frame, the event set, the fader and the plain members are set, the two queues, the resources and the timer host made on the manager in that order; a part that throws leaves nothing behind
#include "engine/LHA_CEngine.h"
#include "engine/LHA_CEventPlayOptions.h"
#include "engine/LHA_CBank.h"
namespace LHA { class CEventParamsCallback; class CCaptureOutput; class CET; class CReverbParameters; }
#include <new>
#define ROW "00c11d00"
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
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*g_fill)() = FillStack;
static int g_fuse, g_text; static void Fuse() { if (g_fuse && !--g_fuse) throw 2; }   // the callee at which the fuse has burnt down throws
static int Cnt(char c) { int n = 0; for (const char* p = g_log; *p; ++p) n += *p == c; return n; }
#define SWEEP(call, gone, most) do { int k = 1; for (; k <= most; ++k) { int caught = 0; g_log[0] = 0; g_fuse = k; try { call; } catch (int) { caught = 1; } if (g_fuse) { g_fuse = 0; break; } if (!caught || !(gone)) printf("throw at callee %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 2); g_log[0] = 0; } while (0)
// the first, second .. destructor of a lock or a text on the way throws when it is through: nothing is destroyed twice, everything else goes
static int g_late; static void Late() { if (g_late && !--g_late) throw 3; }
#define LATE(call, gone) do { int k = 1; for (;; ++k) { int caught = 0; g_log[0] = 0; g_late = k; try { call; } catch (int) { caught = 1; } if (g_late) { g_late = 0; break; } if (!caught || !(gone)) printf("throw in destructor %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 1); g_log[0] = 0; } while (0)
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
static char g_empty[1]; char* _afxPchNil = g_empty; static char g_line[400]; static int g_hooks, g_breaks, g_freed;
class CString { public: char* m_pchData; CString() : m_pchData(_afxPchNil) { } ~CString(); CString& __fastcall operator<<(const char* text); CString& __fastcall operator<<(long value); CString& __fastcall operator<<(unsigned long value); };
static void Add(CString* s, const char* t) { g_text = 1; if (s->m_pchData == _afxPchNil) { g_line[0] = 0; s->m_pchData = g_line; } strcat(g_line, t); }
CString::~CString() { ++g_freed; CHECK(g_text == 1 && m_pchData == g_line); g_text = 0; Late(); }
CString& __fastcall CString::operator<<(const char* text) { Add(this, text); Fuse(); return *this; }
CString& __fastcall CString::operator<<(long value) { char b[16]; sprintf(b, "%ld", value); Add(this, b); Fuse(); return *this; }
CString& __fastcall CString::operator<<(unsigned long value) { char b[16]; sprintf(b, "%lu", value); Add(this, b); Fuse(); return *this; }
struct CDebugBreak { CDebugBreak(); }; CDebugBreak::CDebugBreak() { ++g_breaks; Fuse(); }
static void __fastcall Sink(const char* text) { ++g_hooks; CHECK(text == g_line); CHECK(!g_breaks); Fuse(); }
void (__fastcall* g_pfnAssertHook)(const char* text) = Sink;
struct CSoundSystem { char before[0x70]; float Rate; long after; }; struct CAudioDevice { float GetDefaultRateRatio(); }; struct PKCThreadParams { unsigned long stack; long priority; }; struct PKCTimerTarget;
class CTimerHost { public: long word[6]; CTimerHost(float, long, PKCTimerTarget*, const PKCThreadParams*); };
struct CSteeringWorldEntry; struct CSoundEventSet { CSoundEventSet(long, long, long); ~CSoundEventSet(); }; struct CFader { CFader(float); ~CFader(); }; struct CStreamCompletionQueue { CStreamCompletionQueue(struct CSoundEventManager*); }; struct CStreamLoadQueue { CStreamLoadQueue(struct CSoundEventManager*); }; struct CAudioResources { CAudioResources(void*, void*); };
struct CSoundEventManager { CSoundEventManager(CSoundSystem*, long, long, long, float, float, CSteeringWorldEntry*);
    virtual void SetHeadroomBits(unsigned int);
    virtual void SetCodaMonitorAllowedPostStopTailDurationMS(unsigned int);
    virtual void EnableHRTFHemisphereMirroring(bool);
    virtual void SetEventParamsCallback(LHA::CEventParamsCallback*);
    virtual int GetSampleRate();
    virtual int SetCaptureOutputCallback(LHA::CCaptureOutput*);
    virtual void SetInterruptBehaviourIncorporatesPriority(bool);
    virtual void SetPlatform2DGain(float);
    virtual float GetPlatform2DGain();
    virtual int SetOutputConfig(LHA::CEngine::EOutputConfigs);
    virtual LHA::CEngine::EOutputConfigs GetOutputConfig();
    virtual int SetRolloffCurve(float);
    virtual void SetListenerSpatialData(const LHA::CVector&,const LHA::CVector&,const LHA::CVector&);
    virtual void SetListenerPos(const LHA::CVector&);
    virtual int PlayEvent(const LHA::CET&,const LHA::CEventPlayOptions&);
    virtual int PlayEvent(LHA::CDriver*,float,const LHA::CEventPlayOptions&);
    virtual int PlayEvent(LHA::CBank&,unsigned int,unsigned int,const LHA::CEventPlayOptions&);
    virtual int FindEvent(unsigned int,LHA::CDriver*);
    virtual int FindEvent(unsigned int,const LHA::CET&);
    virtual void StopAllEvents();
    virtual void StopEmitterEvents(unsigned int);
    virtual void StopEventsWithUserData(unsigned int);
    virtual void EventStop(unsigned int);
    virtual void EventRelease(unsigned int);
    virtual void EventSetPan(unsigned int,float);
    virtual void EventSetGain(unsigned int,float);
    virtual void EventSetPitch(unsigned int,float);
    virtual void EventSet3DPos(unsigned int,const LHA::CVector&);
    virtual float EventGetPosition(unsigned int,int&);
    virtual int EventGetState(unsigned int);
    virtual unsigned int GetWaitingEventCount();
    virtual unsigned int GetPlayingEventCount();
    virtual void SetReverbTailWaitTimeMS(float);
    virtual void SetReverbFadeUpTimeMS(float);
    virtual void SetReverbFadeDownTimeMS(float);
    virtual bool SetReverbParameters(const LHA::CReverbParameters&);
    virtual void SetReverbLevel(float,float);
};
void CSoundEventManager::SetHeadroomBits(unsigned int) { Step("0"); } void CSoundEventManager::SetCodaMonitorAllowedPostStopTailDurationMS(unsigned int) { } void CSoundEventManager::EnableHRTFHemisphereMirroring(bool) { } void CSoundEventManager::SetEventParamsCallback(LHA::CEventParamsCallback*) { } int CSoundEventManager::GetSampleRate() { return (int)0; } int CSoundEventManager::SetCaptureOutputCallback(LHA::CCaptureOutput*) { return (int)0; } void CSoundEventManager::SetInterruptBehaviourIncorporatesPriority(bool) { } void CSoundEventManager::SetPlatform2DGain(float) { } float CSoundEventManager::GetPlatform2DGain() { return (float)0; } int CSoundEventManager::SetOutputConfig(LHA::CEngine::EOutputConfigs) { return (int)0; } LHA::CEngine::EOutputConfigs CSoundEventManager::GetOutputConfig() { return (LHA::CEngine::EOutputConfigs)0; } int CSoundEventManager::SetRolloffCurve(float) { return (int)0; } void CSoundEventManager::SetListenerSpatialData(const LHA::CVector&,const LHA::CVector&,const LHA::CVector&) { } void CSoundEventManager::SetListenerPos(const LHA::CVector&) { } int CSoundEventManager::PlayEvent(const LHA::CET&,const LHA::CEventPlayOptions&) { return (int)0; } int CSoundEventManager::PlayEvent(LHA::CDriver*,float,const LHA::CEventPlayOptions&) { return (int)0; } int CSoundEventManager::PlayEvent(LHA::CBank&,unsigned int,unsigned int,const LHA::CEventPlayOptions&) { return (int)0; } int CSoundEventManager::FindEvent(unsigned int,LHA::CDriver*) { return (int)0; } int CSoundEventManager::FindEvent(unsigned int,const LHA::CET&) { return (int)0; } void CSoundEventManager::StopAllEvents() { } void CSoundEventManager::StopEmitterEvents(unsigned int) { } void CSoundEventManager::StopEventsWithUserData(unsigned int) { } void CSoundEventManager::EventStop(unsigned int) { } void CSoundEventManager::EventRelease(unsigned int) { } void CSoundEventManager::EventSetPan(unsigned int,float) { } void CSoundEventManager::EventSetGain(unsigned int,float) { } void CSoundEventManager::EventSetPitch(unsigned int,float) { } void CSoundEventManager::EventSet3DPos(unsigned int,const LHA::CVector&) { } float CSoundEventManager::EventGetPosition(unsigned int,int&) { return (float)0; } int CSoundEventManager::EventGetState(unsigned int) { return (int)0; } unsigned int CSoundEventManager::GetWaitingEventCount() { return (unsigned int)0; } unsigned int CSoundEventManager::GetPlayingEventCount() { return (unsigned int)0; } void CSoundEventManager::SetReverbTailWaitTimeMS(float) { } void CSoundEventManager::SetReverbFadeUpTimeMS(float) { } void CSoundEventManager::SetReverbFadeDownTimeMS(float) { } bool CSoundEventManager::SetReverbParameters(const LHA::CReverbParameters&) { return (bool)0; } void CSoundEventManager::SetReverbLevel(float,float) { }
static long g_raw[0x890 / 4 + 2]; static long g_a[24]; static char g_mem[4][0x400]; static unsigned g_size[4]; static int g_n, g_d, g_early, g_fail;
void* __cdecl operator new(unsigned int n) { Fuse(); if (!g_n) CHECK(!W(g_raw, 0x7b4) && !W(g_raw, 0x7b8) && !W(g_raw, 0x7c4)); CHECK(g_n < 4 && n <= sizeof g_mem[0]); g_size[g_n] = n; Step("n"); ++g_n; return g_fail == g_n ? 0 : g_mem[g_n - 1]; } void __cdecl operator delete(void* p) { CHECK(g_n && p == g_mem[g_n - 1]); Step("d"); }
CSoundEventSet::CSoundEventSet(long a, long b, long c) { if (g_early) throw 1; Fuse(); g_a[0] = (long)this; g_a[1] = a; g_a[2] = b; g_a[3] = c; CHECK(g_raw[2] == 0 && F(g_raw, 0x18) == 1.0f); Step("e"); } CSoundEventSet::~CSoundEventSet() { CHECK((long*)this == g_raw + 11); Step("E"); }
CFader::CFader(float s) { Fuse(); g_a[4] = (long)this; g_a[5] = *(long*)&s; Step("f"); } CFader::~CFader() { CHECK((char*)this == (char*)g_raw + 0x7d8); Step("F"); }
CStreamCompletionQueue::CStreamCompletionQueue(CSoundEventManager* m) { Fuse(); g_a[6] = (long)this; g_a[7] = (long)m; Step("c"); } CStreamLoadQueue::CStreamLoadQueue(CSoundEventManager* m) { Fuse(); g_a[8] = (long)this; g_a[9] = (long)m; Step("l"); }
CAudioResources::CAudioResources(void* m, void* e) { Fuse(); g_a[10] = (long)this; g_a[11] = (long)m; g_a[12] = (long)e; Step("a"); } float CAudioDevice::GetDefaultRateRatio() { Fuse(); g_a[13] = (long)this; Step("g"); return 3.0f; }
CTimerHost::CTimerHost(float r, long a, PKCTimerTarget* t, const PKCThreadParams* p) { Fuse(); g_a[14] = (long)this; g_a[15] = *(long*)&r; g_a[16] = a; g_a[17] = (long)t; g_a[18] = p->stack; g_a[19] = p->priority; Step("t"); }
static CSoundSystem g_owner; static void Make() { g_n = 0; memset(g_a, 0, sizeof g_a); memset(g_raw, 0x55, sizeof g_raw); g_fill(); new (g_raw) CSoundEventManager(&g_owner, 11, 12, 13, 640.0f, 480.0f, (CSteeringWorldEntry*)0x1230); }
static int Zero(unsigned from, unsigned words) { for (unsigned i = 0; i < words; ++i) if (W(g_raw, from + 4 * i)) return 0; return 1; }
static int Gone() { return Cnt('e') == Cnt('E') && Cnt('f') == Cnt('F') && Cnt('d') == (Cnt('n') > Cnt('c') + Cnt('l') + Cnt('a') + Cnt('t')); }   // the parts are destroyed, the memory of the object that threw is given back
int main()
{
    g_owner.Rate = 50.0f; Make(); ORDER("efncnlnagnt"); long m = (long)g_raw;
    CHECK(g_a[0] == m + 0x2c && g_a[1] == 11 && g_a[2] == 12 && g_a[3] == 13 && g_a[4] == m + 0x7d8 && F(g_a, 20) == 20.0f);
    CHECK(g_a[6] == (long)g_mem[0] && g_a[7] == m && g_a[8] == (long)g_mem[1] && g_a[9] == m && g_a[10] == (long)g_mem[2] && g_a[11] == m && g_a[12] == 0x1230 && g_a[13] == (long)g_mem[2]);
    CHECK(g_a[14] == (long)g_mem[3] && F(g_a, 60) == 50.0f && g_a[16] == 0 && g_a[17] == (long)g_mem[2] && g_a[18] == 0x3000 && g_a[19] == 15 && g_size[3] == 0x18 && g_size[0] == 0x40 && g_size[1] == 0x40 && g_size[2] == 0x1c);
    CHECK(g_raw[1] == (long)&g_owner && Zero(8, 4) && F(g_raw, 0x18) == 1.0f && Zero(0x1c, 3) && F(g_raw, 0x28) == 1.0f); CHECK(W(g_raw, 0x7b0) == 0x55555555 && W(g_raw, 0x7b4) == (long)g_mem[0] && W(g_raw, 0x7b8) == (long)g_mem[1] && W(g_raw, 0x7bc) == (long)g_mem[2]);
    CHECK(F(g_raw, 0x7c0) == 1.0f && W(g_raw, 0x7c4) == (long)g_mem[3] && Zero(0x7c8, 2) && F(g_raw, 0x7d0) == 640.0f && F(g_raw, 0x7d4) == 480.0f); CHECK(W(g_raw, 0x828) == 0x55555500 && Zero(0x82c, 22) && W(g_raw, 0x884) == 0x55550100 && W(g_raw, 0x888) == 500 && W(g_raw, 0x88c) == 0 && W(g_raw, 0x890) == 0x55555555);
    ((CSoundEventManager*)g_raw)->SetHeadroomBits(0); (*(CSoundEventManager**)&m)->SetHeadroomBits(0); g_log[0] = 0;
    for (g_fail = 1; g_fail <= 4; ++g_fail) { if (g_fail == 3) continue; Make(); ORDER(g_fail == 1 ? "efnnlnagnt" : g_fail == 2 ? "efncnnagnt" : "efncnlnagn"); CHECK(W(g_raw, g_fail == 1 ? 0x7b4 : g_fail == 2 ? 0x7b8 : 0x7c4) == 0 && F(g_raw, 0x7c0) == 1.0f); } g_fail = 0;
    SWEEP(Make(), Gone(), 40); { int last = 0; g_early = 1; try { Make(); } catch (int) { last = 1; } g_early = 0; CHECK(last); ORDER(""); }
    { int last = 0; g_fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c11d00_TEST FAIL\n"); return 1; }
    printf("00c11d00_TEST PASS\n");
    return 0;
}
