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
#define private public
#include "engine/CCodaSource.h"
#include "engine/CSalOpenAL2DVoice.h"
#include "engine/CCoda2DSource.h"
#undef private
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
CCodaObjectBase::~CCodaObjectBase(){}
extern "C" void __cdecl CodaFree(void* p){free(p);}
extern const GUID SAL_EAX30_BufferProperties={17,31,42,{1,2,3,4,5,6,7,8}};
static void check(bool condition){if(!condition)abort();}
#ifdef TEST_INTEGRATED
class CSalPlatform;
CSalPlatform* g_pSal;
const CCodaSource* activeSource;
extern "C" void unexpected() { abort(); }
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
  static unsigned platform[128];
  g_pSal=reinterpret_cast<CSalPlatform*>(platform);
  memcpy(vv,&callbacks,sizeof(void*));
  memcpy(ss,&callbacks,sizeof(void*));
  voice->m_ffStatus=0x40;
  params.ffUpdate=mask;
  activeSource=source;
  voice->CSalOpenALVoice::GetPlayCursor();
  check(voice->m_ffStatus==0x40);
#else
  voice->CalcParams(source,mask);
#endif
  check(gains==((i&1)?1u:0u)&&pitches==((i&2)&&!(i&16)?1+retries:0u));
  check(errors==((i&2)?1+pitches:0u)&&props==((i&4)?1u:0u)+((i&8)?1u:0u));
 }
};
int main(){
 g_OpenAL.m_pSourceF=sourceF;g_OpenAL.m_pGetError=getError;g_OpenAL.m_pEAXSet=eax;g_OpenAL.m_fHeadroomGain=.5f;
 for(unsigned i=0;i<192;++i)OpenAL2DFixture::verify(i);
 puts("192 cases"); puts("00c733d0_TEST PASS");return 0;
}
