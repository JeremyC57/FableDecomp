#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
#define FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_SOURCE_FIRST
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSW2D_CALCPARAMS_PASS29
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#include "engine/CCodaSource.h"
#include "engine/CSalOpenAL2DVoice.h"
#include "engine/CCoda2DSource.h"
#pragma comment(lib, "kernel32.lib")
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00c733d0.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
CSalOpenAL g_OpenAL;
CSalOpenAL::~CSalOpenAL(){}
CSalHw::~CSalHw(){}
#ifndef FABLE_TEST_CODA_OWNERS
inline CCodaObjectBase::~CCodaObjectBase(){}
extern "C" inline void __cdecl CodaFree(void* p) { free(p); }
#else
static void __stdcall releaseMemory(void* p) { free(p); }
void (__stdcall* CODA_MemFree)(void*)=releaseMemory;
#endif
extern const GUID SAL_EAX30_BufferProperties={17,31,42,{1,2,3,4,5,6,7,8}};
static void check(bool condition){if(!condition)abort();}
#ifdef TEST_INTEGRATED
#include "engine/CSalOpenAL3DVoice.h"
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
class TwoDimensionalCallbacks {
public:
    virtual ~TwoDimensionalCallbacks() {}
    virtual bool sourceIs3D() const { return false; }
    virtual void unused2() { abort(); }
    virtual void unused3() { abort(); }
    virtual void unused4() { abort(); }
    virtual bool voiceIs3D() const { return false; }
};
#endif
static unsigned int calls,gains,pitches,errors,props,voiceID,retries;
static float gain,pitch;
static int direct,room;
static void __cdecl sourceF(unsigned int id,int p,float f){
 check(id==voiceID);++calls;
 if(p==0x100a){check(fabs(f-gain)<1e-5);++gains;}
 else{check(p==0x1003&&fabs(pitch-f)<1e-5);pitch*=.8f;++pitches;}
}
static int __cdecl getError(){++errors;return (errors>1&&errors<2+retries)?0xa003:0;}
static int __cdecl eax(const GUID* guid,unsigned prop,unsigned id,void* p,unsigned size){
 check(guid==&SAL_EAX30_BufferProperties&&size==4&&id==voiceID);
 if(prop==5)check(*(int*)p==direct);else check(prop==7&&*(int*)p==room);++props;return 0;
}
struct OpenAL2DFixture:CSalOpenAL2DVoice {
 static void verify(unsigned i){
  unsigned int vv[sizeof(CSalOpenAL2DVoice)/4],ss[sizeof(CCoda2DSource)/4];memset(vv,0,sizeof(vv));memset(ss,0,sizeof(ss));
  OpenAL2DFixture* voice=(OpenAL2DFixture*)vv;CCoda2DSource* source=(CCoda2DSource*)ss;
  CODASOURCE& params=const_cast<CODASOURCE&>(source->GetParams());CODA2DSOURCE& stereo=const_cast<CODA2DSOURCE&>(source->Get2DParams());
  stereo.iDirectLevel=direct=17*(int)i;stereo.iReverbLevel=room=-19*(int)i;
  voice->m_uiVoice=voiceID=57+i;voice->m_fLevelEnvGain=.75f;voice->m_fPitchLFOPitch=.5f;
  params.fGain=(float)(i%13)*.25f;params.fPitch=(i&16)?0.0f:1.5f;
  gain=params.fGain*.75f*.5f;if(gain>1)gain=1;
  pitch=params.fPitch*.5f;retries=i%3;
  const unsigned mask=((i&1)?2:0)|((i&2)?4:0)|((i&4)?0x2000:0)|((i&8)?0x4000:0);
  calls=gains=pitches=errors=props=0;
#ifdef TEST_INTEGRATED
  static TwoDimensionalCallbacks callbacks;
  master.PendingUpdate=1;
  memcpy(vv,&callbacks,sizeof(void*));
  memcpy(ss,&callbacks,sizeof(void*));
  voice->m_ffStatus=0x40;
  params.ffUpdate=mask;
  (voice->*updateVoice)(source,0);
  check(voice->m_ffStatus==0x40);
#else
  voice->CalcParams(source,mask);
#endif
  check(gains==((i&1)?1u:0u)&&pitches==((i&2)&&!(i&16)?1+retries:0u));
  check(errors==((i&2)?1+pitches:0u)&&props==((i&4)?1u:0u)+((i&8)?1u:0u));
 }
};
static void* __cdecl resolve(unsigned char* name) {
 check(strcmp((const char*)name,"alSourcef")==0);
 return reinterpret_cast<void*>(sourceF);
}
template<class T> static void setDeviceSlot(unsigned off,T value) {
 check(sizeof(value)==4 && off+sizeof(value)<=sizeof(g_OpenAL));
 memcpy((unsigned char*)&g_OpenAL+off,&value,sizeof(value));
}
int main(){
#ifdef TEST_INTEGRATED
 setupVoice();
#endif
 setDeviceSlot(0xe8,resolve);
 check(g_OpenAL.ALGetProcAddress((unsigned char*)"alSourcef")==reinterpret_cast<void*>(sourceF));
 setDeviceSlot(0x50,sourceF); setDeviceSlot(0xe0,getError);
 setDeviceSlot(0xf0,eax); setDeviceSlot(0xf8,.5f);
 for(unsigned i=0;i<192;++i)OpenAL2DFixture::verify(i);
 puts("192 cases"); puts("00c733d0_TEST PASS");return 0;
}
