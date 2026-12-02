#define FABLE_RETAIL_CSALSWFILTER_VOICE_PORT30
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwFilter.h"
#include "engine/CodaCaps.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
_CCAPS g_SalCaps;
struct FilterState {float current[3], target[3],band,low; unsigned int ramp;};
static int near(float a,float b){return fabs(double(a)-b)<.01;}
static short rounded(float value)
{
    float x=value-.5f;
    int i=(int)floor(x);
    if(x-i>.5f || (x-i==.5f && (i&1))) ++i;
    if(i<0) ++i;
    return (short)(i>32767?32767:i< -32768?-32768:i);
}
int main()
{
    if(sizeof(CSalSwFilter)!=sizeof(FilterState))return 1;
    int cases=0;
    g_SalCaps.SWMixer.nFrameStepSamples=8;
    for(int flags=0;flags<8;++flags) for(int ramp=0;ramp<8;++ramp)
    for(int n=0;n<=12;++n) for(int wave=0;wave<3;++wave){
        FilterState expected={{.25f,.5f,1.0f},{.25f,.5f,1.0f},4,-6,ramp};
        if(flags&1)expected.target[0]=.5f;
        if(flags&2)expected.target[1]=.25f;
        if(flags&4)expected.target[2]=-.5f;
        CSalSwFilter filter; memcpy(&filter,&expected,sizeof(filter));
        short values[16],want[16]; unsigned first=0;
        for(int j=0;j<16;++j) values[j]=want[j]=(short)((wave==0?97:wave==1?32000:-31000)*(j%2?1:-1));
        const bool changes=(flags&7)!=0;
        if(changes) {
            first=8-ramp;
            if(first>(unsigned)n)first=n;
            for(unsigned j=0;j<first;++j) {
                float t=float(expected.ramp+j)/8, left=1.0f-t;
                float f=left*expected.current[0]+t*expected.target[0];
                float damping=left*expected.current[1]+t*expected.target[1];
                float gain=left*expected.current[2]+t*expected.target[2];
                float input=want[j];
                float high=(input-expected.low)-damping*expected.band;
                expected.band=high*f+expected.band;
                expected.low=expected.band*f+expected.low;
                want[j]=rounded(gain*high*damping+input);
            }
            expected.ramp+=first;
            if(expected.ramp==8){memcpy(expected.current,expected.target,12);expected.ramp=0;}
        }
        for(unsigned i=first;i<(unsigned)n;++i) {
            float in=want[i];
            float high=in-expected.low-expected.current[1]*expected.band;
            expected.band+=high*expected.current[0];
            expected.low+=expected.band*expected.current[0];
            want[i]=rounded(in+expected.current[2]*expected.current[1]*high);
        }
        filter.ProcessEQ(values,n);
        FilterState result;memcpy(&result,&filter,sizeof(result));
        if(memcmp(values,want,sizeof(values)) ||
           memcmp(result.current,expected.current,24) || result.ramp!=expected.ramp ||
           !near(result.low,expected.low) || !near(result.band,expected.band)) return 2;
        ++cases;
    }
    printf("00c6b9d0_TEST PASS %d scenarios\n",cases);
    return 0;
}
