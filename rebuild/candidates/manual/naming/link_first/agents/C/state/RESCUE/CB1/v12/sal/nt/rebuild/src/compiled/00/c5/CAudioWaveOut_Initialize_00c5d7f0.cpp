// CSalOutputMM::CreateBuffer(nChannels, nSamples) -- slot 3: opens the wave device at 44100 Hz and queues nSamples / 128 silent blocks
// Leaf: ?CreateBuffer@CSalOutputMM@@UAE_NII@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D7F0, length 590 bytes (ret 8, /GS cookie 0x0139C8A8 / check 0x00BFE9F9).
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputMM.obj): the class whose table 0x012B8FCC holds this function in slot 3.
// Naming (kit C_PKTABLES_4): the self was ?Initialize@CAudioWaveOut@@QAE_NKK@Z.
extern "C" void* __cdecl memset(void* dest, int value, unsigned int bytes);
#pragma intrinsic(memset)
struct HWAVEOUT__;struct wavehdr_tag;
struct WAVEFORMATEX_18 {
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned long  nSamplesPerSec;
    unsigned long  nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
    unsigned char  extra[2];                    // GS: a byte array in the frame object
};
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutOpen(HWAVEOUT__** device, unsigned int id, const WAVEFORMATEX_18* format, unsigned long callback, unsigned long instance, unsigned long flags);   // IAT 0x014404B8
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutPrepareHeader(HWAVEOUT__* device, wavehdr_tag* header, unsigned int size);   // IAT 0x01440484
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutWrite(HWAVEOUT__* device, wavehdr_tag* header, unsigned int size);           // IAT 0x01440488
#include "engine/CodaMemory.h"
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTMM_WAVEHDR
#define FABLE_RETAIL_CSALOUTPUTMM_WAVECALLBACK
#include "rebuild_abi.h"
#include "engine/CSalOutputMM.h"

bool CSalOutputMM::CreateBuffer(unsigned int nChannels, unsigned int nSamples)
{
    m_nFrames = nSamples >> 7;
    WAVEFORMATEX_18 format;
    format.wFormatTag = 1;
    const unsigned long& count = nChannels;
    format.nChannels = (unsigned short)count;
    format.nSamplesPerSec = 44100;
    format.wBitsPerSample = 16;
    format.cbSize = 0;
    format.nBlockAlign = (unsigned short)((format.nChannels * format.wBitsPerSample) / 8);
    format.nAvgBytesPerSec = format.nSamplesPerSec * format.nBlockAlign;
    if (count > 2 || waveOutOpen(0, (unsigned int)-1, &format, 0, 0, 9) != 0)
        return false;
    if (waveOutOpen(&m_hWaveOut, (unsigned int)-1, &format, (unsigned long)WaveCallback, (unsigned long)this, 0x30000) != 0)
        return false;
    m_nFrameCount = m_nFrames;
    m_nFrameIndex = 0;
    unsigned long blockSize = count << 8;                            // bytes per buffer: 256 samples of 16-bit stereo/mono
    m_pBuffer = (char*)CodaMalloc(m_nFrames * blockSize);
    if (m_pBuffer == 0) {
        m_hWaveOut = 0;
        return false;
    }
    memset(m_pBuffer, 0, m_nFrames * blockSize);
    m_pWaveHeaderTable = (wavehdr_tag*)CodaMalloc(m_nFrames * sizeof(wavehdr_tag));
    if (m_pWaveHeaderTable == 0) {
        m_hWaveOut = 0;
        CodaFree(m_pBuffer);
        m_pBuffer = 0;
        return false;
    }
    unsigned long i = 0;
    if (i < m_nFrames) {
        do {
            m_pWaveHeaderTable[i].lpData = m_pBuffer + i * blockSize;
            m_pWaveHeaderTable[i].dwBufferLength = blockSize;
            m_pWaveHeaderTable[i].dwBytesRecorded = 0;
            m_pWaveHeaderTable[i].dwUser = i;
            m_pWaveHeaderTable[i].dwFlags = 0;
            m_pWaveHeaderTable[i].dwLoops = 0;
            m_pWaveHeaderTable[i].lpNext = 0;
            m_pWaveHeaderTable[i].reserved = 0;
            if (waveOutPrepareHeader(m_hWaveOut, &m_pWaveHeaderTable[i], sizeof(wavehdr_tag)) != 0) {
                m_hWaveOut = 0;
                CodaFree(m_pBuffer);
                m_pBuffer = 0;
                CodaFree(m_pWaveHeaderTable);
                m_pWaveHeaderTable = 0;
                return false;
            }
            if (waveOutWrite(m_hWaveOut, &m_pWaveHeaderTable[i], sizeof(wavehdr_tag)) != 0) {
                m_hWaveOut = 0;
                CodaFree(m_pBuffer);
                m_pBuffer = 0;
                CodaFree(m_pWaveHeaderTable);
                m_pWaveHeaderTable = 0;
                return false;
            }
            ++i;
        } while (i < m_nFrames);
    }
    return true;
}