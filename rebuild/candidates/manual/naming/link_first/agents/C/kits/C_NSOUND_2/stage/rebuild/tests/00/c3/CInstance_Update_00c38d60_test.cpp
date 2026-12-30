// Behaviour test of 0x00C38D60, run on the object of the row: each state goes on only when its box has a message: start, prime, read, frame, last frame, end
#define ROW "00c38d60"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
class CCodaFrame { public: unsigned long channels, capacity, samples; long rest[2]; void Silence(); }; struct SStreamFormat { unsigned long channels; long rate; };
struct CInstanceFinalMailbox { long GetCount(); }; struct CInstanceFormatMailbox { long GetCount(); }; struct CInstanceFrameMailbox { long GetCount(); }; struct CInstanceStartMailbox { long GetCount(); }; struct CInstanceStopMailbox { long GetCount(); };
struct CDecoderCloseReplyMailbox; struct CDecoderReadReplyMailbox; class CASyncDecoder { public: void RequestClose(CDecoderCloseReplyMailbox*); void RequestRead(CCodaFrame*, CDecoderReadReplyMailbox*); };
struct CInterpolatedFloat { bool IsSettledAtZero() const; void ApplyGainToFrame(CCodaFrame& frame, unsigned long rate); };
class CCodaFrameStreamer { public: CCodaFrameStreamer(unsigned long channels, long rate, unsigned long frames, unsigned long samples, float volume); virtual void SubmitFrame(CCodaFrame*); virtual long GetFreeFrameCount(); virtual long GetQueuedFrameCount(); virtual CCodaFrame* GetFrame(); virtual long GetSampleRate(); virtual void SetSourceVolume(float); virtual ~CCodaFrameStreamer(); };
class CInstance { public: void Update(unsigned long, unsigned long, unsigned long); void Final(); void Stop(); CCodaFrame* Current(); bool Query(bool*, SStreamFormat*); long CheckFrameStreamer(); };
static char g_empty[1]; char* _afxPchNil = g_empty; static char g_line[400]; static int g_hooks, g_breaks, g_freed;
class CString { public: char* m_pchData; CString() : m_pchData(_afxPchNil) { } ~CString(); CString& __fastcall operator<<(const char* text); CString& __fastcall operator<<(long value); CString& __fastcall operator<<(unsigned long value); };
static void Add(CString* s, const char* t) { if (s->m_pchData == _afxPchNil) { g_line[0] = 0; s->m_pchData = g_line; } strcat(g_line, t); }
CString::~CString() { ++g_freed; }
CString& __fastcall CString::operator<<(const char* text) { Add(this, text); return *this; }
CString& __fastcall CString::operator<<(long value) { char b[16]; sprintf(b, "%ld", value); Add(this, b); return *this; }
CString& __fastcall CString::operator<<(unsigned long value) { char b[16]; sprintf(b, "%lu", value); Add(this, b); return *this; }
struct CDebugBreak { CDebugBreak(); }; CDebugBreak::CDebugBreak() { ++g_breaks; }
static void __fastcall Hook(const char* text) { ++g_hooks; CHECK(text == g_line); CHECK(!g_breaks); }
void (__fastcall* g_pfnAssertHook)(const char* text) = Hook;
static long g_i[0x180 / 4]; static bool g_has[5], g_okay = true, g_stop; static long g_ready, g_queued; static bool g_settled; static CCodaFrame g_frame; static long g_new[5]; static float g_vol; static long g_mem[64]; static int g_none; static unsigned long g_rate;
static bool At(const void* p, unsigned o) { return (const char*)p == (const char*)g_i + o; }
long CInstanceFinalMailbox::GetCount() { CHECK(At(this, 0x0c)); return g_has[0]; } long CInstanceFormatMailbox::GetCount() { CHECK(At(this, 0x40)); return g_has[1]; } long CInstanceFrameMailbox::GetCount() { CHECK(At(this, 0x74)); return g_has[2]; } long CInstanceStartMailbox::GetCount() { Throw(); CHECK(At(this, 0xac)); return g_has[3]; } long CInstanceStopMailbox::GetCount() { CHECK(At(this, 0xd8)); return g_has[4]; }
void CASyncDecoder::RequestClose(CDecoderCloseReplyMailbox* r) { CHECK(At(this, 0xfc) && At(r, 0xd8)); Step("C"); } void CASyncDecoder::RequestRead(CCodaFrame* f, CDecoderReadReplyMailbox* r) { CHECK(At(this, 0xfc) && At(r, 0x74) && f == &g_frame); Step("R"); g_ready = 0; }
bool CInterpolatedFloat::IsSettledAtZero() const { CHECK(At(this, 0x138)); return g_settled; } void CInterpolatedFloat::ApplyGainToFrame(CCodaFrame& f, unsigned long rate) { CHECK(At(this, 0x138) && &f == &g_frame); g_rate = rate; Step("g"); }
CCodaFrameStreamer::CCodaFrameStreamer(unsigned long a, long b, unsigned long c, unsigned long d, float v) { long w[4] = { a, b, c, d }; memcpy(g_new, w, 16); g_vol = v; Step("+"); } void CCodaFrameStreamer::SubmitFrame(CCodaFrame* f) { CHECK(f == &g_frame); Step("s"); } long CCodaFrameStreamer::GetFreeFrameCount() { Step("?"); return 0; } long CCodaFrameStreamer::GetQueuedFrameCount() { return g_queued; }
CCodaFrame* CCodaFrameStreamer::GetFrame() { Step("f"); return &g_frame; } long CCodaFrameStreamer::GetSampleRate() { return 22050; } void CCodaFrameStreamer::SetSourceVolume(float) { Step("?"); } CCodaFrameStreamer::~CCodaFrameStreamer() { Step("-"); } void CCodaFrame::Silence() { Step("0"); }
void CInstance::Final() { Step("F"); } void CInstance::Stop() { Step("T"); } CCodaFrame* CInstance::Current() { return &g_frame; } bool CInstance::Query(bool* stop, SStreamFormat* f) { *stop = g_stop; f->channels = 2; f->rate = 44100; Step("q"); return g_okay; } long CInstance::CheckFrameStreamer() { return g_ready; }
void* __cdecl operator new(unsigned int) { return g_none ? 0 : g_mem; } void __cdecl operator delete(void* p) { if (p) Step("d"); }
static long& State() { return g_i[0xf8 / 4]; } static void Go(long state) { State() = state; ((CInstance*)g_i)->Update(4, 512, 2); }
int main()
{
    long& streamer = g_i[0x16c / 4]; *(float*)&g_i[0x17c / 4] = 0.75f; Go(0); CHECK(State() == 0); Go(6); CHECK(State() == 6); Go(9); CHECK(State() == 9); ORDER("");
    Go(1); CHECK(State() == 1); g_has[3] = true; Go(1); CHECK(State() == 1); ORDER(""); g_has[3] = false; g_has[1] = true; Go(1); ORDER(""); g_has[3] = true;
    g_okay = false; Go(1); ORDER("q"); CHECK(State() == 0); g_stop = true; Go(1); ORDER("qC"); CHECK(State() == 4); g_okay = true;
    Go(1); ORDER("q+f0sf0s"); CHECK(State() == 2 && streamer == (long)g_mem); CHECK(g_new[0] == 2 && g_new[1] == 44100 && g_new[2] == 4 && g_new[3] == 512 && g_vol == 0.75f && !g_hooks);
    Go(2); CHECK(State() == 2); ORDER(""); g_ready = (long)&g_frame; Go(2); ORDER("R"); CHECK(State() == 3);
    Go(3); CHECK(State() == 3); ORDER(""); g_has[2] = true; g_frame.samples = 5; Go(3); ORDER("gs"); CHECK(State() == 2 && g_rate == 22050); g_settled = true; Go(3); ORDER("Cgs"); CHECK(State() == 4); g_settled = false; g_frame.samples = 0; Go(3); ORDER("Cgs"); CHECK(State() == 4);
    g_i[0x170 / 4] = g_i[0x174 / 4] = g_i[0x178 / 4] = 5; Go(4); ORDER(""); g_has[4] = true; g_queued = 1; Go(4); ORDER(""); CHECK(State() == 4 && g_i[0x170 / 4] == 5); g_queued = 0; Go(4); ORDER("T-d"); CHECK(State() == 0 && !streamer && g_i[0x170 / 4] == -1 && g_i[0x174 / 4] == -1 && g_i[0x178 / 4] == -1); Go(4); ORDER("T");
    Go(5); CHECK(State() == 5); ORDER(""); g_has[0] = true; Go(5); ORDER("F"); CHECK(State() == 6);
    State() = 1; ((CInstance*)g_i)->Update(1, 512, 2); CHECK(g_hooks == 1 && g_breaks == 1 && !strcmp(g_line, ".\\CInstance.cpp(203) : Cannot prime more than the streaming buffer count - it will block!\n")); g_breaks = 0; g_none = 1; State() = 1; g_ready = 0; ((CInstance*)g_i)->Update(4, 512, 0); CHECK(g_hooks == 2 && g_breaks == 1 && !strcmp(g_line, ".\\CInstance.cpp(202) : EMEM\n") && !streamer);
    THROWS(Go(1)); CHECK(State() == 1);
    if (g_bad) { printf("00c38d60_TEST FAIL\n"); return 1; }
    printf("00c38d60_TEST PASS\n");
    return 0;
}
