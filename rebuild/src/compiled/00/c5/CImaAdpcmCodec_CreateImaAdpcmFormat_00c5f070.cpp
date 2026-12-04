// Leaf: ?CreateImaAdpcmFormat@CImaAdpcmCodec@@SIXGKGPAUima_adpcmwaveformat_tag@@@Z
#include "engine/CImaAdpcmCodec.h"
typedef long           LONG;

void __fastcall CImaAdpcmCodec::CreateImaAdpcmFormat(WORD nChannels, DWORD nSamplesPerSec, WORD nSamplesPerBlock, LPIMAADPCMWAVEFORMAT pwfx)
{
    pwfx->wfx.wFormatTag = 0x69;                            // WAVE_FORMAT_XBOX_ADPCM
    pwfx->wfx.nChannels = nChannels;
    pwfx->wfx.nSamplesPerSec = nSamplesPerSec;
    pwfx->wfx.nBlockAlign = CalculateEncodeAlignment(nChannels, nSamplesPerBlock);
    pwfx->wfx.nAvgBytesPerSec = pwfx->wfx.nBlockAlign * nSamplesPerSec / nSamplesPerBlock;
    pwfx->wfx.wBitsPerSample = 4;                           // IMAADPCM_BITS_PER_SAMPLE
    pwfx->wfx.cbSize = sizeof(*pwfx) - sizeof(pwfx->wfx);
    pwfx->wSamplesPerBlock = nSamplesPerBlock;
}