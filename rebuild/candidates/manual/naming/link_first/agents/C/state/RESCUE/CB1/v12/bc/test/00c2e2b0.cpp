#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "libpk/CBankProcessor.h"

// Names and signatures from the 00C3B160 and 00C3AB50 owners.
struct CIndexMap_00c3b160 { void* Get(unsigned long index); };
struct CIndexMap_00c3ab50 { void Add(CLoadLog*,void*,unsigned long); };

extern const float Scale_01230a5c, AngleScale_0129f780;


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

static unsigned seen;
static double values[14];
static const CSoundPlayParameters* current;
inline CSoundPlayParameters::CSoundPlayParameters(){
    current=this;
}
static void nearValue(unsigned index,double v){
    double diff=values[index]-v;
    check(diff<0.00001 && diff> -0.00001);
}
inline void CSoundPlayParameters::SetGain(float v){
    check(current==this && !(seen & (1u<<0)));
    seen|=1u<<0;
    values[0]=v;
}
inline void CSoundPlayParameters::SetPitch(float v){
    check(current==this && !(seen & (1u<<1)));
    seen|=1u<<1;
    values[1]=v;
}
inline void CSoundPlayParameters::SetPitchVar(float v){
    check(current==this && !(seen & (1u<<2)));
    seen|=1u<<2;
    values[2]=v;
}
inline void CSoundPlayParameters::SetMinDist(float v){
    check(current==this && !(seen & (1u<<3)));
    seen|=1u<<3;
    values[3]=v;
}
inline void CSoundPlayParameters::SetMaxDist(float v){
    check(current==this && !(seen & (1u<<4)));
    seen|=1u<<4;
    values[4]=v;
}
inline void CSoundPlayParameters::SetPriority(unsigned v){
    check(current==this && !(seen & (1u<<5)));
    seen|=1u<<5;
    values[5]=v;
}
inline void CSoundPlayParameters::SetLoopCount(int v){
    check(current==this && !(seen & (1u<<6)));
    seen|=1u<<6;
    values[6]=v;
}
inline void CSoundPlayParameters::SetGainSendFaders(unsigned short v){
    check(current==this && !(seen & (1u<<7)));
    seen|=1u<<7;
    values[7]=v;
}
inline void CSoundPlayParameters::SetPitchSendFaders(unsigned short v){
    check(current==this && !(seen & (1u<<8)));
    seen|=1u<<8;
    values[8]=v;
}
inline void CSoundPlayParameters::SetGroup(unsigned v){
    check(current==this && !(seen & (1u<<9)));
    seen|=1u<<9;
    values[9]=v;
}
inline void CSoundPlayParameters::SetProbability(float v){
    check(current==this && !(seen & (1u<<10)));
    seen|=1u<<10;
    values[10]=v;
}
inline void CSoundPlayParameters::SetInterruptable(bool v){
    check(current==this && !(seen & (1u<<11)));
    seen|=1u<<11;
    values[11]=v;
}
inline void CSoundPlayParameters::SetStreamed(bool v){
    check(current==this && !(seen & (1u<<12)));
    seen|=1u<<12;
    values[12]=v;
}
inline void CSoundPlayParameters::SetPositional(bool v){
    check(current==this && !(seen & (1u<<13)));
    seen|=1u<<13;
    values[13]=v;
}
static void retainSetters(){
    require(&CSoundPlayParameters::SetGain);
    require(&CSoundPlayParameters::SetPitch);
    require(&CSoundPlayParameters::SetPitchVar);
    require(&CSoundPlayParameters::SetMinDist);
    require(&CSoundPlayParameters::SetMaxDist);
    require(&CSoundPlayParameters::SetPriority);
    require(&CSoundPlayParameters::SetLoopCount);
    require(&CSoundPlayParameters::SetGainSendFaders);
    require(&CSoundPlayParameters::SetPitchSendFaders);
    require(&CSoundPlayParameters::SetGroup);
    require(&CSoundPlayParameters::SetProbability);
    require(&CSoundPlayParameters::SetInterruptable);
    require(&CSoundPlayParameters::SetStreamed);
    require(&CSoundPlayParameters::SetPositional);
}

