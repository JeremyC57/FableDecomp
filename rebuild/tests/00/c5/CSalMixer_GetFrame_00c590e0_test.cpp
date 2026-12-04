#include <stdio.h>
#include <string.h>
#include <limits.h>

struct MixerState {
    void** table;
    int* channels[6];
    unsigned shift;
    unsigned outputs;
    int buffer[772];
};
#ifdef _MSC_VER
extern "C" void __fastcall run_get_frame(MixerState*,void*,short*,unsigned);
#pragma comment(linker,"/alternatename:@run_get_frame@16=?GetFrame@CSalMixer@@UAEXPAFI@Z")
#else
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
static void run_get_frame(MixerState* state,void*,short* samples,unsigned index) {
    reinterpret_cast<CSalMixer*>(state)->CSalMixer::GetFrame(samples,index);
}
#endif
static int sample(unsigned i,unsigned c) {
    static const int edges[]={INT_MIN,-65537,-65536,-32769,-32768,-32767,-1,0,1,32766,32767,32768,65535,65536,INT_MAX};
    return edges[(i+c*3)%(sizeof(edges)/sizeof(edges[0]))];
}
static short clipped(int value,unsigned shift) {
    // x86 SAR rounds negative magnitudes down. The independent oracle uses
    // division, including the full 32-bit negative range.
    unsigned bits=shift&31;
    unsigned mag=value<0 ? -(unsigned)value : (unsigned)value;
    unsigned div=1u<<bits;
    int result=value<0 ? (mag==0x80000000u && !bits ? INT_MIN : -(int)(mag/div+(mag%div!=0))) : (int)(mag/div);
    if(result>32767)return 32767;if(result< -32768)return -32768;return (short)result;
}
int main() {
    MixerState state;int sources[6][128];short storage[128*6+4];unsigned cases=0;
    memset(&state,0,sizeof state);
    for(unsigned c=0;c<6;++c) {state.channels[c]=sources[c];for(unsigned i=0;i<128;++i)sources[c][i]=sample(i,c);}
    for(unsigned channels=1;channels<=6;++channels) for(unsigned which=0;which<channels;++which)
      for(unsigned si=0;si<72;++si) {
        static const unsigned high[]={95,127,128,255,256,0x7fffffffu,0x80000000u,0xffffffffu};
        unsigned shift=si<64 ? si : high[si-64];
        state.outputs=channels;state.shift=shift;
        for(unsigned i=0;i<sizeof(storage)/sizeof(storage[0]);++i)storage[i]=(short)0xa529;
        run_get_frame(&state,0,storage+2+which,which);
        for(unsigned i=0;i<sizeof(storage)/sizeof(storage[0]);++i) {
            short want=(short)0xa529;
            if(i>=2+which && i<2+128*channels && (i-2)%channels==which)want=clipped(sample((i-2)/channels,which),shift);
            if(storage[i]!=want)return 1;
        }
        ++cases;
      }
    printf("00c590e0_TEST PASS (%u channel and shift cases)\n",cases);return 0;
}
