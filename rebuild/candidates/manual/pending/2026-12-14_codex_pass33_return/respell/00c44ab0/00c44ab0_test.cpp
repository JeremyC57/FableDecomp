#define FABLE_RETAIL_AMBIENT_GAIN_PASS33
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
#include "libpk/CAudioParamBlock.h"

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

inline CSoundPlayParameters::CSoundPlayParameters(){memset(this,0,sizeof(*this));}
inline CSoundPlayParameterOverride::CSoundPlayParameterOverride()
    :WhichParams(0),WhichGainSendFaders(0),WhichPitchSendFaders(0){}
inline CSoundPosition::CSoundPosition():Relative(true){}

static CAmbientEmitter* emitter;
static CAudioParamBlock* block;
static unsigned steps;
static unsigned short mask;
static float volume, output;
inline CPKVoiceParams& CAmbientDef::ApplyTo(CPKVoiceParams& p,bool alternate,bool range){
    check(this==emitter->Definition && !alternate && !range && steps==0);
    check(p.Gain==1 && p.Pitch==1 && p.Overrides.WhichGainSendFaders==0);
    p.Overrides.WhichGainSendFaders=mask;
    steps=1;
    return p;
}
inline float CAmbientEmitter::GetVolume() const{
    check(this==emitter && (steps&1)!=0);
    steps|=2;
    return volume;
}
inline unsigned short CSoundPlayParameterOverride::GetGainSendFaders(unsigned short base) const {
    check(base==0 && WhichGainSendFaders==mask && (steps&1)!=0);
    steps|=4;
    return mask;
}
inline float CAudioParamBlock::GetGain(float value,unsigned short flags) const {
    check(this==block && value==volume && flags==mask && steps==7);
    steps=8;
    return output;
}
int main(){
    require(&CAmbientDef::ApplyTo); require(&CAmbientEmitter::GetVolume);
    require(&CSoundPlayParameterOverride::GetGainSendFaders); require(&CAudioParamBlock::GetGain);
    CPKVoiceParams initial;
    Image<CAmbientEmitter> e; Image<CAudioParamBlock> b; Image<CAmbientZone> zone;
    Image<CAmbientScene> scene; Image<CGridCursorWorld> world;
    CGridListenerLink link;
    CGridListenerHolder holder;
    CAmbientDef def;
    emitter=e.reset(); block=b.reset();
    emitter->Definition=&def;
    emitter->Zone=zone.reset(); emitter->Zone->Scene=scene.reset();
    emitter->Zone->Scene->Grid.World=world.reset();
    emitter->Zone->Scene->Grid.World->Link=&link;
    link.Holder=&holder; holder.GainBlock=block;
    for(unsigned n=0;n<65536;++n){
        steps=0;
        mask=(unsigned short)n;
        volume=((int)n-800)*0.125f;
        output=volume*0.25f+3.5f;
        check(emitter->GetAdjustedVolume()==output && steps==8);
    }

    if(errors){printf("%u errors\n",errors);return 1;}
    puts("00c44ab0_TEST PASS");
    return 0;
}
