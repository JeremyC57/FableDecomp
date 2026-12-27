// CSalOutputOpenAL::QueueFrame() -- fills the next buffer of the ring with the frame (44100 Hz) and queues it on the source
// Leaf: ?QueueFrame@CSalOutputOpenAL@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57B60, length 292 bytes (+ int3 padding); thiscall, plain `ret`.
// Name: descriptive, by what it does; called by FrameUnlock 0x00C57D80 only.
// Naming (kit C_PKTABLES_4): the self was ?QueueChunk@CVtable_012b8ed4@@QAEXXZ.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31
#include "engine/CSalOpenALVoice.h"
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputOpenAL.h"

void CSalOutputOpenAL::QueueFrame()
{
    g_OpenAL.GetError();
    g_OpenAL.BufferData(m_pBuffers[m_writeIndex], m_format, m_frame, m_frameBytes, 44100);
    g_OpenAL.SourceQueueBuffers(m_source, 1, &m_pBuffers[m_writeIndex]);
    if (++m_writeIndex == m_bufferCount)
        m_writeIndex = 0;
    ++m_queuedCount;
}
