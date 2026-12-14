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

float g_defaultRangeMin=1.0f,g_defaultRangeMax=30.0f;
static CSoundPlayParameters* receiver;
static unsigned stage;
static void observe(CSoundPlayParameters* p,unsigned next,float x,float expected){
    check(p==receiver && stage+1==next && x==expected);
    stage=next;
}
inline void CSoundPlayParameters::SetGain(float f){
    observe(this,1,f,1.0f);
    check(((unsigned char*)this)[2]==0);
}
inline void CSoundPlayParameters::SetPitch(float f){observe(this,2,f,1.0f);}
inline void CSoundPlayParameters::SetPitchVar(float f){observe(this,3,f,0);}
inline void CSoundPlayParameters::SetMinDist(float f){observe(this,4,f,g_defaultRangeMin);}
inline void CSoundPlayParameters::SetMaxDist(float f){observe(this,5,f,g_defaultRangeMax);}
inline void CSoundPlayParameters::SetProbability(float f){observe(this,6,f,1);}
int main(){
    require(&CSoundPlayParameters::SetGain); require(&CSoundPlayParameters::SetPitch);
    require(&CSoundPlayParameters::SetPitchVar); require(&CSoundPlayParameters::SetMinDist);
    require(&CSoundPlayParameters::SetMaxDist); require(&CSoundPlayParameters::SetProbability);
    Image<CSoundPlayParameters> image;
    for(unsigned i=0;i<4096;++i) {
        stage=0;
        receiver=image.reset();
        memset(receiver,i&255,sizeof(*receiver));
        g_defaultRangeMin=i*0.25f; g_defaultRangeMax=30.0f+i;
        receiver->Initialise();
        check(stage==6 && image.raw[2]==1 && image.raw[3]==0);
        for(unsigned j=4;j<14;++j){
            unsigned want=(j==8 || j==9) ? (i&255) : j==10?1:0;
            check(image.raw[j]==want);
        }
    }

    if(errors){printf("%u errors\n",errors);return 1;}
    puts("00c1bc90_TEST PASS");
    return 0;
}
