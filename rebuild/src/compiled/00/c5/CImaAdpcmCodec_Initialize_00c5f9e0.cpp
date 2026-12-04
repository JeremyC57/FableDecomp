// Leaf: ?Initialize@CImaAdpcmCodec@@QAEHPBUima_adpcmwaveformat_tag@@W4CODEC_MODE@@@Z
#include "engine/CImaAdpcmCodec.h"
typedef long           LONG;

BOOL CImaAdpcmCodec::Initialize(LPCIMAADPCMWAVEFORMAT pwfxEncode, CODEC_MODE mode)
{
    static const LPFNIMAADPCMCONVERT apfnConverter[2][2] =
    {
        { DecodeM16, DecodeS16 },
        { EncodeM16, EncodeS16 }
    };

    if (!IsValidImaAdpcmFormat(pwfxEncode))
        return 0;

    m_wfxEncode = *pwfxEncode;
    m_cmCodecMode = mode;

    m_pfnConvert = apfnConverter[mode != CODEC_MODE_DECODE][m_wfxEncode.wfx.nChannels - 1];

    m_nStepIndexL = m_nStepIndexR = 0;

    return 1;
}