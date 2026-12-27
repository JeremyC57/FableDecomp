// CSalOutputOpenAL::ReleaseBuffer() -- slot 5: stops and deletes the source, deletes the buffers, frees their names
// Leaf: ?ReleaseBuffer@CSalOutputOpenAL@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C579C0, 297 bytes, thiscall, plain `ret`; slot 5 of vtable 0x012B8ED4 and of the
// Name: descriptive: neither the SDK nor a PDB has the class (engine/CSalOutputOpenAL.h); the method name is that of slot 5 of CSalOutput.
// Naming (kit C_PKTABLES_4): the self was ?ReleaseBuffer@CVtable_012b8ed4@@UAEXXZ.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#define FABLE_RETAIL_CSALOPENAL_SOURCE_STOP
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS
#define FABLE_RETAIL_CSALOPENAL_DELETESOURCES_INLINE
#include "engine/CSalOpenALVoice.h"
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputOpenAL.h"

void CSalOutputOpenAL::ReleaseBuffer()
{
    if (m_sourceCreated) {
        g_OpenAL.SourceStop(m_source);
        g_OpenAL.SourceI(m_source, 0x1009, 0);            // AL_BUFFER
        g_OpenAL.DeleteSources(1, &m_source);
        m_sourceCreated = false;
    }
    if (m_buffersCreated) {
        g_OpenAL.DeleteBuffers(m_bufferCount, m_pBuffers);
        m_buffersCreated = false;
    }
    if (m_pBuffers) {
        operator delete(m_pBuffers);                             // CCodaObjectBase::operator delete
        m_pBuffers = 0;
    }
    m_bufferCount = 0;
}
