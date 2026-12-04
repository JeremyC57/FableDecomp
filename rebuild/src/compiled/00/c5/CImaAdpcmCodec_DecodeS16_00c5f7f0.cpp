// Leaf: ?DecodeS16@CImaAdpcmCodec@@CIHPAE0IIIPAH1@Z
#include "engine/CImaAdpcmCodec.h"
typedef long           LONG;
typedef short          SHORT;
typedef SHORT*         LPSHORT;
typedef DWORD*         LPDWORD;
#define NUMELMS(a) (sizeof(a) / sizeof((a)[0]))
#define min(a, b) (((a) < (b)) ? (a) : (b))
#define MAKELONG(a, b) ((LONG)(((WORD)((DWORD)(a) & 0xffff)) | ((DWORD)((WORD)((DWORD)(b) & 0xffff))) << 16))
#define LOWORD(l) ((WORD)(l))
#define HIWORD(l) ((WORD)(((DWORD)(l) >> 16) & 0xFFFF))
#define LOBYTE(w) ((BYTE)(w))
#define FALSE 0
#define TRUE 1

inline INT __fastcall CImaAdpcmCodec::NextStepIndex(INT nEncodedSample, INT nStepIndex)
{
    nStepIndex += m_asNextStep[nEncodedSample];

    if (nStepIndex < 0)
        nStepIndex = 0;
    else if (nStepIndex >= NUMELMS(m_asStep))
        nStepIndex = NUMELMS(m_asStep) - 1;

    return nStepIndex;
}

inline BOOL __fastcall CImaAdpcmCodec::ValidStepIndex(INT nStepIndex)
{
    return (nStepIndex >= 0) && (nStepIndex < NUMELMS(m_asStep));
}

BOOL __fastcall CImaAdpcmCodec::DecodeS16(LPBYTE pbSrc, LPBYTE pbDst, UINT cBlocks, UINT nBlockAlignment, UINT cSamplesPerBlock, LPINT pnStepIndexL, LPINT pnStepIndexR)
{
    LPBYTE pbBlock;
    UINT   cSamples;
    UINT   cSubSamples;
    INT    nEncSampleL;
    INT    nPredSampleL;
    INT    nStepIndexL;
    INT    nEncSampleR;
    INT    nPredSampleR;
    INT    nStepIndexR;
    DWORD  dwHeader;
    DWORD  dwLeft;
    DWORD  dwRight;
    UINT   i;

    BOOL fSuccess = TRUE;

    while (cBlocks--)
    {
        pbBlock = pbSrc;
        cSamples = cSamplesPerBlock - 1;

        dwHeader = *(LPDWORD)pbBlock;
        pbBlock += sizeof(DWORD);

        nPredSampleL = (INT)(SHORT)LOWORD(dwHeader);
        nStepIndexL = (INT)(BYTE)HIWORD(dwHeader);

        if (!ValidStepIndex(nStepIndexL))
        {
            fSuccess = FALSE;
            break;
        }

        dwHeader = *(LPDWORD)pbBlock;
        pbBlock += sizeof(DWORD);

        nPredSampleR = (INT)(SHORT)LOWORD(dwHeader);
        nStepIndexR = (INT)(BYTE)HIWORD(dwHeader);

        if (!ValidStepIndex(nStepIndexR))
        {
            fSuccess = FALSE;
            break;
        }

        *(LPDWORD)pbDst = MAKELONG(nPredSampleL, nPredSampleR);
        pbDst += sizeof(DWORD);

        while (cSamples)
        {
            dwLeft = *(LPDWORD)pbBlock;
            pbBlock += sizeof(DWORD);

            dwRight = *(LPDWORD)pbBlock;
            pbBlock += sizeof(DWORD);

            cSubSamples = min(cSamples, 8);

            for (i = 0; i < cSubSamples; i++)
            {
                nEncSampleL = (dwLeft & 0x0F);
                nPredSampleL = DecodeSample(nEncSampleL, nPredSampleL, m_asStep[nStepIndexL]);
                nStepIndexL = NextStepIndex(nEncSampleL, nStepIndexL);

                nEncSampleR = (dwRight & 0x0F);
                nPredSampleR = DecodeSample(nEncSampleR, nPredSampleR, m_asStep[nStepIndexR]);
                nStepIndexR = NextStepIndex(nEncSampleR, nStepIndexR);

                *(LPDWORD)pbDst = MAKELONG(nPredSampleL, nPredSampleR);
                pbDst += sizeof(DWORD);

                dwLeft >>= 4;
                dwRight >>= 4;
            }

            cSamples -= cSubSamples;
        }

        pbSrc += nBlockAlignment;
    }

    return fSuccess;
}