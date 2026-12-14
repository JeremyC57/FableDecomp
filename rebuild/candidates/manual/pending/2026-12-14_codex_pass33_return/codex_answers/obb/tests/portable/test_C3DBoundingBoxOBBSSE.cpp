// The eight corners are visited in the same order as the four-diagonal kernel.
// Equality and unordered input must return the bit pattern of the later operand.
#include <stdio.h>
#include <string.h>
#include "engine/C3DBoundingBoxOBBSSE.h"
#include "fable_test_mode.h"
struct FourFloats { float X, Y, Z, W; };

static float value(unsigned int raw) {
    float result;
    memcpy(&result, &raw, sizeof(result));
    return result;
}
static void reference(float c, const FourFloats* d, float FourFloats::*lane, float& lo, float& hi) {
    float corners[8];
    for (int i=0; i<4; ++i) {
        corners[2*i] = c + d[i].*lane;
        corners[2*i+1] = c - d[i].*lane;
    }
    lo=hi=corners[0];
    for (int i=1; i<8; ++i) {
        if (!(lo < corners[i])) lo=corners[i];
        if (!(hi > corners[i])) hi=corners[i];
    }
}
int main() {
    const unsigned int inputs[]={0,0x80000000,0x3f000000,0xbfc00000,0x3f800001,0x4b000000,0x00000001,0x7fc02567};
    float FourFloats::*lane[]={&FourFloats::X,&FourFloats::Y,&FourFloats::Z,&FourFloats::W};
    unsigned int seed=17;
    int errors=0;
    for (int k=0; k<4096; ++k) {
        FABLE_TEST_ALIGN16 FourFloats center, diag[4], min_coord, max_coord;
        FourFloats refLow, refHigh;
        for (int j=0; j<4; ++j) {
            center.*lane[j]=value(inputs[(k+j)%8]);
            for (int i=0; i<4; ++i) {
                seed=1664525u*seed+1013904223u;
                diag[i].*lane[j]=value(inputs[seed>>29]);
            }
            reference(center.*lane[j],diag,lane[j],refLow.*lane[j],refHigh.*lane[j]);
        }
        FourFloats* directions=diag;
        GF_SSE_BOX_INITIALISE_FROM_OBB(center,directions,min_coord,max_coord);
        errors += memcmp(&min_coord,&refLow,sizeof(min_coord))!=0 || memcmp(&max_coord,&refHigh,sizeof(max_coord))!=0;
#ifdef FABLE_TEST_DUAL
        FourFloats twinLow,twinHigh;
        fable_portable::BoxExtentsFromOBB(center,directions,twinLow,twinHigh);
        errors += memcmp(&min_coord,&twinLow,sizeof(min_coord))!=0 || memcmp(&max_coord,&twinHigh,sizeof(max_coord))!=0;
#endif
    }
    printf("test_C3DBoundingBoxOBBSSE %s %s (4096 vectors, %d errors)\n",kFableTestMode,errors?"FAIL":"PASS",errors);
    return errors!=0;
}
