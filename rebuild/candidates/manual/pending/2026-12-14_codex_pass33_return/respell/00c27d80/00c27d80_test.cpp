#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

#include <stdio.h>
#include <string.h>
static unsigned errors;
static void check(bool ok){if(!ok) ++errors;}
template<class T> void require(T t){check(t!=0);}
template<class T> union Image {
    double align;
    unsigned char raw[sizeof(T)];
    T* reset() {memset(raw,0,sizeof(raw));return reinterpret_cast<T*>(raw);}
};
static CSoundPlayParameterOverride* target;
static unsigned prior,stored,calls,readCalls,merged,wanted;
inline unsigned short CSoundPlayParameters::GetPitchSendFaders() const {
    ++readCalls;
    check(this==&target->Params);
    return (unsigned short)stored;
}
inline void CSoundPlayParameterOverride::SetPitchSendFaders(unsigned short mask,unsigned short value){
    ++calls;
    check(this==target && target->WhichPitchSendFaders==prior);
    check(readCalls==calls && mask==merged && value==wanted);
}
int main(){
    require(&CSoundPlayParameters::GetPitchSendFaders);
    require(&CSoundPlayParameterOverride::SetPitchSendFaders);
    Image<CSoundPlayParameterOverride> image;
    for(unsigned n=0;n<65536;++n) {
        unsigned short input=(unsigned short)(n*3871U+193U);
        prior=(n*17431U+5U)&65535;
        stored=(n*9277U+177U)&255;
        merged=prior|n;
        wanted=0;
        for(unsigned bit=1;bit<65536;bit*=2)
            if(((prior & stored) & bit) || ((merged & input) & bit)) wanted|=bit;
        target=image.reset();
        target->WhichPitchSendFaders=(unsigned short)prior;
        target->MergePitchSendFaders((unsigned short)n,input);
        check(calls==n+1 && readCalls==calls);
    }
    if(errors) {printf("%u errors\n",errors);return 1;}
    puts("00c27d80_TEST PASS 65536 paths");
    return 0;
}
