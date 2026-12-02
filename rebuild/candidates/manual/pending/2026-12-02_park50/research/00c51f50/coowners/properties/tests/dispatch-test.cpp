#define TEST_LISTENER
#define TEST_SOURCE
#define TEST_DISPATCH
#include "PropertyFixture.inc"
extern "C" const GUID DSPROPSETID_EAX30_ListenerProperties = { 0xa8fa6882u, 0xb476, 0x11d3, {0xbd,0xb9,0,0xc0,0xf0,0x2d,0xdf,0x87} };
extern "C" const GUID DSPROPSETID_EAX30_BufferProperties = { 0xa8fa6881u, 0xb476, 0x11d3, {0xbd,0xb9,0,0xc0,0xf0,0x2d,0xdf,0x87} };
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot0={0xc4d79f1e,0xf1ac,0x436b,{0xa8,0x1d,0xa7,0x38,0xe7,0x4,0x54,0x69}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot1={0x8c00e96,0x74be,0x4491,{0x93,0xaa,0xe8,0xad,0x35,0xa4,0x91,0x17}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot2={0x1d433b88,0xf0f6,0x4637,{0x91,0x9f,0x60,0xe7,0xe0,0x6b,0x5e,0xdd}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot3={0xefff08ea,0xc7d8,0x44ab,{0x93,0xad,0x6d,0xbd,0x5f,0x91,0x0,0x64}};
extern "C" const GUID EAXPROPERTYID_EAX40_Context = { 0x1d4870adu, 0xdef, 0x43c0, {0xa4, 0xc, 0x52, 0x36, 0x32, 0x29, 0x63, 0x42} };
extern "C" const GUID EAXPROPERTYID_EAX40_Source = { 0x1b86b823u, 0x22df, 0x4eae, {0x8b, 0x3c, 0x12, 0x78, 0xce, 0x54, 0x42, 0x27} };
static bool defer, change;
int CCodaEAX::Create()
{
    ++cases;
    eventCount=trace=0;
    m_pEnvFX=hasEnvironment ? &environment : 0;
    bool listenerApplies = hasEnvironment && !defer && (listener || change);
    prepareListener(m_EnvState,listenerInput,listenerApplies);
    contextState=&m_EnvState;
    unsigned id = (defer ? 0x80000000u : 0u) | 1u;
    unsigned expectedTrace=0;
    int status;
    if (listener) {
        memset(&m_EAX3State,0x28,sizeof(m_EAX3State));
        status=EAXSet(&DSPROPSETID_EAX30_ListenerProperties,id,0,&listenerInput,sizeof(listenerInput));
        assert(!memcmp(&m_EAX3State,&listenerInput,sizeof(listenerInput)));
    } else {
        m_EAX3State=listenerInput;
        bool sourceApplies = expectedOwner && !defer && change;
        prepareSource(sourceApplies);
        EAX30BUFFERPROPERTIES input=voice.EAX30BP;
        if (change) voice.EAX30BP.ulFlags ^= 1;
        status=EAXSet(&DSPROPSETID_EAX30_BufferProperties,id,&voice,&input,sizeof(input));
        assert(!memcmp(&voice,&expectedVoice,sizeof(voice)));
        if (sourceApplies) expectedTrace=(expectedOwner==&source3D ? 22345u : 11617u);
    }
    if(listenerApplies) expectedTrace=expectedTrace*100+12;
    assert(status==0 && trace==expectedTrace);
    assert(!memcmp(&m_EnvState,&expectedListener,sizeof(expectedListener)));
    return status;
}

int main()
{
    CCodaEAX context;
    for(seed=0;seed<99;++seed)
        for(unsigned kind=0;kind<4;++kind)
            for(unsigned mode=0;mode<8;++mode) {
                listener=kind==0;
                expectedOwner=kind<=1?0:kind==2?static_cast<CCodaSource*>(&source2D):static_cast<CCodaSource*>(&source3D);
                hasEnvironment=(mode&1)!=0; defer=(mode&2)!=0; change=(mode&4)!=0;
                context.Create();
            }
    printf("EAX dispatch and properties PASS %u scenarios\n",cases);
}
