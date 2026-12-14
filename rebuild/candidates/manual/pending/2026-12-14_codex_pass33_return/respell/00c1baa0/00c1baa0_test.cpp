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
int main(){
    Image<CSoundPlayParameters> image;
    unsigned char expected[sizeof(CSoundPlayParameters)];
    for(unsigned n=0;n<65536;++n) {
        CSoundPlayParameters* value=image.reset();
        memset(image.raw,0xa5,sizeof image.raw);
        unsigned short input=(unsigned short)n;
        memcpy(image.raw+6,&input,2);
        memcpy(expected,image.raw,sizeof expected);
        check(value->GetGainSendFaders()==input);
        check(memcmp(image.raw,expected,sizeof expected)==0);
    }
    if(errors) {printf("%u errors\n",errors);return 1;}
    puts("00c1baa0_TEST PASS 65536 paths");
    return 0;
}
