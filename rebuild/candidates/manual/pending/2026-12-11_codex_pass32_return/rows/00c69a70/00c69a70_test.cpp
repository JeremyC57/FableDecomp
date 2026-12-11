#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CREATECOMPONENTS
#define FABLE_RETAIL_CFLOATCYCLICBUFFER_ACCESSORS
#define FABLE_RETAIL_CFLOATCYCLICBUFFER_CREATE
#define FABLE_RETAIL_CFLOATCYCLICBUFFER_CLEAR
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CFLOATREFLECTION_CREATE
#define FABLE_RETAIL_CFLOATSHORTREVERB_CREATE
#define FABLE_RETAIL_CFLOATLONGREVERB_CREATE
#define FABLE_RETAIL_CFLOATECHO_CREATE
#define FABLE_RETAIL_CFLOATPITCH_CREATE
#define FABLE_RETAIL_CFLOATDIFFUSER_CREATE
#include "engine/CFloatReverbDspEngine.h"
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00c69a70.cpp"
#endif

CReverbDspProcessor::CReverbDspProcessor() {}
CFloatFilter::CFloatFilter() {}
CReverbDspProcessor::~CReverbDspProcessor() {}
CReverbConstants::~CReverbConstants() {}
CFloatReverbConstants::~CFloatReverbConstants() {}
CFloatFilter::~CFloatFilter() {}
CFloatShortReverbModule::~CFloatShortReverbModule() {}
CFloatShortReverb::~CFloatShortReverb() {}
CFloatLongReverbModule::~CFloatLongReverbModule() {}
CFloatLongReverb::~CFloatLongReverb() {}
CFloatPitch::~CFloatPitch() {}
CFloatReflection::~CFloatReflection() {}
CFloatEcho::~CFloatEcho() {}
CFloatAllpassSection::~CFloatAllpassSection() {}
CFloatDiffuser::~CFloatDiffuser() {}
CReverbDspEngine::~CReverbDspEngine() {}
CFloatReverbDspEngine::~CFloatReverbDspEngine() {}
void CReverbDspEngine::Clear() {}
void CFloatReverbDspEngine::Clear() {}
void CReverbDspEngine::Commit(void*, bool) { assert(false); }
bool CReverbDspEngine::Process(void*, bool, void**, unsigned int) { assert(false); return false; }
bool CFloatReverbDspEngine::ProcessReverb(void*, bool, void**, unsigned int) { assert(false); return false; }

static float arena[1024];
static float* first;
static unsigned int used;
static int initialBytes;
#ifdef TEST_CALLER
static unsigned int component, clears;
static void take(void*& cursor, int* bytes) {
    assert(cursor == (first ? first + used + component : 0));
    assert(*bytes == (int)((used + component) * sizeof(float)));
    if (cursor) cursor = static_cast<float*>(cursor) + 1;
    *bytes += sizeof(float);
    ++component;
}
void CFloatFilter::Clear() { ++clears; }
void CFloatReflection::Create(unsigned int n, void*& p, int* b, int token) {
    assert(n==9728 && component<4 && token==(int)component+1); take(p,b);
}
void CFloatShortReverb::Create(unsigned int n,const CFloatShortReverbConstants*,void*& p,int* b,int& token) {
    assert(n==2 && token==5 && component==4); take(p,b);
}
void CFloatLongReverb::Create(CReverbConstants*,void*& p,int* b,int& token) {
    assert(token==5 && component==5); take(p,b);
}
void CFloatEcho::Create(unsigned int rate,void*& p,int* b,int token) {
    assert(rate==48000 && token==5 && component==6); take(p,b);
}
void CFloatPitch::Create(unsigned int rate,void*& p,int* b,int token) {
    assert(rate==48000 && token==6 && component==7); take(p,b);
}
void CFloatDiffuser::Create(unsigned int rate,void*& p,int* b) {
    assert(rate==48000 && component==8); take(p,b);
}
#endif

bool CFloatReverbDspEngine::Create(CFloatReverbConstants* constants) {
    unsigned int a = 4*((constants->m_uiMaxReflectionsInputSamples+3)/4);
    unsigned int b = 4*((constants->m_uiMaxShortReverbInputSamples+constants->m_uiMaxLongReverbInputSamples+3)/4);
    used = a+b+128;
    assert(used < 1000);
    void* cursor = first;
    int bytes=initialBytes;
    m_reflectionsInputBuffer.Create(arena+1, 22);
    m_reflectionsInputBuffer.SetWriteCursor(8);
    m_reverbBuffer.Create(arena+2, 23);
    m_reverbBuffer.SetWriteCursor(9);
    m_pfLongRvbXfeed=arena+3;
#ifdef TEST_CALLER
    component=clears=0;
    CreateComponents(constants,cursor,&bytes);
    assert(component==9 && clears==2 && bytes==(int)((used+9)*sizeof(float)));
#else
    CreateReverbBuffers(constants,cursor,&bytes);
    assert(bytes==initialBytes+(int)(used*sizeof(float)));
    assert(cursor==(first ? first+used : 0));
#endif
    assert(m_reflectionsInputBuffer.m_pBase==(first ? first : arena+1));
    assert(m_reverbBuffer.m_pBase==(first ? first+a : arena+2));
    assert(m_reflectionsInputBuffer.GetLength()==(first ? a : 22));
    assert(m_reverbBuffer.GetLength()==(first ? b : 23));
    assert(m_reflectionsInputBuffer.GetWriteCursor()==(first ? 0u : 8u));
    assert(m_reverbBuffer.GetWriteCursor()==(first ? 0u : 9u));
    assert(m_pfLongRvbXfeed==(first ? first+a+b : arena+3));
    for(unsigned int k=0;k<1024;++k) {
        float expected=(first && arena+k>=first && arena+k<first+used) ? 0.0f : -3.25f;
        assert(memcmp(&expected,arena+k,sizeof(float))==0);
    }
    return true;
}
int main() {
    CFloatReverbDspEngine engine;
    CFloatReverbConstants config;
    config.m_uiSamplesPerSecond=48000;
    config.m_uiNumOutputs=2;
    const unsigned int lengths[]={0,1,2,3,4,5,7,8,15,63,129};
    unsigned int cases=0;
    for(unsigned int i=0;i<11;++i) for(unsigned int j=0;j<11;++j)
        for(unsigned int k=0;k<11;++k) for(unsigned int mode=0;mode<3;++mode) {
            config.m_uiMaxReflectionsInputSamples=lengths[i];
            config.m_uiMaxShortReverbInputSamples=lengths[j];
            config.m_uiMaxLongReverbInputSamples=lengths[k];
            first=mode ? arena+mode+2 : 0;
            initialBytes=(int)i-(int)k;
            for(unsigned int n=0;n<1024;++n) arena[n]=-3.25f;
            assert(engine.Create(&config));
            ++cases;
        }
    printf("%u cases\n",cases);
    puts("00c69a70_TEST PASS");
    return 0;
}
