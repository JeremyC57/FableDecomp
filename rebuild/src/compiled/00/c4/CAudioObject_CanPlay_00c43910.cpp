// CCodaSource::CanPlay() -- whether the source has a voice or could get one for its buffer, or for the buffer that its queue plays
// Leaf: ?CanPlay@CCodaSource@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43910, 110 bytes, thiscall, plain `ret`, returns bool. Only caller: 0x00C35DBD (no row yet).
// Name: the class is CCodaSource (Is3D in slot 1, m_pVoice +0x50, m_Queue +0x54, m_pBuffer +0x78, and the records of g_SalCaps as in 0x00C418C0 and
//   0x00C448A0). GameCODA SDK 2.10 has no such function, so the function name is descriptive (descriptive_names line).
// Callee: CCodaSource::CanAcquireVoice 0x00C43390. Data: g_SalCaps 0x0139C988.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODASOURCE_CANPLAY
#include "engine/CCodaSource.h"
#include "engine/CodaCaps.h"

bool CCodaSource::CanPlay()
{
    if (m_pVoice)
        return true;
    CSalBuffer* pBuffer = m_pBuffer;
    if (!pBuffer)
        pBuffer = m_Queue.IsCreated() ? m_Queue.GetPlayBuffer() : 0;
    return CanAcquireVoice(pBuffer, g_SalCaps.ffSystem, Is3D() ? g_SalCaps.HW3DVoice : g_SalCaps.HW2DVoice, Is3D() ? g_SalCaps.SW3DVoice : g_SalCaps.SW2DVoice);
}
