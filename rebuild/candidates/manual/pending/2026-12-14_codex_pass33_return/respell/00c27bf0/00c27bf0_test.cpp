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
static unsigned calls,mask,input;
inline void CSoundPlayParameters::SetPitchSendFaders(unsigned short value) {
    ++calls;
    check(this==&target->Params && value==input);
    check(target->WhichPitchSendFaders==mask);
}
int main(){
    require(&CSoundPlayParameters::SetPitchSendFaders);
    Image<CSoundPlayParameterOverride> image;
    for(mask=0;mask<65536;++mask) {
        input=(mask*40503U+17U)&65535;
        target=image.reset();
        target->SetPitchSendFaders((unsigned short)mask,(unsigned short)input);
        check(calls==mask+1 && target->WhichParams==0);
        check(target->WhichGainSendFaders==0);
    }
    if(errors) {printf("%u errors\n",errors);return 1;}
    puts("00c27bf0_TEST PASS 65536 paths");
    return 0;
}
