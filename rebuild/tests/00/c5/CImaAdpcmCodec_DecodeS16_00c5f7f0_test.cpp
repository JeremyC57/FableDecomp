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
void CImaAdpcmCodec::Reset() {

    unsigned char in[16]={100,0,0,0,200,0,0,0,0x11,0,0,0,0x99,0,0,0};
    short out[8];memset(out,0x55,sizeof(out));CHECK(DecodeS16(in,(LPBYTE)out,1,16,3,0,0));
    CHECK(out[0]==100 && out[1]==200 && out[2]==101 && out[3]==199 && out[4]==102 && out[5]==198 && out[6]==0x5555);
    in[6]=89;memset(out,0x55,sizeof(out)); CHECK(!DecodeS16(in,(LPBYTE)out,1,16,3,0,0));CHECK(out[0]==0x5555);

}
int main() { CImaAdpcmCodec c; c.Reset(); if (failures) return 1; puts("00c5f7f0_TEST PASS SDK codec behavior"); return 0; }
