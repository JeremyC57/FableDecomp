// CVtable_012b8ed4::QueueChunk() -- clear the OpenAL error state, upload the written chunk (+4, +0x610 bytes, format +0x60C, 44100 Hz) into the next ring buffer, queue that buffer on the voice's source, then advance the ring's write index (wrap at the buffer count) and count the buffer as queued
// Leaf: ?QueueChunk@CVtable_012b8ed4@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57B60, length 292 bytes (+ int3 padding); thiscall, plain `ret`.
// Caller: CVtable_012b8ed4::UnlockChunk 0x00C57D80 (landed; it unqueues the processed buffers, calls this row, then
//   restarts the source), which binds this address as the placeholder `QueueChunk_00c57b60`.
// Callees (all header inlines of the platform object ?g_OpenAL@@3VCSalOpenAL@@A 0x0143BDB0, expanded in line; engine/CSalOpenAL.h,
//   B's header, reached through engine/CSalOpenALVoice.h, RN-NFB30-1): CSalOpenAL::GetError (+0xE0 = 0x0143BE90, "alGetError"
//   0x012B87E8), CSalOpenAL::BufferData (+0x38 = 0x0143BDE8, "alBufferData" 0x012B87D8), CSalOpenAL::SourceQueueBuffers (+0x8C =
//   0x0143BE3C, "alSourceQueueBuffers" 0x012B8E94); each resolved on first use through ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z
//   0x00C4D740 when m_bRouter (+0x104) is set, else GetProcAddress (IAT 0x0143FE44) on m_hModule (+4). The row-local stand-in
//   platform binder CAudioContext / g_AudioContext is gone (NFB34 run q2; it bound 0x00C4D740 as ?GetProcAddress@CAudioContext).
//   Macro path: B's existing opt-ins only (QUEUE_CORE_PASS31 + QUEUE_API_PASS31 give the inline SourceQueueBuffers and its slot);
//   no header change. The buffer-name fields went from unsigned long to unsigned int to match the header members (same bytes).
// Identity (descriptive; GameCODA / libpk have no PDB or RTTI): the OpenAL streaming buffer of vtable 0x012B8ED4 (class
//   name of the landed ctor 0x00C57780, IsChunkReady 0x00C57AF0, UnlockChunk 0x00C57D80). It is the queue half of the
//   landed UnqueueBuffer 0x00C57C90 (read index +0x624 there, write index +0x620 here). The layout: chunk bytes +4..+0x604
//   (0x600 = the largest chunk size CreateAndPlay 0x00C57800 stores), buffer names +0x604, source +0x608, AL format
//   +0x60C (0x1101 / 0x1103 from CreateAndPlay), chunk size +0x610, buffer count +0x618, queued count +0x61C.
// Shape: the twin of UnqueueBuffer -- the call arguments of each inline resolver are loaded before its lazy test.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31
#include "engine/CSalOpenALVoice.h"

// The OpenAL streaming buffer (vtable 0x012B8ED4; slot names from the landed rows of this class).
class CVtable_012b8ed4 {
public:
    virtual void v00();
    virtual bool Initialize(const void* device, void* window, bool multithreaded);   // slot 1: 0x00C57460
    virtual void v02();
    virtual unsigned char CreateAndPlay(unsigned long a, unsigned long b);           // slot 3: 0x00C57800
    virtual bool Create(unsigned long a);                                            // slot 4: 0x00C572C0
    virtual void v05();
    virtual bool IsChunkReady();                                                     // slot 6: 0x00C57AF0
    virtual void v07();
    virtual void UnlockChunk(void* chunk);                                           // slot 8: 0x00C57D80
    unsigned char  m_chunk[0x600];                  // +0x004 the chunk being written
    unsigned int*  m_pBuffers;                      // +0x604 AL buffer names of the streaming ring
    unsigned int   m_source;                        // +0x608 OpenAL source name
    long           m_format;                        // +0x60c AL format (AL_FORMAT_MONO16 / STEREO16)
    long           m_chunkSize;                     // +0x610 chunk size in bytes
    bool           m_614;                           // +0x614
    bool           m_615;                           // +0x615
    unsigned char  _pad616[2];
    unsigned long  m_bufferCount;                   // +0x618
    unsigned long  m_queuedCount;                   // +0x61c
    unsigned long  m_writeIndex;                    // +0x620 next ring buffer to fill
    unsigned long  m_readIndex;                     // +0x624 oldest queued buffer
    void QueueChunk();
};

void CVtable_012b8ed4::QueueChunk()
{
    g_OpenAL.GetError();
    g_OpenAL.BufferData(m_pBuffers[m_writeIndex], m_format, m_chunk, m_chunkSize, 44100);
    g_OpenAL.SourceQueueBuffers(m_source, 1, &m_pBuffers[m_writeIndex]);
    if (++m_writeIndex == m_bufferCount)
        m_writeIndex = 0;
    ++m_queuedCount;
}