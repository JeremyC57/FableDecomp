#define FABLE_TEST_LINK_SUBJECT
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#pragma comment(lib, "kernel32.lib")
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#include "engine/CCodaSource.h"
#include "engine/CSalOpenALVoice.h"
#include "engine/CSalOpenAL3DVoice.h"
#include "engine/CSalOpenAL2DVoice.h"
struct CAudioMaster {
    unsigned char  _pad00[0x54];
    long           PendingUpdate;                        // +0x54
};
extern CAudioMaster* g_pAudioMaster;                     // 0x0143BC2C

struct CFadeParams {
    float          Time;                                 // +0x00
    unsigned char  _pad04[0x10];
    float          Target;                               // +0x14
};
struct SPitchProperties;
struct CAudioSourceProperties {
    unsigned long  Flags;                                // +0x00
    unsigned char  _pad04[0x14];
    const CFadeParams* Fade;                             // +0x18
    unsigned char  _pad1c[4];
    const SPitchProperties* PitchTime;                            // +0x20
};
class CAudioObject {
public:
    virtual void v00();
    virtual bool IsStreamed();                           // slot 1
    unsigned char  _pad04[0x0c];
    unsigned long  StateFlags;                           // +0x10
    CAudioSourceProperties Properties;                   // +0x14
    unsigned char  _pad38[0x40];
    void*          LoopData;                             // +0x78
};
struct CAudioSource {                                    // binder only: the landed stand-in spellings of members of this voice class
    void SetPitchProperties(const SPitchProperties* pitchTime, __int64 now);                     // 0x00C71F10
    void ComputePitchScale(const SPitchProperties* pitchTime, __int64 now);                      // 0x00C71F80
    void StartExponentialFade(__int64 now, float duration);                           // 0x00C720C0
    bool UpdateGain(const CFadeParams* fade, bool restart, __int64 now);              // 0x00C72200
    unsigned long InitializeProperties(CAudioObject* sound, const CAudioSourceProperties* props, __int64 now);   // 0x00C72AF0
};


static CAudioMaster master;
CAudioMaster* g_pAudioMaster=&master;
static unsigned trial, events, flagsSeen;
static bool source3d,voice3d;
static void* whichSource;
static void recordEvent(unsigned bit) {
    if(events&bit) abort();
    events|=bit;
}
inline void CAudioSource::SetPitchProperties(const SPitchProperties*,__int64) { recordEvent(1); }
inline void CAudioSource::ComputePitchScale(const SPitchProperties*,__int64) { recordEvent(2); }
inline void CAudioSource::StartExponentialFade(__int64,float value) {
    if(value!=3.25f) abort();
    recordEvent(4);
}
inline bool CAudioSource::UpdateGain(const CFadeParams*,bool,__int64) { recordEvent(8);return (trial&32)!=0; }
inline unsigned long CAudioSource::InitializeProperties(CAudioObject* sound,const CAudioSourceProperties* props,__int64) {
    if (&sound->Properties!=props) abort();
    recordEvent(16);return props->Flags;
}
inline void CSalOpenAL3DVoice::CalcParams(const CCoda3DSource* s,unsigned int flags) {
    recordEvent(64);flagsSeen=flags;whichSource=(void*)s;
}
typedef void (CSalOpenALVoice::*UpdateVoice)(const CCodaSource*,CREFTIME);
static UpdateVoice updateVoice;
template<UpdateVoice member> struct CaptureVoice {
    struct Init { Init() { updateVoice=member; } };
    static Init init;
};
template<UpdateVoice member> typename CaptureVoice<member>::Init CaptureVoice<member>::init;
template struct CaptureVoice<&CSalOpenALVoice::CalcParams>;

// Validate all upstream observations independently before linking the real dispatcher.
static void setupVoice() {
    unsigned int data[128]={0};
    CAudioObject* sound=(CAudioObject*)data;
    CAudioSource* control=(CAudioSource*)data;
    control->SetPitchProperties(0,0);
    control->ComputePitchScale(0,0);
    control->StartExponentialFade(0,3.25f);
    control->UpdateGain(0,false,0);
    control->InitializeProperties(sound,&sound->Properties,0);
    reinterpret_cast<CSalOpenAL3DVoice*>(data)->CalcParams(0,0);
    if(events!=95 || !updateVoice) abort();
    events=0;
}

