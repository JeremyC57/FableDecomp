// CSalOutputOpenAL::UnqueueFrame() -- takes the oldest finished buffer of the ring off the source
// Leaf: ?UnqueueFrame@CSalOutputOpenAL@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57C90, length 193 bytes (+ int3 padding); `ret`, returns nothing.
// Name: descriptive, by what it does; called by FrameUnlock 0x00C57D80 only.
// Naming (kit C_PKTABLES_4): the self was ?UnqueueBuffer@COpenALVoice@@QAEXXZ.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#include "engine/CSalOpenALVoice.h"
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputOpenAL.h"

void CSalOutputOpenAL::UnqueueFrame()
{
    g_OpenAL.GetError();
    g_OpenAL.SourceUnqueueBuffers(m_source, 1, &m_pBuffers[m_readIndex]);
    if (++m_readIndex == m_bufferCount)
        m_readIndex = 0;
    --m_queuedCount;
}
