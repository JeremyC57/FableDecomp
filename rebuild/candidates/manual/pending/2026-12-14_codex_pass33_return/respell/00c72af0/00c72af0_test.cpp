#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(lib,"kernel32.lib")
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#include "engine/CCodaSource.h"
#include "engine/CSalOpenALVoice.h"
#include "engine/CodaCaps.h"

class CAudioObject { public:
    virtual void v00();
    virtual bool IsStreamed();                           // slot 1
    unsigned char _pad04[8];
    unsigned long Flags;                                 // +0x0c
};
struct SPitchProperties { float m_time, m_rate, m_depth; };
struct CAudioSourceProperties {
    unsigned long  Flags;                                // +0x00
    unsigned char  _pad04[0x14];
    const float*   FadeTime;                             // +0x18
    unsigned char  _pad1c[4];
    const SPitchProperties* PitchTime;                            // +0x20
};
struct CAudioSource {
    unsigned char  _pad00[0x28];
    unsigned long  Flags;                                // +0x28
    unsigned char  _pad2c[4];
    float          FadeGain;                             // +0x30
    unsigned char  _pad34[0x24];
    unsigned long  SourceId;                             // +0x58
    unsigned char  _pad5c[0xc];
    __int64        FadeEndTime;                          // +0x68
    unsigned char  _pad70[8];
    __int64        PitchEndTime;                         // +0x78
    void SetPitchProperties(const SPitchProperties* pitchTime, __int64 now);   // 0x00C71F10
    unsigned long InitializeProperties(CAudioObject* sound, const CAudioSourceProperties* props, __int64 now);
};


_CCAPS g_SalCaps;
CSalOpenAL g_OpenAL;
CSalOpenAL::~CSalOpenAL(){}
CSalHw::~CSalHw(){}
inline CCodaObjectBase::~CCodaObjectBase(){}
extern "C" inline void __cdecl CodaFree(void* p) {free(p);}
static int calls, queries, pitchCalls;
static bool stream;
static const SPitchProperties* expected;
static const __int64 start=0x100000015i64;
static void __cdecl sourceF(unsigned int voice,int param,float val) {
    if (voice!=47 || param!=0x1021 || val!=0) abort();
    ++calls;
}
typedef void (__cdecl *SourceCallback)(unsigned int,int,float);
typedef void* (__cdecl *LookupCallback)(unsigned char*);
typedef bool CSalOpenAL::*RouterField;
typedef LookupCallback CSalOpenAL::*LookupField;
typedef SourceCallback CSalOpenAL::*SourceField;
static RouterField router;
static LookupField lookup;
static SourceField source;
template<RouterField R, LookupField L, SourceField S>
struct CaptureFields {
    struct Init {
        Init() { router=R; lookup=L; source=S; }
    };
    static Init initialise;
};
template<RouterField R, LookupField L, SourceField S>
typename CaptureFields<R,L,S>::Init CaptureFields<R,L,S>::initialise;
template struct CaptureFields<&CSalOpenAL::m_bRouter,&CSalOpenAL::m_pGetProcAddress,&CSalOpenAL::m_pSourceF>;
static unsigned lookups;
static void* __cdecl resolve(unsigned char* name) {
    ++lookups;
    if(strcmp((const char*)name,"alSourcef")) abort();
    return reinterpret_cast<void*>(&sourceF);
}
#ifndef FABLE_TEST_WITH_OPENAL_RESOLVER
inline void* CSalOpenAL::ALGetProcAddress(unsigned char* name) {
    return resolve(name);
}
#endif
inline void CAudioSource::SetPitchProperties(const SPitchProperties* p,__int64 now) {
    if(p!=expected || now!=start) abort();
    ++pitchCalls;
}
void CAudioObject::v00(){abort();}
bool CAudioObject::IsStreamed(){++queries;return stream;}
int main() {
    g_SalCaps.RefTimeTicksPerSec=256;
    CAudioSource voice={0};
    voice.SetPitchProperties(0,start);
    (g_OpenAL.*router) = true;
    (g_OpenAL.*lookup) = resolve;
    if(g_OpenAL.ALGetProcAddress((unsigned char*)"alSourcef")!=(void*)sourceF) return 2;
    CAudioObject sound;
    for(unsigned i=0;i<8192;++i) {
        calls=queries=pitchCalls=0;
        lookups = 0;
        const bool cached = (i & 1024) != 0;
        (g_OpenAL.*source) = cached ? sourceF : 0;
        voice.Flags=0xff; voice.FadeGain=-2;voice.SourceId=47;
        voice.FadeEndTime=voice.PitchEndTime=-1;
        stream=(i&1)!=0;
        sound.Flags=((i&2)?0x2000:0)|((i&4)?0x20000:0)|((i&8)?0x40000:0);
        CAudioSourceProperties props={0};
        props.Flags=(i>>4)&0xe;
        if(i&0x10)props.Flags|=0x200;
        float fade=(float)((int)(i%11)-5)*0.125f;
        SPitchProperties pitch={(float)((int)(i%13)-6)*0.25f,2,7};
        props.FadeTime=(i&256)?&fade:0;
        props.PitchTime=expected=(i&512)?&pitch:0;
        unsigned flags=props.Flags|5;
        if(!(props.Flags&0xe02)) flags|=i&8?0x800:i&4?0x400:2;
        if(props.FadeTime)flags|=8;
        if(expected)flags|=32;
        if(!(i&2))flags|=stream?0x1000000:0x4000;
        unsigned result=voice.InitializeProperties(&sound,&props,start);
        if(lookups!=(cached?0u:1u) || (g_OpenAL.*source)!=sourceF || result!=flags || voice.Flags!=0xa1 || calls!=1 || pitchCalls!=1 || queries!=(i&2?0:1) ||
           voice.FadeGain!=(props.FadeTime?0:1) || voice.FadeEndTime!=(props.FadeTime?start+(long)(256*fade):-1) ||
           voice.PitchEndTime!=(expected && pitch.m_time>0?start+(long)(256*pitch.m_time):-1)) return 1;
    }
    puts("8192 property and pitch cases\n00c72af0_TEST PASS");
    return 0;
}