const float Scale_01230a5c=0.01f, AngleScale_0129f780=1.0f/127.0f;
static CBankProcessor* owner;
static Image<CString> message;
static int sample,driver;
static bool found;
static unsigned stage;
inline void* CIndexMap_00c3b160::Get(unsigned long n){
    check((void*)this==&owner->m_samples && n==27 && !stage);
    stage=1;
    return found?&sample:0;
}
inline CString& CLoadLog::AddMessage(){
    check(!found && this==owner->m_pLog && stage==1);stage=2;
    return *message.reset();
}
inline CString& __fastcall CString::operator<<(const char* text){
    check(stage==2 && !strcmp(text,"Could not find resource number "));stage=3;
    return *this;
}
inline CString& __fastcall CString::operator<<(unsigned long v){
    check(v==27 && stage==3); stage=4; return *this;
}
inline CDriver* CStreamSoundBank::CreateDriver(CSample* s,const CSoundPlayParameters& p){
    check((void*)this==owner->m_pManager && (void*)s==&sample && &p==current && stage==1);
    stage=5;return (CDriver*)&driver;
}
inline void CIndexMap_00c3ab50::Add(CLoadLog* log,void* p,unsigned long id){
    check((void*)this==&owner->m_drivers && p==&driver && id==29 && log==owner->m_pLog && stage==5);
    stage=6;
}
int main(){
    retainSetters();
    require(&CIndexMap_00c3b160::Get); require(&CIndexMap_00c3ab50::Add);
    require(&CLoadLog::AddMessage); require(&CStreamSoundBank::CreateDriver);
    CString& (__fastcall CString::*text)(const char*)=&CString::operator<<;
    CString& (__fastcall CString::*number)(unsigned long)=&CString::operator<<;
    require(text); require(number);
    Image<CBankProcessor> proc; Image<CLoadLog> log; Image<CStreamSoundBank> host;
    owner=proc.reset(); owner->m_pLog=log.reset(); owner->m_pManager=host.reset();
    CSoundPlayParameters force;
    for(unsigned n=0;n<16384;++n){
        SDriverRecord r;
        r.m_number=29; r.m_sample=27;
        r.flags=(unsigned char)(n&63); r.group=441;
        r.priority=n&64; r.loopCount=-4;
        r.pitchSendFaders=0xbaad; r.gainSendFaders=0xc012;
        r.minDist=1.25f; r.maxDist=19.5f;
        r.pitch=140; r.gain=62; r.pitchVar=80;
        r.frequencyDivisor=n&128 ? -1 : 5;
        owner->m_option74=(n&256)!=0; owner->m_option75=(n&512)!=0;
        owner->m_option77=(n&1024)!=0; owner->m_option78=(n&2048)!=0;
        found=(n&4096)!=0;
        seen=stage=0;
        owner->AddDriver(&r);
        if(!found || !(n&4)){
            check(!seen && stage==(found?1:4));
            continue;
        }
        check(stage==6);
        unsigned expected=0xa47;
        if(n&16){expected|=8;nearValue(3,1.25);}
        if(n&32){expected|=16;nearValue(4,19.5);}
        if(n&64){expected|=32;check(values[5]==64);}
        if(owner->m_option74){expected|=128;check(values[7]==0xc012);}
        if(owner->m_option75){expected|=256;check(values[8]==0xbaad);}
        if(!(n&128)){expected|=1024;nearValue(10,0.2);}
        if((n&1025)==1025){expected|=4096;check(values[12]==1);}
        if((n&2050)==2050){expected|=8192;check(values[13]==1);}
        check(expected==seen && values[6]==-4 && values[9]==441 && values[11]==((n>>3)&1));
        nearValue(0,62.0/127);nearValue(1,1.4);nearValue(2,0.8);
    }

    if(errors){printf("%u errors\n",errors);return 1;}
    puts("00c2e2b0_TEST PASS");
    return 0;
}
