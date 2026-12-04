// Leaf: ?FrameUnlock@CSalOutputKS@@UAEXPAX@Z
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#define FABLE_RETAIL_CSALOUTPUTKS_WRITE_DATA
#include "engine/CSalOutputKS.h"

void CSalOutputKS::FrameUnlock(void*)
{
    KsPacketHeader* packet=&m_pPacketHeaderTable[m_nFrameIndex];
    m_pin.WriteData(&packet->header,&packet->signal);
    m_mutexFrameCount.Enter();
    ++m_nFrameCount;
    m_mutexFrameCount.Leave();
    if (++m_nFrameIndex==m_nFrames) m_nFrameIndex=0;
}