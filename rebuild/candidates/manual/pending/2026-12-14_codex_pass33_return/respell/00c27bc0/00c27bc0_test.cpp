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

static unsigned short stored;
static unsigned readCount;
static const CSoundPlayParameters* target;
inline unsigned short CSoundPlayParameters::GetGainSendFaders() const {
    ++readCount;
    check(target==this);
    return stored;
}
int main(){
    require(&CSoundPlayParameters::GetGainSendFaders);
    Image<CSoundPlayParameterOverride> image;
    CSoundPlayParameterOverride* p=image.reset();
    target=&p->Params;
    for(unsigned m=0;m<65536;++m){
        p->WhichGainSendFaders=(unsigned short)m;
        stored=(unsigned short)(m*40503U+71U);
        unsigned short base=(unsigned short)(m*229U+41U);
        unsigned expect=0;
        for(unsigned bit=1;bit<65536;bit<<=1)
            if((bit&m)||(bit&stored)||(bit&base))expect+=bit;
        check(p->GetGainSendFaders(base)==expect && p->WhichGainSendFaders==m);
    }
    check(readCount==65536);

    if(errors){printf("%u errors\n",errors);return 1;}
    puts("00c27bc0_TEST PASS");
    return 0;
}
