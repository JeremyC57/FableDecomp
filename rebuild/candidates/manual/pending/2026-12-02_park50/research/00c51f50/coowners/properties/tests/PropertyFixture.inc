#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_EAX30_LISTENER_ORIGINAL_TAG
#define FABLE_RETAIL_CCODAEAX_DISPATCH
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#if !defined(_MSC_VER) && !defined(FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23)
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#include "engine/CCodaEAX.h"
#ifdef TEST_SOURCE
#include "engine/CCoda2DSource.h"
#include "engine/CCoda3DSource.h"
#endif

CCodaObjectBase::~CCodaObjectBase() {}
CCodaObject::~CCodaObject() {}
extern "C" void __cdecl CodaFree(void* ptr) { free(ptr); }

static unsigned cases;
static unsigned seed;
static unsigned trace;
static unsigned eventCount;
static bool listener;

static void event(unsigned value)
{
    assert(eventCount < 7);
    trace = trace * 10 + value;
    ++eventCount;
}

struct FloatPair { float input, expected; };
static FloatPair sampleFloat(unsigned offset, float low, float high)
{
    FloatPair result;
    unsigned bits = 0x7fc01234u;
    switch ((seed + offset) % 9) {
    case 0: result.input = low - 3.25f; result.expected = low; break;
    case 1: result.input = low; result.expected = low; break;
    case 2: result.input = low + (high-low)*0.375f; result.expected = result.input; break;
    case 3: result.input = high; result.expected = high; break;
    case 4: result.input = high + 1.0f; result.expected = high; break;
    case 5: memcpy(&result.input, &bits, 4); result.expected = low; break;
    case 6: bits=0xff800000u; memcpy(&result.input, &bits, 4); result.expected=low; break;
    case 7: bits=0x7f800000u; memcpy(&result.input, &bits, 4); result.expected=high; break;
    default: result.input=-0.0f; result.expected=(low>0.0f?low:result.input); break;
    }
    return result;
}
struct LevelPair { long input; int expected; };
static LevelPair sampleLevel(unsigned offset, int low, int high)
{
    static const int integers[] = { -2147483647-1, -10001, -10000, -893, -1, 0, 1000, 1001, 2000, 2001, 2147483647 };
    LevelPair result;
    result.input = integers[(seed+offset) % (sizeof(integers)/sizeof(integers[0]))];
    result.expected = result.input < low ? low : result.input > high ? high : static_cast<int>(result.input);
    return result;
}

#ifdef TEST_LISTENER
static CCodaEnvironment environment;
CCodaEnvironment::~CCodaEnvironment() {}
static EAX30LISTENERPROPERTIES listenerInput;
static CENVIRONMENT expectedListener;
static const CENVIRONMENT* contextState;
static void* listenerArg;
static bool hasEnvironment;

void CCodaEnvironment::SetParams(const CENVIRONMENT& params)
{
    assert(this == &environment && &params == contextState);
    assert(!memcmp(&params,&expectedListener,sizeof(params)));
    event(1);
}
void CCodaEnvironment::Commit()
{
    assert(this == &environment && trace % 10 == 1);
    event(2);
}
static void prepareListener(CENVIRONMENT& original, EAX30LISTENERPROPERTIES& input, bool apply)
{
    memset(&input,0x37,sizeof(input));
    memset(&original,0x44,sizeof(original));
    expectedListener=original;
    if (!apply) return;
    const CVECTOR zero={0,0,0};
    expectedListener.vReflectionsPan=zero;
    expectedListener.vReverbPan=zero;
#define LEVEL(inField,outField,offset,low,high) { LevelPair x=sampleLevel(offset,low,high); input.inField=x.input; expectedListener.outField=x.expected; }
#define FLOAT(inField,outField,offset,low,high) { FloatPair x=sampleFloat(offset,low,high); input.inField=x.input; expectedListener.outField=x.expected; }
    LEVEL(lRoom,iLevel,1,-10000,0)
    LEVEL(lRoomHF,iLevelHF,2,-10000,0)
    LEVEL(lReflections,iReflections,3,-10000,1000)
    LEVEL(lReverb,iReverb,4,-10000,2000)
    FLOAT(flDecayTime,fDecayTime,0,0.1f,20.0f)
    FLOAT(flDecayHFRatio,fDecayHFRatio,1,0.1f,2.0f)
    FLOAT(flReflectionsDelay,fReflectionsDelay,2,0.0f,0.3f)
    FLOAT(flReverbDelay,fReverbDelay,3,0.0f,0.1f)
    FLOAT(flEnvironmentSize,fSize,4,0.1f,100.0f)
    FLOAT(flEnvironmentDiffusion,fDiffusion,5,0.0f,1.0f)
    FLOAT(flRoomRolloffFactor,fRolloff,6,0.0f,10.0f)
    FloatPair air=sampleFloat(7,-100.0f,0.0f);
    input.flAirAbsorptionHF=air.input;
    expectedListener.iAirAbsorptionHF=static_cast<int>(air.expected);
#undef LEVEL
#undef FLOAT
}
#endif

