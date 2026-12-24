// CCodaSource::AllocateVoice() -- get a voice for the buffer, or for the buffer that the queue plays; returns the error or 0
// Leaf: ?AllocateVoice@CCodaSource@@AAEHXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43DE0, 55 bytes, thiscall, plain `ret`. Only caller: Play 0x00C43FD0.
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj has ?AllocateVoice@CCodaSource@@AAEPAVCSalVoice@@XZ, private (one source, descriptive_names line). The native fork
//   returns the error and stores the voice itself, as its two other forms do (0x00C43B30 and slot 8).
// Virtual call: slot 8, AllocateVoice(const CSalBuffer*, CSalVoice**).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"

int CCodaSource::AllocateVoice()
{
    CSalBuffer* pBuffer = m_pBuffer;
    if (!pBuffer)
        pBuffer = m_Queue.IsCreated() ? m_Queue.GetPlayBuffer() : 0;
    return AllocateVoice(pBuffer, &m_pVoice);
}
