#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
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
static CPKVoiceParams* target;
static PKCFlagPatch patch;
static unsigned calls;
inline void CSoundPlayParameterOverride::MergeGainSendFaders(unsigned short mask,unsigned short value){
    check(this==&target->Overrides && calls++==0);
    check(mask==patch.GainMask && value==patch.GainValue);
}
inline void CSoundPlayParameterOverride::MergePitchSendFaders(unsigned short mask,unsigned short value){
    check(this==&target->Overrides && calls++==1);
    check(mask==patch.PitchMask && value==patch.PitchValue);
}
int main(){
    require(&CSoundPlayParameterOverride::MergeGainSendFaders);
    require(&CSoundPlayParameterOverride::MergePitchSendFaders);
    Image<CPKVoiceParams> image;
    for(unsigned i=0;i<65536;++i) {
        target=image.reset();calls=0;
        patch.GainMask=(unsigned short)i;
        patch.PitchMask=(unsigned short)~i;
        patch.GainValue=(unsigned short)(i*279+17);
        patch.PitchValue=(unsigned short)(i*759+5);
        check(&patch.ApplyTo(*target)==target && calls==2);
    }
    if(errors) {printf("%u errors\n",errors);return 1;}
    puts("00c2c670_TEST PASS 65536 paths");
    return 0;
}
