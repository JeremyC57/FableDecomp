#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CCODAEAX_DISPATCH
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#ifndef _MSC_VER
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#include "engine/CCodaEAX.h"
#define private public
#define protected public
#include "engine/CCoda3DSource.h"
#include "engine/CCoda2DSource.h"
#undef protected
#undef private
#include "engine/CSalOpenALReverb.h"
extern "C" const GUID DSPROPSETID_EAX30_ListenerProperties = { 0xa8fa6882u, 0xb476, 0x11d3, {0xbd,0xb9,0,0xc0,0xf0,0x2d,0xdf,0x87} };
extern "C" const GUID DSPROPSETID_EAX30_BufferProperties = { 0xa8fa6881u, 0xb476, 0x11d3, {0xbd,0xb9,0,0xc0,0xf0,0x2d,0xdf,0x87} };
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot0={0xc4d79f1e,0xf1ac,0x436b,{0xa8,0x1d,0xa7,0x38,0xe7,0x4,0x54,0x69}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot1={0x8c00e96,0x74be,0x4491,{0x93,0xaa,0xe8,0xad,0x35,0xa4,0x91,0x17}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot2={0x1d433b88,0xf0f6,0x4637,{0x91,0x9f,0x60,0xe7,0xe0,0x6b,0x5e,0xdd}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot3={0xefff08ea,0xc7d8,0x44ab,{0x93,0xad,0x6d,0xbd,0x5f,0x91,0x0,0x64}};
extern "C" const GUID EAXPROPERTYID_EAX40_Context = { 0x1d4870adu, 0xdef, 0x43c0, {0xa4, 0xc, 0x52, 0x36, 0x32, 0x29, 0x63, 0x42} };
extern "C" const GUID EAXPROPERTYID_EAX40_Source = { 0x1b86b823u, 0x22df, 0x4eae, {0x8b, 0x3c, 0x12, 0x78, 0xce, 0x54, 0x42, 0x27} };
CCodaObjectBase::~CCodaObjectBase() {}
CCodaObject::~CCodaObject() {}
CCodaEnvironment::~CCodaEnvironment() {}
CCodaSource::~CCodaSource() {}
CCoda3DSource::~CCoda3DSource() {}
CCoda2DSource::CCoda2DSource() {}
CCoda2DSource::~CCoda2DSource() {}
extern "C" void __cdecl CodaFree(void* ptr) { free(ptr); }
bool CCodaSource::IsCreated()const { assert(false); return false; }
bool CCodaSource::Create(unsigned int) { assert(false); return false; }
bool CCoda2DSource::Create(unsigned int) { assert(false); return false; }
bool CCoda3DSource::Create(unsigned int) { assert(false); return false; }
void CCodaSource::Release() { assert(false); }
static unsigned checks, route2d, route3d, renders;
static int expectedRoom;
bool CCoda3DSource::Is3D() const { ++route3d; return true; }
bool CCodaSource::Is3D() const { ++route2d; return false; }
CSalReverb::~CSalReverb() {}
void CSalReverb::Release() { assert(false); }
void CSalReverb::AddSwInput(const int*) { assert(false); }
bool CSalReverb::IsSoftware()const { assert(false); return false; }
int CSalReverb::Create(CSalPlatform*) { assert(false); return -1; }
static CCodaEnvironment environment;
class InspectReverb : public CSalReverb {
public:
    void Update(const CCodaEnvironment* source) {
        ++renders;
        assert(source==&environment && source->GetCommit()==0xfffffu);
        assert(source->GetSourceCommit()==0x1000001u);
        assert(source->GetParams().iLevel==expectedRoom);
        assert(source->GetParams().vReflectionsPan.x==0.0f && source->GetParams().vReverbPan.y==0.0f);
    }
    void Process() { assert(false); }
};
static InspectReverb renderer;
unsigned int CCodaEnvironment::m_ffSourceCommit;
void CCodaEnvironment::Process() {
    m_pReverb=&renderer;
    m_ffSourceCommit=1;
    m_ffCommit=0;
    memset(&m_Params,0x37,sizeof(m_Params));
}
static CCoda2DSource plane;
static CCoda3DSource space;
static EAXSOURCE_tag voice;
static unsigned mode;
static bool hasEnv, deferred, changed;
static int level;
static int levelClamp(int value) { return value>0?0:value<-10000?-10000:value; }
int CCodaEAX::Create()
{
    ++checks; route2d=route3d=renders=0;
    environment.Process();
    m_pEnvFX=hasEnv?&environment:0;
    memset(&m_EnvState,0,sizeof(m_EnvState));
    memset(&m_EAX3State,0,sizeof(m_EAX3State));
    m_EAX3State.lRoom=level;
    expectedRoom=levelClamp(level);
    unsigned id=1u|(deferred?0x80000000u:0u);
    bool active=!deferred && (mode==0 || changed);
    if(mode==0) {
        EAX30LISTENERPROPERTIES p=m_EAX3State;
        int rc=EAXSet(&DSPROPSETID_EAX30_ListenerProperties,id,0,&p,sizeof(p));
        assert(rc==0);
    } else {
        memset(&voice,0,sizeof(voice));
        voice.CODA_hSource=mode==1?0:mode==2?static_cast<CCodaSource*>(&plane):static_cast<CCodaSource*>(&space);
        plane.m_2D.iDirectLevel=plane.m_2D.iReverbLevel=73;
        space.m_iDirect=space.m_iDirectHF=73;
        memset(&space.m_EnvFx,0,sizeof(space.m_EnvFx));
        space.m_ffCommit=plane.m_Params.ffUpdate=1;
        EAX30BUFFERPROPERTIES input=voice.EAX30BP;
        input.lDirect=level; input.lDirectHF=-123; input.lRoom=-349;
        input.lObstruction=-85; input.flObstructionLFRatio=0.375f;
        input.flOcclusionLFRatio=0.25f; input.flAirAbsorptionFactor=4.0f;
        voice.EAX30BP=input;
        if(changed) voice.EAX30BP.ulFlags^=1u;
        int rc=EAXSet(&DSPROPSETID_EAX30_BufferProperties,id,&voice,&input,sizeof(input));
        assert(rc==0);
        assert(route2d==(mode==2 && active ? 3u:0u) && route3d==(mode==3 && active ? 2u:0u));
        assert(plane.m_Params.ffUpdate==(mode==2 && active ? 0x6001u:1u));
        assert(plane.m_2D.iDirectLevel==(mode==2 && active ? levelClamp(level):73));
        assert(plane.m_2D.iReverbLevel==(mode==2 && active ? -349:73));
        assert(space.m_ffCommit==(mode==3 && active ? 0x1400001u:1u));
        assert(space.m_iDirect==(mode==3 && active ? levelClamp(level):73));
        assert(space.m_iDirectHF==(mode==3 && active ? -123:73));
        assert(space.m_EnvFx.fObstructionLFRatio==(mode==3 && active ? 0.375f:0.0f));
        assert(voice.CODA_Environment.iObstruction==(mode>1 && active ? -85:0));
    }
    assert(renders==(active && hasEnv ? 1u:0u));
    assert(environment.GetCommit()==0);
    assert(environment.GetSourceCommit()==(active && hasEnv?0x1000001u:1u));
    return 0;
}
int main()
{
    int values[]={-2147483647-1,-10001,-10000,-17,-1,0,1,700,2147483647};
    CCodaEAX context;
    for(mode=0;mode<4;++mode) for(unsigned flags=0;flags<8;++flags)
        for(unsigned i=0;i<sizeof(values)/sizeof(values[0]);++i) {
            hasEnv=(flags&1)!=0; deferred=(flags&2)!=0; changed=(flags&4)!=0; level=values[i];
            context.Create();
        }
    printf("EAX dispatch, properties, setters and environment commit PASS %u scenarios\n",checks);
}
