// Leaf: ?IsValidImaAdpcmFormat@CImaAdpcmCodec@@SIHPBUima_adpcmwaveformat_tag@@@Z
#include "engine/CImaAdpcmCodec.h"
typedef long           LONG;

BOOL __fastcall CImaAdpcmCodec::IsValidImaAdpcmFormat(LPCIMAADPCMWAVEFORMAT pwfx)
{
    if (0x69 != pwfx->wfx.wFormatTag)
        return 0;
    if (sizeof(*pwfx) - sizeof(pwfx->wfx) != pwfx->wfx.cbSize)
        return 0;
    if ((pwfx->wfx.nChannels < 1) || (pwfx->wfx.nChannels > 2))
        return 0;
    if (4 != pwfx->wfx.wBitsPerSample)
        return 0;
    if (CalculateEncodeAlignment(pwfx->wfx.nChannels, pwfx->wSamplesPerBlock) != pwfx->wfx.nBlockAlign)
        return 0;
    return 1;
}