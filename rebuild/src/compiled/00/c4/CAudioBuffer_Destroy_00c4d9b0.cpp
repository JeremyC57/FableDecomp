// CSalOpenALBuffer::Release() -- drop the buffer's reference on the OpenAL library, then delete the one or two AL buffers it created (with the context suspended) and mark the object dead
// Leaf: ?Release@CSalOpenALBuffer@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4D9B0.
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ?Destroy@CAudioBuffer@@QAEXXZ.
// Name: SDK 2.10 CODAApi.lib SalOpenALBuffer.obj, ?Release@CSalOpenALBuffer@@QAEXXZ; the class and its members come from engine/CSalOpenALBuffer.h (m_uiBuffer, m_ffStatus, m_pDesc).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#include "engine/CSalOpenALVoice.h"

#include "engine/CSalOpenALBuffer.h"

void CSalOpenALBuffer::Release()
{
    g_OpenAL.UnloadDLL();
    g_OpenAL.GetError();
    if (m_ffStatus & 1) {
        bool wasSuspended = g_OpenAL.IsSuspended();
        g_OpenAL.Suspend();
        g_OpenAL.DeleteBuffers(1, &m_uiBuffer[0]);
        if (!wasSuspended)
            g_OpenAL.Resume();
        g_OpenAL.GetError();
    }
    if (m_ffStatus & 2) {
        bool wasSuspended = g_OpenAL.IsSuspended();
        g_OpenAL.Suspend();
        g_OpenAL.DeleteBuffers(1, &m_uiBuffer[1]);
        if (!wasSuspended)
            g_OpenAL.Resume();
        g_OpenAL.GetError();
    }
    m_uiBuffer[1] = 0xC0DAF00D;
    m_uiBuffer[0] = 0xC0DAF00D;
    m_ffStatus = 0;
    m_pDesc = 0;
}
