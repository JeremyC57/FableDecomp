#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CAmbientEvent.h"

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
static PKCDeferredBank base;
static CAmbientBankLayer layer;
static CPKVoiceParams* target;
static bool alt,range;
static int calls;
inline CPKVoiceParams& PKCDeferredBank::ApplyTo(CPKVoiceParams& p,bool a,bool r) {
    check(this==&base && a==alt && r==range && &p==target && calls==0);
    ++calls;
    p.EmitterId^=123;
    return p;
}
inline CPKVoiceParams& PKCFlagPatch::ApplyTo(CPKVoiceParams& p) const {
    check(this==&layer.Patch && &p==target && calls==1);
    ++calls;
    ++p.EmitterId;
    return p;
}
int main(){
    require(&PKCDeferredBank::ApplyTo);
    require(&PKCFlagPatch::ApplyTo);
    layer.Parent=&base;
    Image<CPKVoiceParams> image;
    for(unsigned i=0;i<65536;++i){
        target=image.reset();
        target->EmitterId=i;
        calls=0; alt=(i&1)!=0; range=(i&2)!=0;
        check(&layer.ApplyTo(*target,alt,range)==target);
        check(calls==2 && target->EmitterId==1+(i^123));
    }
    if(errors) {printf("%u errors\n",errors);return 1;}
    puts("00c2c7b0_TEST PASS 65536 paths");
    return 0;
}
