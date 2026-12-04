// Leaf: ?EncodeSample@CImaAdpcmCodec@@CIHHPAHH@Z
#include "engine/CImaAdpcmCodec.h"
typedef long           LONG;

INT __fastcall CImaAdpcmCodec::EncodeSample(INT nInputSample, LPINT pnPredictedSample, INT nStepSize)
{
    INT  nPredictedSample;
    LONG lDifference;
    INT  nEncodedSample;

    nPredictedSample = *pnPredictedSample;

    lDifference = nInputSample - nPredictedSample;
    nEncodedSample = 0;

    if (lDifference < 0)
    {
        nEncodedSample = 8;
        lDifference = -lDifference;
    }

    if (lDifference >= nStepSize)
    {
        nEncodedSample |= 4;
        lDifference -= nStepSize;
    }

    nStepSize >>= 1;

    if (lDifference >= nStepSize)
    {
        nEncodedSample |= 2;
        lDifference -= nStepSize;
    }

    nStepSize >>= 1;

    if (lDifference >= nStepSize)
    {
        nEncodedSample |= 1;
        lDifference -= nStepSize;
    }

    if (nEncodedSample & 8)
        nPredictedSample = nInputSample + lDifference - (nStepSize >> 1);
    else
        nPredictedSample = nInputSample - lDifference + (nStepSize >> 1);

    if (nPredictedSample > 32767)
        nPredictedSample = 32767;
    else if (nPredictedSample < -32768)
        nPredictedSample = -32768;

    *pnPredictedSample = nPredictedSample;

    return nEncodedSample;
}