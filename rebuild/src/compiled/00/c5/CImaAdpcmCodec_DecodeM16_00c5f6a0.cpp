// Leaf: ?DecodeM16@CImaAdpcmCodec@@CIHPAE0IIIPAH1@Z
#include "engine/CImaAdpcmCodec.h"

inline INT __fastcall CImaAdpcmCodec::NextStepIndex(INT nEncodedSample, INT nStepIndex)
{
    nStepIndex += m_asNextStep[nEncodedSample];

    if (nStepIndex < 0)
        nStepIndex = 0;
    else if (nStepIndex >= (sizeof(m_asStep) / sizeof(m_asStep[0])))
        nStepIndex = (sizeof(m_asStep) / sizeof(m_asStep[0])) - 1;

    return nStepIndex;
}

inline BOOL __fastcall CImaAdpcmCodec::ValidStepIndex(INT nStepIndex)
{
    return (nStepIndex >= 0) && (nStepIndex < (sizeof(m_asStep) / sizeof(m_asStep[0])));
}

BOOL __fastcall CImaAdpcmCodec::DecodeM16(LPBYTE pbSrc, LPBYTE pbDst, UINT cBlocks, UINT nBlockAlignment, UINT cSamplesPerBlock, LPINT pnStepIndexL, LPINT pnStepIndexR)
{
    BOOL   fSuccess = 1;
    LPBYTE pbBlock;
    UINT   cSamples;
    BYTE   bSample;
    INT    nStepSize;
    INT    nEncSample;
    INT    nPredSample;
    INT    nStepIndex;
    DWORD  dwHeader;

    while (cBlocks--)
    {
        pbBlock = pbSrc;
        cSamples = cSamplesPerBlock - 1;

        dwHeader = *(DWORD*)pbBlock;
        pbBlock += sizeof(DWORD);
        nPredSample = (short)dwHeader;
        nStepIndex = (BYTE)(dwHeader >> 16);

        if (!ValidStepIndex(nStepIndex))
        {
            fSuccess = 0;
            break;
        }


        *(short*)pbDst = (short)nPredSample;
        pbDst += sizeof(short);

        while (cSamples)
        {
            bSample = *pbBlock++;

            nEncSample = (bSample & (BYTE)0x0F);
            nPredSample = DecodeSample(nEncSample, nPredSample, m_asStep[nStepIndex]);
            nStepIndex = NextStepIndex(nEncSample, nStepIndex);

            *(short*)pbDst = (short)nPredSample;
            pbDst += sizeof(short);

            cSamples--;

            if (cSamples)
            {
                nEncSample = (bSample >> 4);
                nPredSample = DecodeSample(nEncSample, nPredSample, m_asStep[nStepIndex]);
                nStepIndex = NextStepIndex(nEncSample, nStepIndex);

                *(short*)pbDst = (short)nPredSample;
                pbDst += sizeof(short);

                cSamples--;
            }
        }

        pbSrc += nBlockAlignment;
    }

    return fSuccess;
}