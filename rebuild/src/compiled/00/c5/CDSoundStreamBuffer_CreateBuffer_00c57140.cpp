// CSalOutputDs::CreateDSBuffer(nChannels, nSamples, b3D) -- create the output's DirectSound secondary buffer: 16-bit 44.1 kHz PCM of nChannels x nSamples
// frames (m_outputBufferSize = channels * samples * 2 bytes, m_outputFrameSize = 256 bytes per channel); a 3D buffer is CTRL3D | LOCHARDWARE over plain PCM,
// otherwise more than two channels use the WAVEFORMATEXTENSIBLE; GETCURRENTPOSITION2 | GLOBALFOCUS always. The new buffer is locked whole, zeroed and
// unlocked, and m_outputOffset cleared. False on any DirectSound failure.
// Leaf: ?CreateDSBuffer@CSalOutputDs@@IAE_NII_N@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57140, 366 bytes, thiscall `ret 0Ch`, /GS cookie frame (0x5c bytes: __security_cookie 0x0139C8A8,
//   __security_check_cookie 0x00BFE9F9 on both exits).
// Name: the SDK's member name with retail's signature. GameCODA SDK 2.10 has the protected ?CreateDSBuffer@CSalOutputDs@@IAE_NAAPAUIDirectSoundBuffer@@HI_N@Z
//   (CodeView: bool CSalOutputDs::(IDirectSoundBuffer*&, int, unsigned, bool); 300 bytes, 90 structural differences against retail: a shape lead only). Retail's
//   fork takes three arguments (`ret 0Ch`; callers CreateBuffer 0x00C57380 with (channels, samples, false) and CSalOutputDsReverb::CreateReverbBuffer 0x00C56D70
//   with (1, samples, true)) and writes m_pDsBuffer itself; the channel count is compared unsigned (`cmp edi,2 ; ja`), so it is unsigned here. One source for
//   the name (the SDK), none for the retail parameter list beyond the bytes. Was ?CreateBuffer@CDSoundStreamBuffer@@QAE_NKK_N@Z (descriptive).
// Model (NFB35 run ds2): engine/CSalOutputDs.h (new; CSalOutput from engine/CSalOutputKS.h with the retail-only slot 4). Retail member order: m_pDsBuffer +4,
//   m_pDs +8, m_outputOffset +0xC, m_outputBufferSize +0x10, m_outputFrameSize +0x14 (the SDK 2.10 CodeView has m_pDsBuffer last).
// Callees: CWaveFormatExtensible::CWaveFormatExtensible 0x00C56EC0 (44100, channels, 16; the landed row's descriptive class name, kept: the SDK object has
//   ??0CSalWaveFormatExtensible@@QAE@KGG@Z, a respell of that row is not part of this run); IDirectSound::CreateSoundBuffer; IDirectSoundBuffer::Lock
//   (DSBLOCK_ENTIREBUFFER) / Unlock; the memset intrinsic.
// Shape: the buffer size is kept in a local (retail stores the register to dwBufferBytes; the memset reloads the member); DSBUFFERDESC is the 0x14-byte layout;
//   the Lock outputs live in their own block: only then does VC7.1 home bytes1 / bytes2 in the dead nChannels / b3D argument slots as retail.
extern "C" void* __cdecl memset(void* dst, int value, unsigned int size);
#pragma intrinsic(memset)
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputDs.h"

#define WAVE_FORMAT_PCM 1
struct CWaveFormatExtensible {                     // mmreg.h WAVEFORMATEXTENSIBLE, flat (landed ctor 0x00C56EC0)
    unsigned short wFormatTag;                     // +0x00 (WAVE_FORMAT_EXTENSIBLE 0xFFFE)
    unsigned short nChannels;                      // +0x02
    unsigned long  nSamplesPerSec;                 // +0x04
    unsigned long  nAvgBytesPerSec;                // +0x08
    unsigned short nBlockAlign;                    // +0x0c
    unsigned short wBitsPerSample;                 // +0x0e
    unsigned short cbSize;                         // +0x10 (22)
    unsigned short wValidBitsPerSample;            // +0x12
    unsigned long  dwChannelMask;                  // +0x14
    GUID           SubFormat;                      // +0x18
    CWaveFormatExtensible(unsigned long rate, unsigned short channels, unsigned short bits);   // 0x00C56EC0
};

bool CSalOutputDs::CreateDSBuffer(unsigned int nChannels, unsigned int nSamples, bool b3D)
{
    unsigned int bufferBytes = nChannels * nSamples * 2;
    m_outputBufferSize = bufferBytes;
    m_outputFrameSize = nChannels * 256;
    CWaveFormatExtensible extensible(44100, (unsigned short)nChannels, 16);

    WAVEFORMATEX format;
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = (unsigned short)nChannels;
    format.nSamplesPerSec = 44100;
    format.wBitsPerSample = 16;
    format.cbSize = 0;
    format.nBlockAlign = format.nChannels * format.wBitsPerSample / 8;
    format.nAvgBytesPerSec = format.nBlockAlign * format.nSamplesPerSec;

    DSBUFFERDESC desc;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS;
    if (b3D) {
        desc.dwFlags |= DSBCAPS_CTRL3D | DSBCAPS_LOCHARDWARE;
        desc.lpwfxFormat = &format;
    } else if (nChannels <= 2) {
        desc.lpwfxFormat = &format;
    } else {
        desc.lpwfxFormat = (WAVEFORMATEX*)&extensible;
    }
    desc.dwBufferBytes = bufferBytes;
    desc.dwReserved = 0;
    if (m_pDs->CreateSoundBuffer(&desc, &m_pDsBuffer, 0) < 0)
        return false;

    {   // clear the new buffer
        void* ptr1;
        DWORD bytes1;
        void* ptr2;
        DWORD bytes2;
        if (m_pDsBuffer->Lock(0, 0, &ptr1, &bytes1, &ptr2, &bytes2, DSBLOCK_ENTIREBUFFER) < 0)
            return false;
        memset(ptr1, 0, m_outputBufferSize);
        if (m_pDsBuffer->Unlock(ptr1, bytes1, ptr2, bytes2) < 0)
            return false;
    }
    m_outputOffset = 0;
    return true;
}
