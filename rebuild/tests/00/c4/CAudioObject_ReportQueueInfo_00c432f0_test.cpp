// Pass: 00c432f0_TEST PASS
// Behaviour test for 0x00C432F0 CCodaSource::QueueCallback (was CAudioObject::ReportQueueInfo, NF217; respelt NFB19 queue): links the row
//   object; the queue's CCodaBufferQueue::GetDesc 0x00C442F0 (CX1_CODAQ_1; was the stand-in CircularQueue::GetInfo) is stubbed (fills five words), the callback records its arguments. The
//   source is the landed CAudioObject layout (callback +0xD4, data +0xD8, queue +0x54) viewed as engine/CCodaSource.h; QueueCallback is a
//   qualified non-virtual call. No callback set: nothing is called.
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaSource.h"
#include <cstdio>
#include <cstring>
struct SQueueInfo {                                 // 20 bytes (CODA.h CQUEUEDESC), filled by GetDesc 0x00C442F0
    unsigned long m_capacity;                       // +0x00 (queue +0x08)
    void*         m_items;                          // +0x04 (queue +0x00)
    void*         m_times;                          // +0x08 (queue +0x04)
    unsigned long m_tail;                           // +0x0c (queue +0x10)
    void*         m_lastItem;                       // +0x10 (queue +0x14)
};

struct SQueueMirror {                               // engine/CCodaBufferQueue.h's layout (the source's +0x54 queue), for the test's setup
    void*         m_items;                          // +0x00
    void*         m_times;                          // +0x04
    unsigned long m_capacity;                       // +0x08
    unsigned long m_head;                           // +0x0c
    unsigned long m_tail;                           // +0x10
    void*         m_lastItem;                       // +0x14
    unsigned long m_stats[3];                       // +0x18
};

class CAudioObject;
typedef void (__stdcall* TQueueCallback)(CAudioObject* object, SQueueInfo* info, void* context);

class CVoice;

class CAudioObject {
public:
    void*          m_vptr;                          // +0x00 (vtable 0x012B5A88)
    unsigned char  m_pad04[0x50 - 4];
    CVoice*        m_pVoice;                        // +0x50
    SQueueMirror   m_queue;                         // +0x54
    unsigned char  m_pad78[0xd4 - 0x78];
    TQueueCallback m_pfnQueueCallback;              // +0xd4
    void*          m_pQueueContext;                 // +0xd8
};

static int g_infoCalls = 0;
void CCodaBufferQueue::GetDesc(_CQUEUEDESC* desc)   // stub of 0x00C442F0 (the row object links it): fills the five words
{
    ++g_infoCalls;
    desc->nBuffers = m_nBuffers; desc->pcBuffers = (const CHANDLE*)m_ppBuffer; desc->pcrtPlays = m_pPlayTime; desc->nPlayBuffer = m_nPlay;
    desc->hLastBuffer = m_hLastBuffer;
}
static int g_calls = 0; static CAudioObject* g_object = 0; static void* g_context = 0; static SQueueInfo g_info;
static void __stdcall OnQueue(CAudioObject* object, SQueueInfo* info, void* context)
{
    ++g_calls; g_object = object; g_context = context; g_info = *info;
}
int main()
{
    static CAudioObject o;
    std::memset(&o, 0, sizeof(o));
    int context = 0;
    o.m_queue.m_capacity = 8; o.m_queue.m_tail = 3; o.m_pQueueContext = &context;
    reinterpret_cast<CCodaSource*>(&o)->QueueCallback();
    if (g_calls != 0 || g_infoCalls != 0) { std::printf("00c432f0_TEST FAIL\n"); return 1; }
    o.m_pfnQueueCallback = OnQueue;
    reinterpret_cast<CCodaSource*>(&o)->QueueCallback();
    if (g_calls != 1 || g_infoCalls != 1 || g_object != &o || g_context != &context || g_info.m_capacity != 8 || g_info.m_tail != 3) {
        std::printf("00c432f0_TEST FAIL\n"); return 1;
    }
    std::printf("00c432f0_TEST PASS\n");
    return 0;
}
