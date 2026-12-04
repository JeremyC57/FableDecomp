#include "engine/CImaAdpcmCodec.h"
#include <stdio.h>
#include <string.h>
static int failures;
static void require(bool condition,const char* name) {
    if (!condition) { ++failures; fprintf(stderr,"failed %s\n",name); }
}
typedef int (__fastcall *MonoDecoder)(unsigned char*,unsigned char*,unsigned int,unsigned int,unsigned int,int*,int*);
static int verifyDecoder(MonoDecoder decoder) {
    // Exercised codewords include positive/negative extrema, both nibbles, and
    // a block starting at index 88. Each header carries a nonzero reserved byte.
    unsigned char blocks[16]={0,0,0,0xcd,0x71,0x8f,0xff,0xff,0xf8,0x7f,88,0x72,0x77,0xff,0,0};
    const short expected[]={0,1,12,-18,-22,32760,32767,32767,-28669,-32768};
    short result[16];int left=41,right=57;
    memset(result,0x44,sizeof(result)); require(decoder(blocks,(unsigned char*)result,2,8,5,&left,&right)!=0,"two blocks");
    for (unsigned int i=0;i<10;++i) {
        if (result[i]!=expected[i]) { fprintf(stderr,"sample %u was %d, expected %d\n",i,result[i],expected[i]); ++failures; }
    }
    require(result[10]==0x4444 && left==41 && right==57,"output boundary and ignored index pointers");
    memset(result,0x44,sizeof(result)); require(decoder(blocks,(unsigned char*)result,1,8,4,&left,&right)!=0,"odd nibble count");
    require(result[0]==0 && result[1]==1 && result[2]==12 && result[3]==-18 && result[4]==0x4444,"only three nibbles");
    blocks[10]=89;memset(result,0x44,sizeof(result));require(decoder(blocks,(unsigned char*)result,2,8,1,0,0)==0,"corrupt second block");
    require(result[0]==0 && result[1]==0x4444,"header-only first block and invalid second");
    blocks[2]=255;memset(result,0x44,sizeof(result));require(decoder(blocks,(unsigned char*)result,1,8,5,0,0)==0 && result[0]==0x4444,"corrupt first block");
    require(decoder(0,0,0,8,5,0,0)!=0,"empty stream");
    return failures;
}


static MonoDecoder nativeMono;
CImaAdpcmCodec::CImaAdpcmCodec() { nativeMono=CImaAdpcmCodec::DecodeM16; }
CImaAdpcmCodec::~CImaAdpcmCodec() {}
int main() {
    CImaAdpcmCodec codec;
    verifyDecoder(nativeMono);
    if (failures) return 1;
    puts("00c5f6a0_TEST PASS decoded vectors, clipping, invalid-header stops and bounded destination");
    return 0;
}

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