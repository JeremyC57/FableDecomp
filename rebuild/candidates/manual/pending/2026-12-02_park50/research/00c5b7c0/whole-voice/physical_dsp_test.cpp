// 00c5b7c0 CSalSwBaseVoice::Update
// Leaf: ?Update@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_SAL_SW_BASE_VOICE_UPDATE_INLINES_PASS30
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALSW2D_CALCPARAMS_PASS29
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSWFILTER_VOICE_PORT30
#include "engine/CSalSwBaseVoice.h"
#include "engine/CCodaSource.h"
#include "engine/CodaCaps.h"
#include "engine/CSalPlatform.h"
#include "engine/CCodaEAX.h"
#include "engine/CSalOpenALReverb.h"
#include "engine/CSalBuffer.h"
#include "engine/CodaPCM.h"
#include <string.h>

#include <cassert>
#include <cstring>
#include <cstdlib>
#include <cstdio>
CCodaObjectBase::~CCodaObjectBase() {}
CCodaObject::~CCodaObject() {}
CCodaSource::~CCodaSource() {}
bool CCodaSource::Is3D() const { return 0; }
bool CCodaSource::IsCreated() const { return 0; }
int CSalVoice::Create(const CCodaSource *) { return 0; }
int CSalVoice::SetBuffer(const CCodaSource *) { return 0; }
void CSalVoice::Release() {}
bool CSalVoice::IsSoftware() const { return 0; }
bool CSalVoice::Is3D() const { return 0; }
bool CSalVoice::IsCreated() const { return 0; }
unsigned int CSalVoice::PlayBuffer(const CCodaSource *) { return 0; }
unsigned int CSalVoice::PlayQueue(CCodaSource *,CREFTIME ) { return 0; }
unsigned int CSalVoice::Update(CCodaSource *,CREFTIME ) { return 0; }
unsigned int CSalVoice::Resume(CREFTIME ) { return 0; }
bool CSalVoice::Stop(CREFTIME ) { return 0; }
void CSalVoice::ReleaseEnvelopes(CREFTIME ) {}
unsigned int CSalVoice::GetPlayCursor() const { return 0; }
void CSalVoice::SetPlayCursor(unsigned int ) {}
int CSalVoice::EAXSet(const _GUID *,int ,void * ,int ) { return 0; }
int CSalVoice::EAXGet(const _GUID *,int ,void * ,int ) { return 0; }
CSalVoice::~CSalVoice() {}
CSalBaseVoice::~CSalBaseVoice() {}
bool CSalBaseVoice::IsCreated() const { return 0; }
int CSalBaseVoice::Create(const CCodaSource *) { return 0; }
int CSalBaseVoice::SetBuffer(const CCodaSource *) { return 0; }
void CSalBaseVoice::Release() {}
unsigned int CSalBaseVoice::PlayBuffer(const CCodaSource *) { return 0; }
unsigned int CSalBaseVoice::Resume(CREFTIME ) { return 0; }
void CSalBaseVoice::ReleaseEnvelopes(CREFTIME ) {}
int CSalBaseVoice::EAXSet(const _GUID *,int ,void * ,int ) { return 0; }
int CSalBaseVoice::EAXGet(const _GUID *,int ,void * ,int ) { return 0; }
void CSalBaseVoice::InitPlay() {}
void CSalBaseVoice::SetPlayBuffer(const CSalBuffer &,bool ) {}
CSalSwBaseVoice::~CSalSwBaseVoice() {}
bool CSalSwBaseVoice::IsSoftware() const { return 0; }
int CSalSwBaseVoice::Create(const CCodaSource *) { return 0; }
void CSalSwBaseVoice::Release() {}
unsigned int CSalSwBaseVoice::PlayQueue(CCodaSource *,CREFTIME ) { return 0; }
unsigned int CSalSwBaseVoice::GetPlayCursor() const { return 0; }
void CSalSwBaseVoice::SetPlayCursor(unsigned int ) {}
void CSalSwBaseVoice::InitPlay() {}
void CSalSwBaseVoice::SetPlayBuffer(const CSalBuffer &,bool ) {}
unsigned int CSalSwBaseVoice::GetPlatformObjectSize() { return 0; }
unsigned int CSalSwBaseVoice::GetPlatformBufferLoopStart() { return 0; }
unsigned int CSalSwBaseVoice::GetPlatformBufferEnd() { return 0; }
unsigned int CSalSwBaseVoice::InitParams(const CCodaSource *,const CODASOURCE &) { return 0; }
void CSalSwBaseVoice::ConvertFormat(CSalSwBuffer &,const void *,unsigned int ,unsigned int ) {}
void CSalSwBaseVoice::MixReverbInput(CSalReverb *,CSalSwBuffer &,unsigned int ) {}
void CSalSwBaseVoice::MixChannel(CSalSwBuffer &,unsigned int ,unsigned int ) {}
CSalSwBuffer::~CSalSwBuffer(){}
extern "C" void __cdecl CodaFree(void* p){std::free(p);}
static unsigned mode, filterMask, premix, bufferCallback, channels, stereo, releasing;
static unsigned silence, samples, nextCalls, stops, mixes, callbacks, copies, clears, lowPass, equalise, usedProcess, filteredLeft, filteredRight;
static short processAudio[512], playAudio[512], mixAudio[512];
static CSalSwBuffer mixer;
static CSalBuffer descriptorOwner;
static CCodaSource* activeSource;
static const CREFTIME now = 0x100000011LL;

