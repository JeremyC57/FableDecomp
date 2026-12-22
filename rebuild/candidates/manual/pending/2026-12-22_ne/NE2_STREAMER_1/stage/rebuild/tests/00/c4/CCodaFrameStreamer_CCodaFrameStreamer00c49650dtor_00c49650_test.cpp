// Behaviour test for 0x00C49650: the source is stopped, released and destroyed under the sound lock, every frame is taken back and deleted, a missing one is traced; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CCodaFrameStreamer_CCodaFrameStreamer00c49650dtor_00c49650.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
static int g_held = 0, g_locks = 0; static PKCCriticalSection* g_section = 0;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) : m_pSection(section), m_tick(0) { ++g_held; ++g_locks; g_section = section; }
PKCProtectionInstance::~PKCProtectionInstance() { --g_held; }
static long g_initial = -1, g_maximum = -1; static int g_waits = 0, g_signals = 0, g_closed = 0;
PKCSemaphore::PKCSemaphore(long initialCount, long maximumCount) { g_initial = initialCount; g_maximum = maximumCount; m_hSemaphore = this; }
PKCSemaphore::~PKCSemaphore() { ++g_closed; }
void PKCSemaphore::Wait() { ++g_waits; }
void PKCSemaphore::Release() { ++g_signals; }
static char g_empty[1] = { 0 }; char* _afxPchNil = g_empty;
static char g_text[256]; static char g_said[256]; static int g_breaks = 0;
CString::~CString() { }
CString& __fastcall CString::operator<<(const char* text) { if (m_pchData == _afxPchNil) { g_text[0] = 0; m_pchData = g_text; } std::strcat(g_text, text); return *this; }
CString& __fastcall CString::operator<<(long value) { std::sprintf(g_text + std::strlen(g_text), "%ld", value); return *this; }
CDebugBreak::CDebugBreak() { ++g_breaks; }
static void __fastcall Said(const char* text) { std::strcpy(g_said, text); }
PFNASSERTHOOK g_pfnAssertHook = Said;
template<class T> T PKCStaticQueue<T>::Pop() { return T(); }
template<class T> long PKCStaticQueue<T>::Push(const T*) { return 0; }
template<class T> unsigned long PKCStaticQueue<T>::GetCount() { return 0; }
template<class T> long PKCStaticQueue<T>::IsFull() { return 0; }
PKCCriticalSection g_soundLock;
static int g_lockedCalls = 0;
static long g_playing = 0; static int g_stops = 0, g_releases = 0, g_destroys = 0; static void* g_source = 0;
extern "C" long __stdcall CODA_IsSourcePlaying(void* source) { g_source = source; g_lockedCalls += g_held; return g_playing; }
extern "C" void __stdcall StopSource_00c49650(void* source, long a, long b) { if (source == g_source && a == 0 && b == 0) ++g_stops; g_lockedCalls += g_held; }
extern "C" void __stdcall ReleaseSource_00c49650(void* source) { if (source == g_source) ++g_releases; g_lockedCalls += g_held; }
extern "C" void __stdcall DestroySource_00c49650(void* source) { if (source == g_source) ++g_destroys; g_lockedCalls += g_held; }
static CCodaFrame* g_frames[4]; static int g_received = 0, g_framesGone = 0, g_ringGone = 0, g_queueGone = 0;
template<class T> T PKCMailbox<T>::Receive() { return g_frames[g_received++]; }
CCodaFrame::~CCodaFrame() { ++g_framesGone; }
CLockedRingBuffer::~CLockedRingBuffer() { ++g_ringGone; }
template<class T> PKCStaticQueue<T>::~PKCStaticQueue() { ++g_queueGone; }
void CCodaFrameStreamer::SubmitFrame(CCodaFrame*) { }
long CCodaFrameStreamer::GetFreeFrameCount() { return 0; }
long CCodaFrameStreamer::GetQueuedFrameCount() { return 0; }
CCodaFrame* CCodaFrameStreamer::GetFrame() { return 0; }
long CCodaFrameStreamer::GetSampleRate() { return 0; }
void CCodaFrameStreamer::SetSourceVolume(float) { }
static int g_deletes = 0; static void* g_deleted = 0;
void __cdecl operator delete(void* block) { ++g_deletes; g_deleted = block; }
int main()
{
    int ok = 1;
    CCodaFrameStreamer* streamer = (CCodaFrameStreamer*)Zeroed(sizeof(CCodaFrameStreamer));
    streamer->m_pSource = &ok; streamer->m_frames = 3; g_playing = 1;
    g_frames[0] = (CCodaFrame*)Zeroed(sizeof(CCodaFrame)); g_frames[1] = 0; g_frames[2] = (CCodaFrame*)Zeroed(sizeof(CCodaFrame));
    streamer->CCodaFrameStreamer::~CCodaFrameStreamer();
    if (g_stops != 1 || g_releases != 1 || g_destroys != 1 || g_source != &ok || streamer->m_pSource != 0 || g_lockedCalls != 4 || g_locks != 1 || g_held != 0 || g_section != &g_soundLock) ok = 0;
    if (g_received != 3 || g_framesGone != 2 || g_deletes != 2 || g_breaks != 1 || std::strcmp(g_said, ".\\CCodaFrameStreamer.cpp(84) : Null frame\n") != 0) ok = 0;
    if (g_ringGone != 1 || g_queueGone != 1 || g_closed != 1 || g_sections != 2) ok = 0;     // the sections of the mailbox and of the ring
    std::printf(ok ? "00c49650_TEST PASS\n" : "00c49650_TEST FAIL\n");
    return ok ? 0 : 1;
}
