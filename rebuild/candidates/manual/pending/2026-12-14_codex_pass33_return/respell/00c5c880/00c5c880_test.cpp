#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALSWBUFFER_INLINE_DTOR
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW2D_INITPLAY
#define FABLE_RETAIL_CSALSW2D_CREATE
#define FABLE_RETAIL_CSALSW2D_INITPARAMS
#define FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALSW2D_REVERBMIX
#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
struct ReverbTest;
#define private private: friend struct ::ReverbTest; private
#include "engine/CSalSw2DVoice.h"
#undef private
#include "engine/CSalOpenALReverb.h"
#include "engine/CSalPlatform.h"


#include <stdio.h>
#include <string.h>
CSalPlatform* g_pSal;
static unsigned plain,fade,channels;
static unsigned short oldGain,nextGain;
static short source[6*128];
static int errors;
static CSalBaseReverb* mixer;
static void check(bool value){if(!value)++errors;}
template<class T> static void require(T m){check(m!=0);}
inline void CSalBaseReverb::MixSourceDiscreteMultichannel(const short* samples,unsigned count, unsigned short gain){
    ++plain;
    check(this==mixer && samples==source && gain==oldGain && count==channels);
}
inline void CSalBaseReverb::MixSourceDiscreteMultichannelFade(const short* samples,unsigned count, unsigned short gain,short step){
    ++fade;
    check(this==mixer && samples==source && gain==oldGain && count==channels);
    int expected=((int)nextGain-(int)oldGain)/128;
    check(step==expected);
}
struct ReverbTest {
    static void run(CSalSw2DVoice* v,bool change,bool present){
        plain=fade=0;
        v->m_gainEnvironment=oldGain;
        v->m_gainEnvironmentNew=nextGain;
        v->m_bUpdateEnvironmentGain=change;
        v->ProcessReverbMixMultichannel(source,channels);
        check(plain==unsigned(present && !change) && fade==unsigned(present && change));
        check(v->m_bUpdateEnvironmentGain==(!present && change));
        check(v->m_gainEnvironment==((present && change)?nextGain:oldGain));
    }
};
int main(){
    require(&CSalBaseReverb::MixSourceDiscreteMultichannel); require(&CSalBaseReverb::MixSourceDiscreteMultichannelFade);
    double raw[(sizeof(CSalSw2DVoice)+7)/8]={0};
    double platform[(sizeof(CSalPlatform)+7)/8]={0};
    double storage[(sizeof(CSalBaseReverb)+7)/8]={0};
    g_pSal=(CSalPlatform*)platform;
    for(unsigned i=0;i<8192;++i){
        bool present=true;
        mixer=present?(CSalBaseReverb*)storage:0;
        memcpy((char*)platform+0x17c,&mixer,sizeof(mixer));
        check(g_pSal->GetReverb()==mixer);
        channels=1+i%6;
        oldGain=(unsigned short)(i*21373U);
        nextGain=(unsigned short)(i*3907U+19663U);
        ReverbTest::run((CSalSw2DVoice*)raw,(i&1)!=0,present);
    }
    if(errors){printf("%d errors\n",errors);return 1;}
    puts("00c5c880_TEST PASS 8192 voice states");
    return 0;
}
