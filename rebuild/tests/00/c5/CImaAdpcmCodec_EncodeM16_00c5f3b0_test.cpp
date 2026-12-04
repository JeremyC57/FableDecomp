#include "engine/CImaAdpcmCodec.h"
#include <stdio.h>
#include <string.h>
static int failures;
#define CHECK(x) do { if (!(x)) { printf("line %d failed\n", __LINE__); ++failures; } } while (0)
CImaAdpcmCodec::CImaAdpcmCodec() {}
CImaAdpcmCodec::~CImaAdpcmCodec() {}
#include "engine/CImaAdpcmCodec.h"

const short CImaAdpcmCodec::m_asNextStep[16] = { -1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8 };
const short CImaAdpcmCodec::m_asStep[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118,
    130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060,
    1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484,
    7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767 };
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
void CImaAdpcmCodec::Reset() {

    short in[5]={100,101,102,103,104}; unsigned char out[20];memset(out,0xcd,sizeof(out));int li=0,ri=44;
    CHECK(EncodeM16((LPBYTE)in,out,1,12,5,&li,&ri));CHECK(out[0]==100 && out[1]==0 && out[2]==0 && out[3]==0);
    CHECK(out[4]==0x11 && out[5]==0x11 && out[6]==0xcd && li==0 && ri==44);
    memset(out,0xcd,sizeof(out)); CHECK(EncodeM16((LPBYTE)in,out,1,12,4,&li,&ri));CHECK(out[5]==1);

}
int main() { CImaAdpcmCodec c; c.Reset(); if (failures) return 1; puts("00c5f3b0_TEST PASS SDK codec behavior"); return 0; }
