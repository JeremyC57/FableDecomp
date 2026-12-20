// Behaviour test for 0x00C442F0 CCodaBufferQueue::GetDesc (GameCODA SDK name, CX1_CODAQ_1; was CircularQueue::GetInfo, NF218): links the
//   row object; checks the five copied words of CODA.h's CQUEUEDESC. The queue is set up through a probe on raw storage (its members are
//   private; the probe mirrors engine/CCodaBufferQueue.h's layout and its size is checked).
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaBufferQueue.h"
#include <cstdio>
#include <cstring>
struct QueueProbe {                                 // engine/CCodaBufferQueue.h's data layout
    void*        items;                             // +0x00 m_ppBuffer
    void*        times;                             // +0x04 m_pPlayTime
    unsigned int buffers;                           // +0x08 m_nBuffers
    unsigned int add;                               // +0x0c m_nAdd
    unsigned int play;                              // +0x10 m_nPlay
    void*        last;                              // +0x14 m_hLastBuffer
    unsigned int format[3];                         // +0x18 m_Format
};

int main()
{
    if (sizeof(QueueProbe) != sizeof(CCodaBufferQueue)) { std::printf("00c442f0_TEST FAIL\n"); return 1; }
    static double storage[(sizeof(CCodaBufferQueue) + 7) / 8];
    void* items[4]; CREFTIME times[4]; char last;
    QueueProbe* p = reinterpret_cast<QueueProbe*>(storage); std::memset(storage, 0, sizeof storage);
    p->items = items; p->times = times; p->buffers = 4; p->add = 99; p->play = 3; p->last = &last;
    _CQUEUEDESC desc; std::memset(&desc, 0, sizeof desc);
    reinterpret_cast<CCodaBufferQueue*>(storage)->GetDesc(&desc);
    if (desc.nBuffers != 4 || desc.pcBuffers != (const CHANDLE*)items || desc.pcrtPlays != times || desc.nPlayBuffer != 3
        || desc.hLastBuffer != (CHANDLE)&last) { std::printf("00c442f0_TEST FAIL\n"); return 1; }
    std::printf("00c442f0_TEST PASS\n");
    return 0;
}
