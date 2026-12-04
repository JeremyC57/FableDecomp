// Leaf: ?DecodeSample@CImaAdpcmCodec@@CIHHHH@Z
#include "engine/CImaAdpcmCodec.h"
typedef long           LONG;

INT __fastcall CImaAdpcmCodec::DecodeSample(INT nInputSample, INT nPredictedSample, INT nStepSize)
{
    LONG lDifference;
    LONG lNewSample;

    lDifference = nStepSize >> 3;

    if (nInputSample & 4)
        lDifference += nStepSize;

    if (nInputSample & 2)
        lDifference += nStepSize >> 1;

    if (nInputSample & 1)
        lDifference += nStepSize >> 2;

    if (nInputSample & 8)
        lDifference = -lDifference;

    lNewSample = nPredictedSample + lDifference;

    if ((LONG)(short)lNewSample != lNewSample)
    {
        if (lNewSample < -32768)
            lNewSample = -32768;
        else
            lNewSample = 32767;
    }

    return (INT)lNewSample;
}