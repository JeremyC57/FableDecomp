// CSalOutputMM::WaveCallback(...) -- the callback of waveOutOpen: a block is played (WOM_DONE), so one frame fewer is queued
// Leaf: ?WaveCallback@CSalOutputMM@@CGXPAUHWAVEOUT__@@IKKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5D720, 45 bytes, `__stdcall`, `ret 14h`. Callees: EnterCriticalSection / LeaveCriticalSection (IAT 0x0143FE0C /
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputMM.obj); CreateBuffer 0x00C5D7F0 gives its address to waveOutOpen.
// Naming (kit C_PKTABLES_4): the self was ?WaveOutProc@@YGXPAXIKKK@Z.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#define FABLE_RETAIL_CSALOUTPUTMM_WAVECALLBACK
#include "rebuild_abi.h"
#include "engine/CSalOutputMM.h"

void __stdcall CSalOutputMM::WaveCallback(HWAVEOUT__*, unsigned int msg, unsigned long instance, unsigned long, unsigned long)
{
    if (msg == 0x3BD) {   // WOM_DONE
        CSalOutputMM* output = (CSalOutputMM*)instance;
        output->m_mutexFrameCount.Enter();
        --output->m_nFrameCount;
        output->m_mutexFrameCount.Leave();
    }
}
