// CSalOutputOpenAL::FrameIsReady() -- slot 6: true while not every buffer is queued, else when the source has finished one (AL_BUFFERS_PROCESSED)
// Leaf: ?FrameIsReady@CSalOutputOpenAL@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57AF0, 109 bytes (+ int3 padding), thiscall, plain `ret`; slot 6 of
// Name: descriptive: neither the SDK nor a PDB has the class (engine/CSalOutputOpenAL.h); the method name is that of slot 6 of CSalOutput.
// Naming (kit C_PKTABLES_4): the self was ?IsChunkReady@CVtable_012b8ed4@@UAE_NXZ.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#include "engine/CSalOpenALVoice.h"
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputOpenAL.h"

bool CSalOutputOpenAL::FrameIsReady()
{
    if (m_queuedCount < m_bufferCount)
        return true;
    int processed;
    g_OpenAL.GetSourceI(m_source, 0x1016, &processed);
    return processed > 0;
}
