// CSalOutputMM::FrameLock() -- slot 7: the memory of the next block
// Leaf: ?FrameLock@CSalOutputMM@@UAEPAXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D6A0, 13 bytes (+ int3 padding), thiscall, plain `ret`; slot 7 of the
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputMM.obj): the class whose table 0x012B8FCC holds this function in slot 7.
// Naming (kit C_SALTABS_1): the self was ?LockChunk@CAudioWaveOut@@UAEPAXXZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTMM_WAVEHDR
#include "rebuild_abi.h"
#include "engine/CSalOutputMM.h"

void* CSalOutputMM::FrameLock()
{
    return m_pWaveHeaderTable[m_nFrameIndex].lpData;
}
