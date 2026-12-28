// CSalOutputKS::ReleaseBuffer() -- pause and stop the pin, end the notify thread, close the handles, give the buffers back
// Leaf: ?ReleaseBuffer@CSalOutputKS@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5EAD0, 241 bytes.
// Name: symbol of the GameCODA 2.10 SDK (CODAApi.lib, SalOutputKS.obj); no PDB covers this library. The SDK body has the same 241 bytes with relocations masked; slot 5 of the class table 0x012B914C (one slot later than in the SDK: Fable.exe has CreateReverbBuffer before it).
// Callees: CSalKsPin::SetProperty 0x00C5E050, CodaFree 0x00C3C370; SetEvent, WaitForSingleObject, CloseHandle.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23   // the slot order of Fable.exe
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALOUTPUTKS_RELEASEBUFFER
#define FABLE_RETAIL_CSALFILE_CREATE   // CSalFile::IsOpen
#define FABLE_RETAIL_CSAL_KS_PIN_PASS22_PROPERTIES
#include "engine/CSalOutputKS.h"
#include "engine/CodaMemory.h"

void CSalOutputKS::ReleaseBuffer()
{
    if (m_pin.IsOpen()) {
        m_pin.SetConnectionState(KSSTATE_PAUSE);
        m_pin.SetConnectionState(KSSTATE_STOP);
        m_eventTerminate.Set();
        m_threadNotify.Wait(0xFFFFFFFF);
        m_threadNotify.Close();
        m_eventTerminate.Close();
        m_pin.Close();
    }
    m_nFrameCount = 0;
    if (m_pEventTable) {
        for (unsigned int i = 0; i < m_nFrames; ++i)
            CloseHandle(m_pEventTable[i]);
        CodaFree(m_pEventTable);
        m_pEventTable = 0;
    }
    if (m_pPacketHeaderTable) {
        CodaFree(m_pPacketHeaderTable);
        m_pPacketHeaderTable = 0;
    }
    if (m_pBuffer) {
        CodaFree(m_pBuffer);
        m_pBuffer = 0;
    }
}