#ifdef TEST_SOURCE
CCodaSource::~CCodaSource() {}
CCoda2DSource::CCoda2DSource() {}
CCoda2DSource::~CCoda2DSource() {}
CCoda3DSource::~CCoda3DSource() {}
bool CCodaSource::Create(unsigned int) { assert(false); return false; }
bool CCodaSource::IsCreated()const { assert(false); return false; }
bool CCoda2DSource::Create(unsigned int) { assert(false); return false; }
static CCoda2DSource source2D;
static CCoda3DSource source3D;
static CCodaSource* expectedOwner;
bool CCodaSource::Is3D()const { assert(this==expectedOwner && this==&source2D); event(1); return false; }
bool CCoda3DSource::Is3D()const { assert(this==expectedOwner && this==&source3D); event(2); return true; }
static EAXSOURCE_tag voice, expectedVoice;
static int expectedDirect, expectedDirectHF;
static EAXGUID sourceGuid;
static unsigned sourceId, sourceSize;
static void* sourceData;
static _C3DSOURCEENVFX expectedFx;

void CCoda3DSource::SetDirect(int level) { assert(this==&source3D && level==expectedDirect); event(3); }
void CCoda3DSource::SetDirectHF(int level) { assert(this==&source3D && level==expectedDirectHF); event(4); }
void CCoda3DSource::SetEnvFxParams(const _C3DSOURCEENVFX& fx)
{
    assert(this==&source3D && !memcmp(&fx,&expectedFx,sizeof(fx))); event(5);
}
void CCoda2DSource::SetDirectLevel(int level) { assert(this==&source2D && level==expectedDirect); event(6); }
void CCoda2DSource::SetReverbLevel(int level) { assert(this==&source2D && level==expectedFx.iEnvironment); event(7); }
static void prepareSource(bool apply)
{
    memset(&voice,0x55,sizeof(voice));
    voice.CODA_hSource=expectedOwner;
    memset(&expectedFx,0,sizeof(expectedFx));
    EAX30BUFFERPROPERTIES& input=voice.EAX30BP;
#define LEVEL(inField,outField,offset) { LevelPair x=sampleLevel(offset,-10000,0); input.inField=x.input; outField=x.expected; }
#define FLOAT(inField,outField,offset,high) { FloatPair x=sampleFloat(offset,0.0f,high); input.inField=x.input; outField=x.expected; }
    LEVEL(lDirect,expectedDirect,0)
    LEVEL(lDirectHF,expectedDirectHF,1)
    LEVEL(lRoom,expectedFx.iEnvironment,2)
    LEVEL(lRoomHF,expectedFx.iEnvironmentHF,3)
    LEVEL(lObstruction,expectedFx.iObstruction,4)
    LEVEL(lOcclusion,expectedFx.iOcclusion,5)
    LEVEL(lExclusion,expectedFx.iExclusion,6)
    FLOAT(flObstructionLFRatio,expectedFx.fObstructionLFRatio,0,1.0f)
    FLOAT(flOcclusionLFRatio,expectedFx.fOcclusionLFRatio,1,1.0f)
    FLOAT(flRoomRolloffFactor,expectedFx.fRolloffFactor,2,10.0f)
    FLOAT(flAirAbsorptionFactor,expectedFx.fAirAbsorptionFactor,3,10.0f)
    FLOAT(flExclusionLFRatio,expectedFx.fExclusionLFRatio,4,1.0f)
#undef LEVEL
#undef FLOAT
    expectedVoice=voice;
    if(apply) expectedVoice.CODA_Environment=expectedFx;
}
#endif

