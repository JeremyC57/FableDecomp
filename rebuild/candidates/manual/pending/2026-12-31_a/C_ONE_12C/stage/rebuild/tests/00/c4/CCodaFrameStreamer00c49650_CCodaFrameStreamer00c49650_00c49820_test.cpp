// Behaviour test for 0x00C49820: the parts take the frame count, every frame is made and posted, the source is created, set and started under the sound lock; no frames: traced; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CCodaFrameStreamer00c49650_CCodaFrameStreamer00c49650_00c49820.cpp"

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
template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity) : m_capacity(capacity), m_pSlots(0), m_used(0), m_writeIndex(0) { }
template<class T> PKCMailbox<T>::PKCMailbox(PKCQueue<T>* queue, long capacity) : m_lock(), m_pQueue(queue), m_available(0, capacity) { }
static int g_order = 0;                                 // the CODA calls in order
static CCodaFrameStreamer* g_context = 0; static FrameDoneCallback g_callback = 0; static unsigned long g_played = 0; static float g_volume = 0.0f;
extern "C" CHANDLE __stdcall CODA_2DSourceCreate(unsigned int flags) { g_lockedCalls += g_held; g_order = g_order * 10 + (flags == 0x10003 ? 1 : 9); return &g_order; }
extern "C" void __stdcall CODA_SourceSetGain(CHANDLE source, float volume) { g_lockedCalls += g_held; g_order = g_order * 10 + (source == &g_order ? 2 : 9); g_volume = volume; }
extern "C" int __stdcall CODA_SourceCreateQueue(void* source, unsigned long frames, FrameDoneCallback callback, CCodaFrameStreamer* context) { g_lockedCalls += g_held; g_order = g_order * 10 + (source == &g_order ? 3 : 9); g_played = frames; g_callback = callback; g_context = context; return 0; }
extern "C" long __stdcall CODA_SourcePlay(void* source, long looping) { g_lockedCalls += g_held; g_order = g_order * 10 + (source == &g_order && looping == 1 ? 4 : 9); return 0; }
static int g_madeFrames = 0; static CCodaFrame* g_sent[8]; static int g_sends = 0; static void* g_box = 0;
CCodaFrame::CCodaFrame(unsigned long channels, unsigned long samples) : m_channels(channels), m_capacity(samples), m_samples(0), m_hBuffer(0), m_pData(0) { ++g_madeFrames; }
CLockedRingBuffer::CLockedRingBuffer(long capacity) : m_capacity(capacity), m_pSlots(0), m_count(0), m_tail(0) { }
CLockedRingBuffer::~CLockedRingBuffer() { }
template<class T> PKCStaticQueue<T>::~PKCStaticQueue() { }
template<class T> long PKCMailbox<T>::Send(const T* item) { g_sent[g_sends++] = *item; g_box = this; return 0; }
void __stdcall CCodaFrameStreamer::OnFrameDone(void*, void*, CCodaFrameStreamer*) { }
CCodaFrameStreamer::~CCodaFrameStreamer() { }
void CCodaFrameStreamer::SubmitFrame(CCodaFrame*) { }
long CCodaFrameStreamer::GetFreeFrameCount() { return 0; }
long CCodaFrameStreamer::GetQueuedFrameCount() { return 0; }
CCodaFrame* CCodaFrameStreamer::GetFrame() { return 0; }
long CCodaFrameStreamer::GetSampleRate() { return 0; }
void CCodaFrameStreamer::SetSourceVolume(float) { }
void* __cdecl operator new(unsigned int size) { return std::malloc(size); }
void __cdecl operator delete(void* block) { std::free(block); }
int main()
{
    int ok = 1;
    CCodaFrameStreamer* streamer = new CCodaFrameStreamer(2, 44100, 3, 64, 0.5f);
    if (streamer->m_channels != 2 || streamer->m_rate != 44100 || streamer->m_frames != 3 || streamer->m_framesOut != 0 || streamer->m_pSource != &g_order) ok = 0;
    if (streamer->m_freeQueue.m_capacity != 3 || streamer->m_freeFrames.m_pQueue != &streamer->m_freeQueue || g_initial != 0 || g_maximum != 3 || streamer->m_inFlight.m_capacity != 3) ok = 0;
    if (g_madeFrames != 3 || g_sends != 3 || g_box != &streamer->m_freeFrames || g_sent[0] == g_sent[1] || g_sent[2]->m_channels != 2 || g_sent[2]->m_capacity != 64) ok = 0;
    if (g_order != 1234 || g_volume != 0.5f || g_played != 3 || g_context != streamer || g_callback != CCodaFrameStreamer::OnFrameDone) ok = 0;
    if (g_lockedCalls != 4 || g_locks != 1 || g_held != 0 || g_section != &g_soundLock || g_breaks != 0 || sizeof(CCodaFrameStreamer) != 0x74) ok = 0;
    new CCodaFrameStreamer(1, 22050, 0, 64, 1.0f);
    if (g_breaks != 1 || g_madeFrames != 3 || std::strcmp(g_said, ".\\CCodaFrameStreamer.cpp(105) : Expecting at least one frame.. sniff sniff\n") != 0) ok = 0;
    std::printf(ok ? "00c49820_TEST PASS\n" : "00c49820_TEST FAIL\n");
    return ok ? 0 : 1;
}
