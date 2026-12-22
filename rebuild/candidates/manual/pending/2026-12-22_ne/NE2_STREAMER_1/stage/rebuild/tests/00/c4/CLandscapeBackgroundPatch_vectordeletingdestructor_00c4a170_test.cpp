// Behaviour test for 0x00C4A170: the destructor runs; the object is freed when bit 0 of the flags is set; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CLandscapeBackgroundPatch_vectordeletingdestructor_00c4a170.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
static int g_deletes = 0; static void* g_deleted = 0; static int g_gone = 0;
void __cdecl operator delete(void* block) { ++g_deletes; g_deleted = block; }
PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
static long g_initial = -1, g_maximum = -1; static int g_waits = 0, g_signals = 0, g_closed = 0;
PKCSemaphore::PKCSemaphore(long initialCount, long maximumCount) { g_initial = initialCount; g_maximum = maximumCount; m_hSemaphore = this; }
PKCSemaphore::~PKCSemaphore() { ++g_closed; }
void PKCSemaphore::Wait() { ++g_waits; }
void PKCSemaphore::Release() { ++g_signals; }
template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity) : m_capacity(capacity), m_pSlots(0), m_used(0), m_writeIndex(0) { }
template<class T> PKCMailbox<T>::PKCMailbox(PKCQueue<T>* queue, long capacity) : m_lock(), m_pQueue(queue), m_available(0, capacity) { }
CCodaFrameStreamer::CCodaFrameStreamer(unsigned long channels, long rate, unsigned long frames, unsigned long, float)
    : m_pSource(0), m_freeQueue(frames), m_freeFrames(&m_freeQueue, frames), m_frames(frames), m_rate(rate), m_channels(channels), m_framesOut(0) { }
inline void* operator new(size_t, void* p, int) { return p; }
template<class T> PKCStaticQueue<T>::~PKCStaticQueue() { ++g_gone; }
template<class T> T PKCStaticQueue<T>::Pop() { return T(); }
template<class T> long PKCStaticQueue<T>::Push(const T*) { return 0; }
template<class T> unsigned long PKCStaticQueue<T>::GetCount() { return 0; }
template<class T> long PKCStaticQueue<T>::IsFull() { return 0; }
CLockedRingBuffer::~CLockedRingBuffer() { ++g_gone; }
CCodaFrameStreamer::~CCodaFrameStreamer() { ++g_gone; }
void CCodaFrameStreamer::SubmitFrame(CCodaFrame*) { }
long CCodaFrameStreamer::GetFreeFrameCount() { return 0; }
long CCodaFrameStreamer::GetQueuedFrameCount() { return 0; }
CCodaFrame* CCodaFrameStreamer::GetFrame() { return 0; }
long CCodaFrameStreamer::GetSampleRate() { return 0; }
void CCodaFrameStreamer::SetSourceVolume(float) { }
int main()
{
    int ok = 1;
    void* raw = Zeroed(sizeof(CCodaFrameStreamer));
    CFrameStreamer* p = new (raw, 0) CCodaFrameStreamer(2, 44100, 0, 16, 1.0f);
    void* own = *(void**)raw;
    p->~CFrameStreamer();                                   // flag 0, through slot 6
    if (g_gone != 3 || g_closed != 1 || g_deletes != 0 || *(void**)raw == own) ok = 0;
    p = new (raw, 0) CCodaFrameStreamer(2, 44100, 0, 16, 1.0f);
    if (*(void**)raw != own) ok = 0;
    delete p;                                               // flag 1
    if (g_gone != 6 || g_closed != 2 || g_deletes != 1 || g_deleted != raw) ok = 0;
    std::printf(ok ? "PASS_00c4a170\n" : "00c4a170_TEST FAIL\n");
    return ok ? 0 : 1;
}