#ifndef TEST_DISPATCH
// The SDK public Create member is the fixture entry into the two private methods.
// Both methods under test are supplied by separately compiled production objects.
int CCodaEAX::Create()
{
    ++cases;
    eventCount=trace=0;
#ifdef TEST_LISTENER
    if(listener) {
        m_pEnvFX=hasEnvironment ? &environment : 0;
        bool apply=hasEnvironment && listenerArg;
        prepareListener(m_EnvState,listenerInput,apply);
        EAX30LISTENERPROPERTIES inputBefore=listenerInput;
        contextState=&m_EnvState;
        int value=SetCODAListenerProperty(listenerArg);
        assert(!memcmp(&inputBefore,&listenerInput,sizeof(inputBefore)));
        assert(!memcmp(&m_EnvState,&expectedListener,sizeof(m_EnvState)));
        assert(value==static_cast<int>(apply) && trace==(apply?12u:0u));
        return value;
    }
#endif
#ifdef TEST_SOURCE
    bool apply=expectedOwner && sourceGuid==EAX3B && (!sourceId || sourceData);
    prepareSource(apply);
    int value=SetCODASourceProperty(static_cast<unsigned int>(reinterpret_cast<size_t>(&voice)),sourceGuid,sourceId,sourceData,sourceSize);
    assert(!memcmp(&voice,&expectedVoice,sizeof(voice)));
    assert(value==static_cast<int>(apply));
    assert(trace==(apply ? (expectedOwner==&source3D ? 22345u:11617u) : 0u));
    return value;
#else
    assert(false); return 0;
#endif
}

int main()
{
    CCodaEAX manager;
#ifdef TEST_LISTENER
    listener=true;
    for(seed=0;seed<99;++seed)
        for(unsigned mode=0;mode<4;++mode) {
            hasEnvironment=(mode&1)!=0;
            listenerArg=(mode&2) ? &listenerInput : 0;
            manager.Create();
        }
#endif
#ifdef TEST_SOURCE
    listener=false;
    const EAXGUID guids[]={NONE,EAX2B,EAX3B,EAX4S,EAX3L,EAX4CTX};
    for(seed=0;seed<99;++seed)
        for(unsigned owner=0;owner<3;++owner)
            for(unsigned g=0;g<sizeof(guids)/sizeof(guids[0]);++g)
                for(unsigned mode=0;mode<8;++mode) {
                    expectedOwner=owner==0 ? 0 : owner==1 ? static_cast<CCodaSource*>(&source2D) : static_cast<CCodaSource*>(&source3D);
                    sourceGuid=guids[g];
                    sourceId=(mode&1)?0xffffffffu:0;
                    unsigned dataValue=0x1badc0de;
                    sourceData=(mode&2) ? &dataValue : 0;
                    sourceSize=(mode&4) ? 0xffffffffu : 0;
                    manager.Create();
                    assert(dataValue==0x1badc0de);
                }
#endif
#if defined(TEST_LISTENER) && defined(TEST_SOURCE)
    printf("EAX properties PASS %u scenarios\n",cases);
#elif defined(TEST_LISTENER)
    printf("00c4e3c0_TEST PASS %u scenarios\n",cases);
#else
    printf("00c4ea30_TEST PASS %u scenarios\n",cases);
#endif
    return 0;
}

#endif
