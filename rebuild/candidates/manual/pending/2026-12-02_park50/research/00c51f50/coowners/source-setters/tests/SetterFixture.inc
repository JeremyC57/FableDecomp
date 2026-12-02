#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CCODAEAX_DISPATCH
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#ifndef _MSC_VER
#ifndef FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#endif
#ifdef TEST_BINDER
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_ENVIRONMENT_FACTORY
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_EAX_HARDWARE_DISPATCH
#endif
// Inspect the actual SDK layouts of the receiver and its subordinate state.
#include "engine/CCodaEAX.h"
#define private public
#define protected public
#include "engine/CCoda3DSource.h"
#include "engine/CCoda2DSource.h"
#ifdef TEST_BINDER
#include "engine/CCodaContext.h"
#include "engine/CSalPlatform.h"
#include "engine/CEAXListener.h"
#endif
#undef protected
#undef private
CCodaObjectBase::~CCodaObjectBase() {}
CCodaObject::~CCodaObject() {}
CCodaSource::~CCodaSource() {}
CCoda2DSource::CCoda2DSource() {}
CCoda2DSource::~CCoda2DSource() {}
CCoda3DSource::~CCoda3DSource() {}
CCodaEnvironment::~CCodaEnvironment() {}
extern "C" void __cdecl CodaFree(void* ptr) { free(ptr); }
bool CCodaSource::Is3D()const { return false; }
bool CCoda3DSource::Is3D()const { return true; }
bool CCodaSource::Create(unsigned int) { assert(false); return false; }
bool CCoda2DSource::Create(unsigned int) { assert(false); return false; }
bool CCodaSource::IsCreated() const { assert(false); return false; }
unsigned int CCodaEnvironment::m_ffSourceCommit;
static unsigned* localCommit;
static unsigned* globalCommit;
void CCodaEnvironment::Process() { localCommit=&m_ffCommit; globalCommit=&m_ffSourceCommit; }
#ifdef TEST_BINDER
CEAXListener::~CEAXListener() {}
CCodaSource::CCodaSource() {}
void CCodaSource::Release() { assert(false); }
bool CCoda3DSource::Create(unsigned int) { assert(false); return false; }
#endif
static unsigned cases;
static CCodaEnvironment env;
static CCoda2DSource object2D;
static CCoda3DSource object3D;
static unsigned dirty(unsigned seed) { return 0x5a5a5a5au ^ (0xfeeed001u*seed); }
#ifdef TEST_PARAMS
static void testEnvironment()
{
    env.Process();
    CENVIRONMENT params;
    for(unsigned i=0;i<256;++i) {
        memset(&params,static_cast<int>(i),sizeof(params));
        *localCommit=dirty(i);
        *globalCommit=dirty(i+1);
        env.SetParams(params);
        assert(!memcmp(&env.GetParams(),&params,sizeof(params)));
        assert(env.GetCommit()==(dirty(i)|0xfffffu));
        assert(env.GetSourceCommit()==(dirty(i+1)|0x1000000u));
        *localCommit=0;
        *globalCommit=0;
        env.SetParams(params);
        assert(env.GetCommit()==0xfffffu && env.GetSourceCommit()==0x1000000u);
        cases+=2;
    }
}
#endif

enum LevelKind { Direct3, DirectHF3, Direct2, Reverb2 };
#ifdef TEST_ANY_LEVEL
static void testLevel(LevelKind which)
{
    const int values[]={-2147483647-1,-10000,-1,0,1,1000,2147483647};
    for(unsigned i=0;i<7;++i) for(unsigned j=0;j<7;++j) for(unsigned d=0;d<8;++d) {
        int levels[]={17,18,19,20};
        levels[which]=values[i];
        object3D.m_iDirect=levels[0]; object3D.m_iDirectHF=levels[1];
        object2D.m_2D.iDirectLevel=levels[2]; object2D.m_2D.iReverbLevel=levels[3];
        unsigned old3=dirty(i+d),old2=dirty(j+d);
        object3D.m_ffCommit=old3; object2D.m_Params.ffUpdate=old2;
        const unsigned masks[]={0x400000,0x400000,0x2000,0x4000};
        unsigned delta=(i==j)?0:masks[which];
        switch(which) {
#ifdef TEST_DIRECT
        case Direct3: object3D.SetDirect(values[j]); break;
#endif
#ifdef TEST_DIRECTHF
        case DirectHF3: object3D.SetDirectHF(values[j]); break;
#endif
#ifdef TEST_2DDIRECT
        case Direct2: object2D.SetDirectLevel(values[j]); break;
#endif
#ifdef TEST_2DREVERB
        case Reverb2: object2D.SetReverbLevel(values[j]); break;
#endif
        default: assert(false);
        }
        levels[which]=values[j];
        assert(object3D.m_iDirect==levels[0] && object3D.m_iDirectHF==levels[1]);
        assert(object2D.m_2D.iDirectLevel==levels[2] && object2D.m_2D.iReverbLevel==levels[3]);
        assert(object3D.m_ffCommit==(which<Direct2 ? (old3|delta):old3));
        assert(object2D.m_Params.ffUpdate==(which>=Direct2 ? (old2|delta):old2));
        ++cases;
    }
}
#endif