static void FABLE_STDCALL onPreMix(void* source, const _CBUFFERDESC* desc, int context) {
    assert(source == activeSource && context == 0 && desc);
    assert(desc->ffFormat == C_FORMAT_INT16 && desc->nSamplesPerSec == 44100);
    assert(desc->nChannels == channels && desc->cbSize == 256 * channels);
    assert(desc->pvData == processAudio && !desc->cbLoopStart && !desc->cbLoopEnd);
    ++callbacks;
}
static void FABLE_STDCALL onBuffer(void*, void*, const _CBUFFERDESC*, void**) { std::abort(); }

CCodaContext CODA;
_CCAPS g_SalCaps;
CSalPlatform* g_pSal = 0;
CSalSwBuffer CSalSwBaseVoice::m_ProcessBuffer;
CSalOpenALBuffer::CSalOpenALBuffer() {}
CSalOpenALBuffer::~CSalOpenALBuffer() {}
void CCodaSource::Release() {}
bool CCodaSource::Create(unsigned int) {
    m_ffCaps = 0;
    m_ffStatus = stereo ? 0x10000 : 0;
    m_pfnPreMixCallback = premix ? &onPreMix : 0;
    m_pfnBufferCallback = bufferCallback ? &onBuffer : 0;
    return true;
}
const _CBUFFERDESC& CSalBufferBase::GetDesc() const {
    static _CBUFFERDESC desc;
    desc.ffFormat = C_FORMAT_INT16;
    desc.nChannels = 1;
    desc.pvData = 0;
    return desc;
}
void CSalSwBuffer::Add(unsigned int role) {
    m_pvBuffer = role == 1 ? playAudio : role == 2 ? processAudio : mixAudio;
    m_nObjects = 128; m_cbObjectSize = 2; m_nChannels = channels;
    m_ReadCursor = m_WriteCursor = 0; m_nValid = mode == 6 && role == 1 ? 20 : 256;
    if (mode == 4 && role == 1) m_pvBuffer = 0;
}
struct FilterState {
    float current[3], target[3], band, low;
    unsigned int ramp;
};
static CSalSwFilter referenceFilter[2];
static short referenceAudio[512];
static void prepareFilters(CSalSwFilter* production) {
    for (unsigned channel = 0; channel < 2; ++channel) {
        FilterState state = {{0.25f,0.5f,1.0f},{0.5f,0.25f,-0.5f},4,-6,0};
        if (mode & 1) std::memcpy(state.target,state.current,sizeof(state.current));
        state.ramp = (mode + channel) % 8;
        assert(sizeof(state) == sizeof(CSalSwFilter));
        std::memcpy(&production[channel], &state, sizeof(state));
        std::memcpy(&referenceFilter[channel], &state, sizeof(state));
    }
    for (unsigned i = 0; i < 512; ++i) processAudio[i] = referenceAudio[i] = static_cast<short>((int(i % 17)-8)*1200+mode);
}

