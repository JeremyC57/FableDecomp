// Behaviour test for CInstanceFormatChannel's constructor @ 0x00C3A720: the queue is built at the start of the channel, then the mailbox from (channel, 1).
#include <cstdio>
#include <cstddef>
#include <new>
#include "libpk/CInstance.h"

static int g_order = 0, g_queue = 0, g_entry = 0, g_fails = 0;
static void* g_queueThis = 0;
static void* g_entryThis = 0;
static CMessageQueue* g_queueArgument = 0;
static long g_maximum = 0;
PKCCriticalSection::PKCCriticalSection() { }
PKCCriticalSection::~PKCCriticalSection() { }
PKCSemaphore::PKCSemaphore(long, long) { }
PKCSemaphore::~PKCSemaphore() { }
template <class T> T PKCOneShotQueue<T>::Take() { return Value; }
template <class T> void PKCOneShotQueue<T>::Put(const T&) { }
template <class T> int PKCOneShotQueue<T>::HasValue() { return 0; }
template <class T> int PKCOneShotQueue<T>::Count() { return 0; }
template <> PKCOneShotQueue<CInstanceFormatMessage>::PKCOneShotQueue() { g_queue = ++g_order; g_queueThis = this; }
CInstanceFormatMailbox::CInstanceFormatMailbox(CMessageQueue* queue, long maximum) : m_semaphore(0, 1)
{
    g_entry = ++g_order;
    g_entryThis = this;
    g_queueArgument = queue;
    g_maximum = maximum;
}

// The row's object is the whole unit of 0x00C39130: its other callees only have to link; none of them runs in this test.
CInstanceFormatChannel::~CInstanceFormatChannel() { }
template <> PKCOneShotQueue<CInstanceFinalMessage>::PKCOneShotQueue() { }
CInstanceFinalMailbox::CInstanceFinalMailbox(CMessageQueue* queue, long maximum) : m_semaphore(0, 1) { }
CInstanceFinalChannel::~CInstanceFinalChannel() { }
template <> PKCOneShotQueue<CInstanceFrameMessage>::PKCOneShotQueue() { }
CInstanceFrameMailbox::CInstanceFrameMailbox(CMessageQueue* queue, long maximum) : m_semaphore(0, 1) { }
CInstanceFrameChannel::~CInstanceFrameChannel() { }
template <> PKCOneShotQueue<SInstanceStartMessage>::PKCOneShotQueue() { }
CInstanceStartMailbox::CInstanceStartMailbox(CMessageQueue* queue, long maximum) : m_semaphore(0, 1) { }
CInstanceStartChannel::~CInstanceStartChannel() { }
template <> PKCOneShotQueue<CInstanceStopMessage>::PKCOneShotQueue() { }
CInstanceStopMailbox::CInstanceStopMailbox(CMessageQueue* queue, long maximum) : m_semaphore(0, 1) { }
CInstanceStopChannel::~CInstanceStopChannel() { }
CASyncDecoder::CASyncDecoder() { }
CASyncDecoder::~CASyncDecoder() { }
extern "C" void __cdecl Unused() { ++g_fails; }                 // the thread's work, a member of the decoder: neither runs in this test
#pragma comment(linker, "/alternatename:??0CASyncDecoderWorker@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CASyncDecoderWorker@@QAE@XZ=_Unused")
CInterpolatedFloat::CInterpolatedFloat(float, float) { }
CInterpolatedFloat::~CInterpolatedFloat() { }

int main()
{
    static void* storage[64];
    CInstanceFormatChannel* channel = new (storage) CInstanceFormatChannel;
    if ((void*)channel != (void*)storage || g_queue != 1 || g_entry != 2) ++g_fails;
    if (g_queueThis != (void*)&channel->m_head || g_entryThis != (void*)&channel->m_entry) ++g_fails;
    if ((void*)g_queueArgument != (void*)channel || g_maximum != 1) ++g_fails;
    std::printf(g_fails ? "00c3a720_TEST FAIL\n" : "00c3a720_TEST PASS\n");
    return g_fails ? 1 : 0;
}
