// CSalOutputMM::ReleaseBuffer() -- slot 5: resets the device, gives its blocks back, closes it, frees the block headers and the samples
// Leaf: ?ReleaseBuffer@CSalOutputMM@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D610, length 121 bytes (+ int3 padding). Catalogued as
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputMM.obj): the class whose table 0x012B8FCC holds this function in slot 5.
// Naming (kit C_PKTABLES_4): the self was ?Close@CWaveOutDevice@@UAEXXZ.
struct HWAVEOUT__;struct wavehdr_tag;
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutReset(HWAVEOUT__* device);
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutUnprepareHeader(HWAVEOUT__* device, wavehdr_tag* header, unsigned int size);
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutClose(HWAVEOUT__* device);
#include "engine/CodaMemory.h"
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTMM_WAVEHDR
#include "rebuild_abi.h"
#include "engine/CSalOutputMM.h"

void CSalOutputMM::ReleaseBuffer()
{
    if (m_hWaveOut != 0) {
        waveOutReset(m_hWaveOut);
        for (unsigned int i = 0; i < m_nFrames; ++i)
            waveOutUnprepareHeader(m_hWaveOut, &m_pWaveHeaderTable[i], sizeof(wavehdr_tag));
        waveOutClose(m_hWaveOut);
        m_hWaveOut = 0;
        m_nFrames = 0;
    }
    if (m_pWaveHeaderTable != 0) {
        CodaFree(m_pWaveHeaderTable);
        m_pWaveHeaderTable = 0;
    }
    if (m_pBuffer != 0) {
        CodaFree(m_pBuffer);
        m_pBuffer = 0;
    }
}