#ifdef TEST_ENVFX
static void testEnvFx()
{
    for(unsigned changes=0;changes<1024;++changes) for(unsigned special=0;special<3;++special) {
        _C3DSOURCEENVFX before, input;
        memset(&before,0,sizeof(before)); input=before;
        int values[]={-100,-3000,-450,-650,-444};
        const unsigned masks[]={0x1000000,0x1000000,0x400000,0x400000,0x1400000,0x1400000,0x1000000,0x1000000,0x1000000,0x1000000};
        unsigned expectedDirty=dirty(special),changed=0;
        unsigned bits=special==1?0x7fc12345u:0x80000000u;
        float alt=0.375f;
        if(special) memcpy(&alt,&bits,sizeof(alt));
#define INTEGER(bit,field,value) if(changes&(1u<<bit)) {input.field=value; changed|=1u<<bit;}
#define FLOATING(bit,field) if(changes&(1u<<bit)) {input.field=alt; if(special!=2)changed|=1u<<bit;}
        INTEGER(0,iEnvironment,values[0]); INTEGER(1,iEnvironmentHF,values[1]);
        INTEGER(2,iObstruction,values[2]); FLOATING(3,fObstructionLFRatio);
        INTEGER(4,iOcclusion,values[3]); FLOATING(5,fOcclusionLFRatio);
        INTEGER(6,iExclusion,values[4]); FLOATING(7,fExclusionLFRatio);
        FLOATING(8,fRolloffFactor); FLOATING(9,fAirAbsorptionFactor);
#undef INTEGER
#undef FLOATING
        for(unsigned bit=0;bit<10;++bit) if(changed&(1u<<bit)) expectedDirty|=masks[bit];
        object3D.m_EnvFx=before; object3D.m_ffCommit=dirty(special);
        object3D.SetEnvFxParams(input);
        _C3DSOURCEENVFX expected=input;
        if(special==2) {
            expected.fObstructionLFRatio=0; expected.fOcclusionLFRatio=0; expected.fExclusionLFRatio=0;
            expected.fRolloffFactor=0; expected.fAirAbsorptionFactor=0;
        }
        assert(!memcmp(&object3D.m_EnvFx,&expected,sizeof(expected)));
        assert(object3D.m_ffCommit==expectedDirty);
        ++cases;
    }
}
#endif

#ifdef TEST_BINDER
CCodaContext CODA;
static CSalPlatform platform;
static CEAXListener effects;
static CCodaEAX context;
static _CHANGES change;
static bool emit;
static int expectedID, expectedSize, result;
static unsigned order;
static const CENVIRONMENT* contextState;
static GUID guid;
static unsigned long data;
CCodaEnvironment* CCodaContext::CreateEnvironment() { assert(this==&CODA && order==0); order=1; return &env; }
#ifndef TEST_PARAMS
void CCodaEnvironment::SetParams(const _CENVIRONMENT& s)
{
    assert(this==&env && &s==contextState && order==1); order=2;
}
#endif
void CCodaEnvironment::Commit() {
#ifdef TEST_PARAMS
    assert(this==&env && order==1 && !memcmp(&env.GetParams(),contextState,sizeof(*contextState)));
#else
    assert(this==&env && order==2);
#endif
    order=3;
}
int CEAXListener::EAX4FXSlot(unsigned long slot, unsigned long id, void* p, unsigned long size, _CHANGES** changes)
{
    assert(this==&effects && (order==0 || order==3) && slot==0 && id==static_cast<unsigned>(expectedID));
    assert(p==&data && size==static_cast<unsigned>(expectedSize) && !*changes);
    *changes=emit?&change:0; order=4; return result;
}
void CCodaEAX::ProcessChanges(_CHANGES* changes,EAXSOURCE_tag* source)
{
    assert(this==&context && order==4 && !source && changes==(emit?&change:0)); order=5;
}
int CSalPlatform::EAXSet(const GUID* set, int id, void* p, int size)
{
    assert(this==&platform && set==&guid && id==expectedID && p==&data && size==expectedSize && !order);
    order=6; return result;
}
static unsigned binderMode, binderFlags;
int CCodaEAX::Create()
{
    m_pEAXListener=&effects;
    m_pEnvFX=(binderFlags&1)?&env:0;
    memset(&m_EnvState,expectedID+128,sizeof(m_EnvState));
    contextState=&m_EnvState;
    m_iMode=binderMode==0 ? EAX_SW : EAX_HW;
    int ret=SetEAXParams(&guid,expectedID,&data,expectedSize);
    assert(ret==result && order==(binderMode==0?5u:6u));
    assert(m_pEnvFX==((binderMode==0 || (binderFlags&1))?&env:0));
    return ret;
}
static void testBinder()
{
    CODA.m_pSal=&platform;
    for(binderMode=0;binderMode<2;++binderMode) for(binderFlags=0;binderFlags<4;++binderFlags) for(int i=-4;i<6;++i) {
        expectedID=i*31; expectedSize=i*17; emit=(binderFlags&2)!=0; result=i-2; order=0;
        context.Create();
        ++cases;
    }
}
#endif
int main()
{
#ifdef TEST_PARAMS
    testEnvironment();
#endif
#ifdef TEST_DIRECT
    testLevel(Direct3);
#endif
#ifdef TEST_DIRECTHF
    testLevel(DirectHF3);
#endif
#ifdef TEST_2DDIRECT
    testLevel(Direct2);
#endif
#ifdef TEST_2DREVERB
    testLevel(Reverb2);
#endif
#ifdef TEST_ENVFX
    testEnvFx();
#endif
#ifdef TEST_BINDER
    testBinder();
#endif
    printf(TEST_ADDRESS "_TEST PASS %u scenarios\n",cases);
    return 0;
}