void CSalSwBaseVoice::CalcParams(const CCodaSource* source, CREFTIME time) {
    assert(source == activeSource && time == now);
    prepareFilters(m_Filter);
    m_PlayBuffer.Add(1); m_ProcessBuffer.Add(2); mixer.Add(3);
    m_pcBuffer = &descriptorOwner; m_pMixBuffer = &mixer; m_BufferDesc.nChannels = 1;
    m_rtBufferPlay = now + (mode == 5 ? 18 : 0); m_rtStop = now + 37;
    m_nHistorySamples = mode == 2 ? 3 : 0;
    m_nRunOutFrames = mode == 4 ? 1 : 0;
    m_uiSrcRate = mode == 3 ? 0x1001 : 0x1000; m_uiSrcCount = 0;
    m_ffStatus = filterMask | (releasing ? 0x20 : 0);
    m_ffParams = mode == 1 ? 0x100 : mode == 7 ? 0x80 : 0;
}
bool CSalSwBaseVoice::Stop(CREFTIME time) {
    assert(mode == 7 && time == 0); m_ffParams = 0x100; ++stops; return true;
}
void CSalSwBaseVoice::ProcessSilence(unsigned int count) { assert(count <= 128); silence += count; }
unsigned int CSalSwBaseVoice::ProcessSamples(CCodaSource* source, bool hasBuffer, unsigned int count) {
    assert(source == activeSource && hasBuffer && count && count <= 128);
    unsigned int emitted = count > 31 ? 31 : count;
    samples += emitted; return emitted;
}
void CSalSwBaseVoice::SetNextPlayBuffer(CCodaSource* source) {
    assert(source == activeSource);
    if (mode == 5 && silence == 18) m_rtBufferPlay = now;
    ++nextCalls;
}
void CSalSwBuffer::CopyChannel(unsigned int to, unsigned int from) {
    assert(GetBuffer() == processAudio && from == 0 && to == copies + 1); ++copies;
}
void CSalSwFilter::ClearHistory() { ++clears; }
void CSalSwBaseVoice::Mix(CSalSwBuffer& buffer, unsigned int nChannels, bool reverb) {
    assert(nChannels == (premix ? channels : 1) && !reverb);
    assert(buffer.GetBuffer() == playAudio || buffer.GetBuffer() == processAudio);
    usedProcess = buffer.GetBuffer() == processAudio; ++mixes;
}
void CSalSwBaseVoice::StartRunOut(CREFTIME) { std::abort(); }

int main() {
    unsigned cases = 0;
    g_SalCaps.SWMixer.nFrameStepSamples = 8; g_SalCaps.RefTimeTicksPerSec = 44100; g_SalCaps.SWMixer.nSamplesPerSec = 44100;
    for (mode = 0; mode < 8; ++mode)
    for (unsigned mask = 0; mask < 16; ++mask)
    for (stereo = 0; stereo < 2; ++stereo)
    for (premix = 0; premix < 2; ++premix)
    for (bufferCallback = 0; bufferCallback < 2; ++bufferCallback)
    for (channels = 1; channels <= 3; ++channels)
    for (releasing = 0; releasing < 2; ++releasing) {
        filterMask = mask << 17;
        silence = samples = nextCalls = stops = mixes = callbacks = copies = clears = 0;
        lowPass = equalise = filteredLeft = filteredRight = usedProcess = 0;
        CCodaSource source; CSalSwBaseVoice voice;
        activeSource = &source; source.Create(0);
        unsigned int result = voice.Update(&source, now);
        bool stopped = mode == 1, exhausted = mode == 4, stopping = mode == 7;
        bool render = mask || premix || bufferCallback || mode == 2 || mode == 3 || mode == 5 || mode == 6;
        assert(usedProcess == (stopped || exhausted || render || stopping));
        assert(stops == (stopping ? 1u : 0u) && nextCalls >= 1 && mixes == 1);
        assert(callbacks == premix && copies == (premix ? channels - 1 : 0));
        unsigned returned = premix ? C_MIXING : 0;
        if (!exhausted) returned |= stopped || stopping ? C_STOPPED : releasing ? C_RELEASING : C_PLAYING;
        assert(result == returned);
        if (stopped || exhausted) assert(silence == 128 && samples == 0);
        else if (stopping) assert(silence + samples == (render ? 128 : 91));
        else if (mode == 5) assert(silence == 18 && samples == 110);
        else if (render) assert(silence == 0 && samples == 128);
        else assert(silence == 0 && samples == 0);
        assert(clears == (stopped && mask ? 2u : 0u));
        if (!stopped) {
            if (stereo) {
                for (unsigned ch = 0; ch < 2; ++ch) {
                    if ((mask & (ch ? 12 : 3)) == 0) continue;
                    short* input = referenceAudio + ch * 128;
                    if (mask & 5) referenceFilter[ch].ProcessLP(input,128);
                    else referenceFilter[ch].ProcessEQ(input,128);
                }
            } else {
                if (mask & 5) referenceFilter[0].ProcessLP(referenceAudio,128);
                if (mask & 10) referenceFilter[1].ProcessEQ(referenceAudio,128);
            }
        }
        assert(std::memcmp(processAudio,referenceAudio,sizeof(referenceAudio)) == 0);
        ++cases;
    }
    std::printf("00c5b7c0_DSP_JOINT PASS %u\n", cases);
    return 0;
}