CSalOpenAL g_OpenAL;
CSalOpenAL::~CSalOpenAL(){}
CSalHw::~CSalHw(){}
inline CCodaObjectBase::~CCodaObjectBase(){}
extern "C" inline void __cdecl CodaFree(void* p) { free(p); }
inline void* CSalOpenAL::ALGetProcAddress(unsigned char*) { return 0; }
inline void CSalOpenAL2DVoice::CalcParams(const CCoda2DSource* s,unsigned int flags) {
    recordEvent(128);flagsSeen=flags;whichSource=(void*)s;
}
static bool __fastcall dimensionOfSource(void*,void*) { return source3d; }
static bool __fastcall dimensionOfVoice(void*,void*) { return voice3d; }
static int expectedLoop;
static void __cdecl looping(unsigned id,int prop,int value) {
    if (id!=57 || prop!=0x1007 || value!=expectedLoop) abort();
    recordEvent(32);
}
int main() {
    setupVoice();
    if(g_OpenAL.ALGetProcAddress((unsigned char*)"missing")) return 2;
    unsigned vtable[6]={0},stable[2]={0};
    vtable[5]=(unsigned)dimensionOfVoice;
    stable[1]=(unsigned)dimensionOfSource;
    unsigned device[128]={0};
    reinterpret_cast<CSalOpenAL2DVoice*>(device)->CalcParams(0,0);
    if(events!=128) return 3;
    for (trial=0;trial<32768;++trial) {
        unsigned v[128]={0},s[128]={0};
        v[0]=(unsigned)vtable;s[0]=(unsigned)stable;
        CAudioObject* sound=(CAudioObject*)s;
        unsigned* al=(unsigned*)&g_OpenAL;
        al[0x5c/4]=(unsigned)&looping;
        al[0x108/4]=(trial&4)?32:0;
        const bool start=(trial&1)!=0;
        const bool expired=(trial&2)!=0;
        const bool release=(trial&8)!=0;
        unsigned status=(start?1:0)|(trial&16?0x40:0)|(trial&64?0x20:0)|0x1e;
        unsigned params=release?0x208:8;
        v[0x28/4]=status;v[0x2c/4]=params;v[0x58/4]=57;
        v[0x20/4]=expired?10:11;
        CFadeParams fade={0};fade.Target=3.25f;
        sound->Properties.Fade=trial&128?&fade:0;
        sound->Properties.PitchTime=trial&256?reinterpret_cast<SPitchProperties*>(s):0;
        sound->Properties.Flags=(trial&512?1:0)|(trial&1024?8:0);
        sound->LoopData=trial&2048?v:0;
        sound->StateFlags=trial&4096?0x100:0;
        expectedLoop=sound->LoopData && sound->StateFlags;
        master.PendingUpdate=trial%5==0;
        source3d=(trial&8192)!=0; voice3d=(trial&16384)!=0;
        unsigned flags=sound->Properties.Flags|al[0x108/4];
        unsigned want=(start?16:0)|(flags&1?32:0);
        if (expired && release) {
            status&=~0x5e; params&=~0x200;
            if(sound->Properties.Fade && !(status&0x20)) {status|=0x20;want|=4;}
        }
        if(!(status&0x40)) {want|=8; if(trial&32) flags|=8;}
        if(!start && (flags&32)) want|=1;
        if(sound->Properties.PitchTime) {flags|=32; want|=2;}
        if(flags || master.PendingUpdate) want|=voice3d?64:128;
        events=0;flagsSeen=0;whichSource=0;
        (reinterpret_cast<CSalOpenALVoice*>(v)->*updateVoice)(reinterpret_cast<CCodaSource*>(s),10);
        if (events!=want || flagsSeen!=flags || v[0x28/4]!=(status&~1) || v[0x2c/4]!=params ||
            whichSource!=((want&192)&&source3d==voice3d?s:0)) {
            printf("case %u events %u/%u flags %u/%u status %u/%u\n",trial,events,want,flagsSeen,flags,v[10],status&~1);
            return 1;
        }
    }
    puts("32768 voice dispatch cases\n00c72e00_TEST PASS");
    return 0;
}
