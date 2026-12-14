#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

struct CSoundTemplateRecord {
    unsigned char  _00[8];
    unsigned short Group;                       // +0x08
    unsigned short PitchSendFaders;                          // +0x0a
    unsigned short GainSendFaders;                         // +0x0c
    unsigned char  _0e;
    unsigned char  Streamed : 1;                   // +0x0f bit 0
    unsigned char  Positional : 1;                 // +0x0f bit 1
    unsigned char  : 0;
    unsigned char  Interruptable : 1;                     // +0x10 bit 0
    unsigned char  HasMinDist : 1;               // +0x10 bit 1
    unsigned char  HasMaxDist : 1;                 // +0x10 bit 2
    unsigned char  Gain;                         // +0x11
    unsigned char  Pitch;                          // +0x12
    unsigned char  PitchVar;                            // +0x13
    float          MinDist;                      // +0x14
    float          MaxDist;                        // +0x18
    unsigned       Priority;                       // +0x1c
    unsigned long  FrequencyDivisor;               // +0x20
    long FillPlayParameters(CSoundPlayParameters& params) const;
};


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

int main(){
    retainSetters();
    CSoundPlayParameters p;
    unsigned long divisors[]={0,1,2,5,0xffffffffUL,0xfffffffeUL,0x80000001UL};
    for(unsigned n=0;n<4096;++n){
        CSoundTemplateRecord r;
        r.Gain=(unsigned char)n; r.Pitch=(unsigned char)(3*n); r.PitchVar=(unsigned char)(n+127);
        r.Streamed=n&1; r.Positional=(n>>1)&1; r.Interruptable=(n>>2)&1;
        r.HasMinDist=(n>>3)&1; r.HasMaxDist=(n>>4)&1;
        r.Group=(unsigned short)(n+13); r.Priority=n*8193;
        r.GainSendFaders=(unsigned short)(n*79); r.PitchSendFaders=(unsigned short)(n*17);
        r.MinDist=3.25f; r.MaxDist=7.5f;
        r.FrequencyDivisor=divisors[(n>>5)%7];
        seen=0;
        check(r.FillPlayParameters(p)==0);
        check(seen==(0xfe7u|(r.HasMinDist<<3)|(r.HasMaxDist<<4)|(r.Streamed<<12)|(r.Positional<<13)));
        nearValue(0,r.Gain/127.0); nearValue(1,r.Pitch/100.0); nearValue(2,r.PitchVar/100.0);
        if(r.HasMinDist)nearValue(3,3.25);
        if(r.HasMaxDist)nearValue(4,7.5);
        check(values[5]==r.Priority && !values[6] && values[7]==r.GainSendFaders);
        check(values[8]==r.PitchSendFaders && values[9]==r.Group && values[11]==r.Interruptable);
        nearValue(10,r.FrequencyDivisor && r.FrequencyDivisor!=0xffffffffUL ? 1.0/r.FrequencyDivisor : 1);
        if(r.Streamed)check(values[12]==1);
        if(r.Positional)check(values[13]==1);
    }

    if(errors){printf("%u errors\n",errors);return 1;}
    puts("00c35770_TEST PASS");
    return 0;
}
