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
static PKCDeferredBank bank;
static bool alternate;
static int calls;
static CPKVoiceParams* voice;
inline CPKVoiceParams& PKCFlagPatch::ApplyTo(CPKVoiceParams& p) const {
    check(&p==voice && p.Unrecovered48==-1 && p.Unrecovered4c==-2);
    check(this==(!calls?&bank.BasePatch:alternate?&bank.AlternatePatch:&bank.NormalPatch));
    ++calls;
    return p;
}
int main(){
    require(&PKCFlagPatch::ApplyTo);
    Image<CPKVoiceParams> image;
    for(int n=0;n<65536;++n){
        voice=image.reset();
        voice->Unrecovered48=-1; voice->Unrecovered4c=-2;
        calls=0;
        alternate=(n&1)!=0;
        bool range=(n&2)!=0;
        bank.RangeStart=99-n;
        bank.RangeEnd=n+11;
        check(&bank.ApplyTo(*voice,alternate,range)==voice && calls==2);
        check(voice->Unrecovered48==(range?bank.RangeStart:-1));
        check(voice->Unrecovered4c==(range?bank.RangeEnd:-2));
    }
    if(errors) {printf("%u errors\n",errors);return 1;}
    puts("00c14a80_TEST PASS 65536 paths");
    return 0;
}
