// Leaf: ?EncodeS16@CImaAdpcmCodec@@CIHPAE0IIIPAH1@Z
#include "engine/CImaAdpcmCodec.h"
typedef long           LONG;
typedef short          SHORT;
typedef SHORT*         LPSHORT;
typedef DWORD*         LPDWORD;
typedef LONG*          LPLONG;
#define NUMELMS(a) (sizeof(a) / sizeof((a)[0]))
#define min(a, b) (((a) < (b)) ? (a) : (b))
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

BOOL __fastcall CImaAdpcmCodec::EncodeS16(LPBYTE pbSrc, LPBYTE pbDst, UINT cBlocks, UINT nBlockAlignment, UINT cSamplesPerBlock, LPINT pnStepIndexL, LPINT pnStepIndexR)
{
    LPBYTE pbBlock;
    UINT   cSamples;
    UINT   cSubSamples;
    INT    nSample;
    INT    nEncSample;
    INT    nPredSampleL;
    INT    nPredSampleR;
    INT    nStepIndexL;
    INT    nStepIndexR;
    DWORD  dwLeft;
    DWORD  dwRight;
    UINT   i;

    nStepIndexL = *pnStepIndexL;
    nStepIndexR = *pnStepIndexR;

    while (cBlocks--)
    {
        pbBlock = pbDst;
        cSamples = cSamplesPerBlock - 1;

        nPredSampleL = *(LPSHORT)pbSrc;
        pbSrc += sizeof(SHORT);

        *(LPLONG)pbBlock = MAKELONG(nPredSampleL, nStepIndexL);
        pbBlock += sizeof(LONG);

        nPredSampleR = *(LPSHORT)pbSrc;
        pbSrc += sizeof(SHORT);

        *(LPLONG)pbBlock = MAKELONG(nPredSampleR, nStepIndexR);
        pbBlock += sizeof(LONG);

        while (cSamples)
        {
            dwLeft = 0;
            dwRight = 0;

            cSubSamples = min(cSamples, 8);

            for (i = 0; i < cSubSamples; i++)
            {
                nSample = *(LPSHORT)pbSrc;
                pbSrc += sizeof(SHORT);

                nEncSample = EncodeSample(nSample, &nPredSampleL, m_asStep[nStepIndexL]);
                nStepIndexL = NextStepIndex(nEncSample, nStepIndexL);
                dwLeft |= (DWORD)nEncSample << (4 * i);

                nSample = *(LPSHORT)pbSrc;
                pbSrc += sizeof(SHORT);

                nEncSample = EncodeSample(nSample, &nPredSampleR, m_asStep[nStepIndexR]);
                nStepIndexR = NextStepIndex(nEncSample, nStepIndexR);
                dwRight |= (DWORD)nEncSample << (4 * i);
            }

            *(LPDWORD)pbBlock = dwLeft;
            pbBlock += sizeof(DWORD);

            *(LPDWORD)pbBlock = dwRight;
            pbBlock += sizeof(DWORD);

            cSamples -= cSubSamples;
        }

        pbDst += nBlockAlignment;
    }

    *pnStepIndexL = nStepIndexL;
    *pnStepIndexR = nStepIndexR;

    return 1;
}