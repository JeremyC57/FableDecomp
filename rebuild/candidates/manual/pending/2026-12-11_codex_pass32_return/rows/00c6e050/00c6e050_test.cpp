#ifdef TEST_REAL_FILTERS
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#endif
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS
#include "engine/CSalRenderPan.h"
#include "engine/CSalPlatform.h"
#else
#include "00c6e050.cpp"
#endif
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static unsigned long platformStorage[sizeof(CSalPlatform)/4];
CSalPlatform* g_pSal=reinterpret_cast<CSalPlatform*>(platformStorage);
static unsigned long rendererStorage[sizeof(CSalRenderPan)/4];
static unsigned updates;
static bool selected;
template<class T> static T& field(unsigned offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(rendererStorage)+offset);
}
#ifndef TEST_REAL_FILTERS
void CSalRenderPan::UpdateFilters(bool xfade) { ++updates; selected=xfade; }
#endif

int main() {
    static const float angles[]={-720,-315,-270,-180,-135,-90,-45,0,20,45,90,135,180,270,315,720};
    static const float levels[]={0.0f,0.25f,0.75f,1.0f};
    unsigned total=0;
    CSalRenderPan* renderer=reinterpret_cast<CSalRenderPan*>(rendererStorage);
    for(unsigned channels=1;channels<=8;++channels)
        for(unsigned a=0;a<sizeof(angles)/sizeof(*angles);++a)
            for(unsigned level=0;level<4;++level)
                for(unsigned pattern=0;pattern<16;++pattern) {
                    const bool xfade=(pattern&1)!=0;
                    const bool refresh=(pattern&2)!=0;
                    const bool sameGain=(pattern&4)!=0;
                    const bool changePan=(pattern&8)!=0;
                    const unsigned active=channels>=4?4:2;
                    double radians=static_cast<double>(angles[a])*0.017453292519943295;
                    double right=0.5+sin(radians)*0.5;
                    double front=0.5+cos(radians)*0.5;
                    double expected[]={1-right,right,0,0};
                    if(active==4) {
                        expected[2]=(1.0-right)*(1.0-front);
                        expected[3]=right*(1.0-front);
                        expected[0]*=front;
                        expected[1]*=front;
                    }
                    memset(rendererStorage,0,sizeof(rendererStorage));
                    memset(rendererStorage+0x28/4,0x5a,0x30);
                    field<ParamsPan*>(0x58)=&field<ParamsPan>(0x28);
                    field<ParamsPan*>(0x5c)=&field<ParamsPan>(0x40);
                    platformStorage[0x1bc/4]=channels;
                    field<float>(0x20)=sameGain?levels[level]:-0.25f;
                    for(unsigned i=0;i<6;++i)
                        field<float>(0x60+4*i)=i>=active?-9.0f:changePan?-3.0f:static_cast<float>(expected[i]);
                    updates=0;selected=!xfade;
#ifdef TEST_REAL_FILTERS
                    InitializeCriticalSection(&field<CRITICAL_SECTION>(8));
#endif
                    renderer->CSalRenderPan::SetPosition(angles[a],-11.0f,17.5f,levels[level],0,xfade,refresh);
#ifdef TEST_REAL_FILTERS
                    DeleteCriticalSection(&field<CRITICAL_SECTION>(8));
                    updates=field<ParamsPan>(xfade?0x40:0x28).pan[0].gain!=0x5a5a ||
                            field<ParamsPan>(xfade?0x40:0x28).pan[1].gain!=0x5a5a;
                    if(updates) selected=field<bool>(0x24);
#endif
                    assert(updates<=1 && field<float>(0x20)==levels[level]);
                    if (refresh || !sameGain || changePan) assert(updates==1);
                    if (angles[a]==0 && sameGain && !refresh && !changePan) assert(updates==0);
                    if (updates) assert(selected==xfade);
                    for(unsigned j=0;j<6;++j) {
                        if(j<active) assert(fabs(field<float>(0x60+4*j)-expected[j])<0.000002);
                        else assert(field<float>(0x60+4*j)==-9.0f);
#ifdef TEST_REAL_FILTERS
                        const FilterPan* output=&field<ParamsPan>(xfade?0x40:0x28).pan[j];
                        assert(field<ParamsPan>(xfade?0x28:0x40).pan[j].gain==0x5a5a);
                        if(j<active && updates) {
                            double ideal=expected[j]*levels[level]*32767;
                            assert(fabs(output->gain-ideal)<=1 && output->gainDelta==(output->gain>>7));
                        } else assert(output->gain==0x5a5a && output->gainDelta==0x5a5a);
#endif
                    }
                    ++total;
                }
    printf("%u cases\n",total);
    puts("00c6e050_TEST PASS");
    return 0;
}
