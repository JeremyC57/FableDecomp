// CSalOutputMM::FrameUnlock(frame) -- slot 8: plays the block, counts it under the mutex, goes on to the next
// Leaf: ?FrameUnlock@CSalOutputMM@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D6B0, length 80 bytes.
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputMM.obj): the class whose table 0x012B8FCC holds this function in slot 8.
// Naming (kit C_PKTABLES_4): the self was ?WriteWaveBuffer@CAudioWaveOut@@QAEXJ@Z.
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutWrite(struct HWAVEOUT__*, struct wavehdr_tag*, unsigned int);   // IAT 0x01440488
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#define FABLE_RETAIL_CSALOUTPUTMM_WAVEHDR
#include "rebuild_abi.h"
#include "engine/CSalOutputMM.h"

void CSalOutputMM::FrameUnlock(void*)
{
    waveOutWrite(m_hWaveOut, &m_pWaveHeaderTable[m_nFrameIndex], sizeof(wavehdr_tag));
    m_mutexFrameCount.Enter();
    ++m_nFrameCount;
    m_mutexFrameCount.Leave();
    ++m_nFrameIndex;
    if (m_nFrameIndex == m_nFrames)
        m_nFrameIndex = 0;
}
