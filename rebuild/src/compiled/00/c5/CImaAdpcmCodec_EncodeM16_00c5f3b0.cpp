// Leaf: ?EncodeM16@CImaAdpcmCodec@@CIHPAE0IIIPAH1@Z
#include "engine/CImaAdpcmCodec.h"
typedef long           LONG;
typedef short          SHORT;
typedef SHORT*         LPSHORT;
typedef LONG*          LPLONG;
#define NUMELMS(a) (sizeof(a) / sizeof((a)[0]))
#define MAKELONG(a, b) ((LONG)(((WORD)((DWORD)(a) & 0xffff)) | ((DWORD)((WORD)((DWORD)(b) & 0xffff))) << 16))

inline INT __fastcall CImaAdpcmCodec::NextStepIndex(INT nEncodedSample, INT nStepIndex)
{
    nStepIndex += m_asNextStep[nEncodedSample];

    if (nStepIndex < 0)
        nStepIndex = 0;
    else if (nStepIndex >= NUMELMS(m_asStep))
        nStepIndex = NUMELMS(m_asStep) - 1;

    return nStepIndex;
}

BOOL __fastcall CImaAdpcmCodec::EncodeM16(LPBYTE pbSrc, LPBYTE pbDst, UINT cBlocks, UINT nBlockAlignment, UINT cSamplesPerBlock, LPINT pnStepIndexL, LPINT pnStepIndexR)
{
    LPBYTE pbBlock;
    UINT   cSamples;
    INT    nSample;
    INT    nEncSample1;
    INT    nEncSample2;
    INT    nPredSample;
    INT    nStepIndex;

    nStepIndex = *pnStepIndexL;

    while (cBlocks--)
    {
        pbBlock = pbDst;
        cSamples = cSamplesPerBlock - 1;

        nPredSample = *(LPSHORT)pbSrc;
        pbSrc += sizeof(SHORT);

        *(LPLONG)pbBlock = MAKELONG(nPredSample, nStepIndex);
        pbBlock += sizeof(LONG);

        while (cSamples)
        {
            nSample = *(LPSHORT)pbSrc;
            pbSrc += sizeof(SHORT);
            cSamples--;

            nEncSample1 = EncodeSample(nSample, &nPredSample, m_asStep[nStepIndex]);
            nStepIndex = NextStepIndex(nEncSample1, nStepIndex);

            if (cSamples)
            {
                nSample = *(LPSHORT)pbSrc;
                pbSrc += sizeof(SHORT);
                cSamples--;

                nEncSample2 = EncodeSample(nSample, &nPredSample, m_asStep[nStepIndex]);
                nStepIndex = NextStepIndex(nEncSample2, nStepIndex);
            }
            else
            {
                nEncSample2 = 0;
            }

            *pbBlock++ = (BYTE)(nEncSample1 | (nEncSample2 << 4));
        }

        pbDst += nBlockAlignment;
    }

    *pnStepIndexL = nStepIndex;

    return 1;
}