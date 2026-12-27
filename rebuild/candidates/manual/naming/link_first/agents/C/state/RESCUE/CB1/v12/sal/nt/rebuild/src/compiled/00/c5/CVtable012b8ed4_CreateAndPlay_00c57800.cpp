// CSalOutputOpenAL::CreateBuffer(nChannels, nSamples) -- slot 3: the 16-bit OpenAL format for the channel count, one source and a ring of nSamples / 128 buffers
// Leaf: ?CreateBuffer@CSalOutputOpenAL@@UAE_NII@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57800, 448 bytes = 0x192 of code + `mov edi,edi` pad + 8-entry jump table (one
// Name: descriptive: neither the SDK nor a PDB has the class (engine/CSalOutputOpenAL.h); the method name is that of slot 3 of CSalOutput.
// Naming (kit C_PKTABLES_4): the self was ?CreateAndPlay@CVtable_012b8ed4@@UAE_NKK@Z.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS
#define FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
#include "engine/CSalOpenALVoice.h"
#include "engine/CodaMemory.h"
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputOpenAL.h"

bool CSalOutputOpenAL::CreateBuffer(unsigned int nChannels, unsigned int nSamples)
{
    switch (nChannels) {
    case 1:
        m_format = 0x1101;                          // AL_FORMAT_MONO16
        m_frameBytes = 0x100;
        break;
    case 2:
        m_format = 0x1103;                          // AL_FORMAT_STEREO16
        m_frameBytes = 0x200;
        break;
    case 4:
        m_format = g_OpenAL.GetEnumValue((unsigned char*)"AL_FORMAT_QUAD16");
        m_frameBytes = 0x400;
        break;
    case 6:
        m_format = g_OpenAL.GetEnumValue((unsigned char*)"AL_FORMAT_51CHN16");
        m_frameBytes = 0x600;
        break;
    case 8:
        m_format = g_OpenAL.GetEnumValue((unsigned char*)"AL_FORMAT_71CHN16");
        m_frameBytes = 0x800;
        break;
    default:
        return false;
    }
    if (m_format == 0)
        return false;
    g_OpenAL.GetError();
    g_OpenAL.GenSources(1, &m_source);
    if (g_OpenAL.GetError() != 0)
        return false;
    g_OpenAL.SourceI(m_source, 0x1007, 0);    // AL_LOOPING, AL_FALSE
    m_sourceCreated = true;
    m_bufferCount = nSamples >> 7;
    m_pBuffers = (unsigned int*)CodaMalloc(m_bufferCount * sizeof(unsigned int));
    if (m_pBuffers == 0)
        return false;
    g_OpenAL.GetError();
    g_OpenAL.GenBuffers(m_bufferCount, m_pBuffers);
    if (g_OpenAL.GetError() != 0) {
        CodaFree(m_pBuffers);
        m_pBuffers = 0;
        return false;
    }
    m_queuedCount = 0;
    m_writeIndex = 0;
    m_readIndex = 0;
    m_buffersCreated = true;
    return true;
}
