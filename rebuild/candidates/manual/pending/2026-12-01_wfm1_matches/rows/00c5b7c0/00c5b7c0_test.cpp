#include <stddef.h>
#include <stdio.h>
#include <string.h>
#ifdef _MSC_VER
typedef __int64 CREFTIME;
#else
typedef long long CREFTIME;
#endif
static unsigned failures;
static void check(bool passed,const char* name) {
    if(!passed && failures++ < 5) printf("failure %s\n",name);
}
struct _CBUFFERDESC { unsigned ffFormat,nChannels,nSamplesPerSec,cbSize,cbLoopStart,cbLoopEnd; void* pvData; };
typedef void (*CDATACALLBACK)(void*,const _CBUFFERDESC*,int);
struct CSalBufferBase {
    _CBUFFERDESC descriptor;
    const _CBUFFERDESC& GetDesc() const { return descriptor; }
};
struct CSalSwBuffer {
    void* data; unsigned valid,objects,bytes,channels,copies;
    CSalSwBuffer() : data(0),valid(0),objects(0),bytes(0),channels(0),copies(0) {}
    bool IsCreated() const { return data!=0; }
    bool IsValid() const { return IsCreated() && valid!=0; }
    unsigned GetNumObjects() const { return objects; }
    unsigned GetObjectSize() const { return bytes; }
    unsigned GetNumChannels() const { return channels; }
    unsigned GetNumValid() const { return valid; }
    void* GetBuffer() const { return data; }
    void CopyChannel(unsigned to,unsigned from){check(from==0 && to==copies+1,"channel order"); ++copies;}
};
struct CCodaSource {
    bool stereo; unsigned caps; bool bufferCallback;
    CDATACALLBACK callback;
    CCodaSource() : stereo(false),caps(0),bufferCallback(false),callback(0) {}
    bool IsStereoFilter() const { return stereo; }
    unsigned GetCaps() const { return caps; }
    void* GetBufferCallback() { return bufferCallback?this:0; }
    CDATACALLBACK GetPreMixCallback() const { return callback; }
};
struct CCodaEAX {bool hardware; bool IsHardwareEAX(){return hardware;}};
struct CCodaContext {CCodaEAX* eax; CCodaEAX* GetEAX(){return eax;}} CODA;
struct CSalReverb {bool active; bool IsActive() const {return active;}};
struct CSalPlatform {CSalReverb* reverb; CSalReverb* GetReverb(){return reverb;}} platform;
static CSalPlatform* g_pSal=&platform;
struct RuntimeCaps {CREFTIME RefTimeTicksPerSec; struct {unsigned nSamplesPerSec;} SWMixer;} g_SalCaps;
struct Filter {
    unsigned cleared,lp,eq; short* last;
    Filter():cleared(0),lp(0),eq(0),last(0){}
    void ClearHistory(){++cleared;}
    void ProcessLP(short* p,unsigned n){check(n==128,"LP frames");last=p;++lp;}
    void ProcessEQ(short* p,unsigned n){check(n==128,"EQ frames");last=p;++eq;}
};
class CSalSwBaseVoice {
public:
    CCodaSource source; CSalBufferBase buffer; CSalBufferBase* m_pcBuffer; _CBUFFERDESC m_BufferDesc;
    static CSalSwBuffer m_ProcessBuffer;
    CSalSwBuffer m_PlayBuffer,mixBuffer; CSalSwBuffer *m_pMixBuffer;
    Filter m_Filter[2]; unsigned m_nRunOutFrames,m_ffStatus,m_ffParams;
    CREFTIME m_rtBufferPlay,m_rtStop; bool history,resampling;
    bool willDrain,observedReverb,usedProcess; unsigned chunks,next,clear,stops,runout,mixes,silence,rendered,nMixChannels,quantum;
    CSalSwBaseVoice() : m_pcBuffer(&buffer),m_pMixBuffer(&mixBuffer),m_nRunOutFrames(0),m_ffStatus(0),m_ffParams(0),m_rtBufferPlay(0),m_rtStop(0),history(false),resampling(false),willDrain(false),observedReverb(false),usedProcess(false),chunks(0),next(0),clear(0),stops(0),runout(0),mixes(0),silence(0),rendered(0),nMixChannels(0),quantum(128) {
        memset(&m_BufferDesc,0,sizeof(m_BufferDesc)); memset(&buffer.descriptor,0,sizeof(buffer.descriptor));
    }
    bool IsRunningOut() const { return m_nRunOutFrames != 0; }
    bool IsStopped()const{return (m_ffParams&0x100)!=0||(!m_PlayBuffer.IsCreated()&&!m_nRunOutFrames);}
    bool IsStopping()const{return (m_ffParams&0x80)!=0;}
    bool IsReleasingEnvelopes()const{return (m_ffStatus&0x20)!=0;}
    bool IsFiltering()const{return (m_ffStatus&0x1e0000)!=0;}
    bool IsLPFiltering()const{return (m_ffStatus&0xa0000)!=0;}
    bool IsEQFiltering()const{return (m_ffStatus&0x140000)!=0;}
    bool IsSrcActive()const{return resampling;}
    bool IsHistory()const{return history;}
    bool IsFormatConverted()const;
    bool IsStereoFiltering(const CCodaSource*)const;
    void StereoFilter(short*,unsigned,unsigned);
    void CalcParams(CCodaSource* p,CREFTIME){check(p==&source,"source");}
    void ProcessSilence(unsigned n){++clear;silence+=n;}
    unsigned ProcessSamples(CCodaSource* p,bool playing,unsigned n) {
        check(p==&source && (playing||history),"sample source");
        if(n>quantum)n=quantum;
        ++chunks;rendered+=n;return n;
    }
    void SetNextPlayBuffer(CCodaSource* p){check(p==&source,"advance source"); ++next;if(willDrain && mixes)m_PlayBuffer.data=0;}
    void Stop(CREFTIME t){check(t==0,"stop time"); ++stops;m_ffParams|=0x100;m_ffParams&=~0x80;}
    void StartRunOut(CREFTIME){++runout;m_nRunOutFrames=0;}
    void Mix(CSalSwBuffer& b,unsigned n,bool reverb) {++mixes;usedProcess=&b==&m_ProcessBuffer;observedReverb=reverb;nMixChannels=n;}
    unsigned Update(CCodaSource*,CREFTIME);
};
CSalSwBuffer CSalSwBaseVoice::m_ProcessBuffer;

enum {C_FORMAT_INT16=1,C_CAPS_REVERB=0x80,C_CAPS_EAX=0x2000,C_PLAYING=2,C_RELEASING=4,C_STOPPED=8,C_MIXING=0x200};
inline bool CSalSwBaseVoice::IsStereoFiltering(const CCodaSource* pcSource) const {
    return IsFiltering() && pcSource->IsStereoFilter() ? 1 : 0;
}
bool CSalSwBaseVoice::IsFormatConverted() const {
    const _CBUFFERDESC& desc=m_pcBuffer->GetDesc();
    return (desc.ffFormat == C_FORMAT_INT16 && desc.nChannels <= 1 && 0 == ((size_t)desc.pvData % 16)) ? 0 : 1;
}

void CSalSwBaseVoice::StereoFilter(short* psData, unsigned int nSamples, unsigned int nChannel)
{
    bool bFilterActive;
    switch (nChannel) {
    case 0: bFilterActive = (m_ffStatus & 0x60000) != 0; break;
    case 1: bFilterActive = (m_ffStatus & 0x180000) != 0; break;
    default: bFilterActive = false; break;
    }
    if (bFilterActive) {
        if (IsLPFiltering()) {
            m_Filter[nChannel].ProcessLP(psData, nSamples);
        } else {
            m_Filter[nChannel].ProcessEQ(psData, nSamples);
        }
    }
}

enum { SWV_FRAME_SAMPLES = 128 };

unsigned int CSalSwBaseVoice::Update(CCodaSource* pSource, CREFTIME time)
{
    bool bBufferCallback = pSource->GetBufferCallback() != 0;
    bool bPreMixCallback = pSource->GetPreMixCallback() != 0;
    CalcParams(pSource, time);
    bool bStopped = IsStopped();
    bool bProcess = (IsHistory() || IsFiltering() || IsSrcActive() || bPreMixCallback) ? 1 : 0;
    unsigned int nSamples;
    unsigned int nPlayed = 0;
    unsigned int ffRet = 0;
    while (nPlayed < SWV_FRAME_SAMPLES) {
        nSamples = SWV_FRAME_SAMPLES - nPlayed;
        if (IsStopped() || (IsRunningOut() && !IsHistory())) {
            bProcess = true;
            ProcessSilence(nSamples);
            break;
        }
        bool bPlayBuffer;
        if (IsRunningOut() || !m_PlayBuffer.IsValid())
            bPlayBuffer = false;
        else {
            bPlayBuffer = true;
            if (m_rtBufferPlay > time) {
                unsigned int nSilent = (unsigned int)((m_rtBufferPlay - time) * 44100 / g_SalCaps.RefTimeTicksPerSec) - nPlayed;
                if (nSilent) {
                    bProcess = true;
                    bPlayBuffer = false;
                    if (nSamples > nSilent)
                        nSamples = nSilent;
                }
            }
        }
        if (IsStopping() && m_rtStop <= time + (g_SalCaps.RefTimeTicksPerSec * (nPlayed + nSamples) / 44100)) {
            if (bPlayBuffer)
                nSamples = (unsigned int)((m_rtStop - time) * 44100 / g_SalCaps.RefTimeTicksPerSec) - nPlayed;
            Stop(0);
        }
        if (bPlayBuffer) {
            if (IsFormatConverted() || m_PlayBuffer.GetNumValid() <= nSamples || bBufferCallback)
                bProcess = true;
        } else
            bProcess = true;
        if (bProcess) {
            if (bPlayBuffer || IsHistory())
                nSamples = ProcessSamples(pSource, bPlayBuffer, nSamples);
            else
                ProcessSilence(nSamples);
            SetNextPlayBuffer(pSource);
        }
        nPlayed += nSamples;
    }
    if (IsFiltering()) {
        if (bStopped) {
            m_Filter[0].ClearHistory();
            m_Filter[1].ClearHistory();
        } else {
            short* psData = (short*)m_ProcessBuffer.GetBuffer();
            if (IsStereoFiltering(pSource)) {
                StereoFilter(psData, SWV_FRAME_SAMPLES, 0);
                psData += SWV_FRAME_SAMPLES;
                StereoFilter(psData, SWV_FRAME_SAMPLES, 1);
            } else {
                if (IsLPFiltering())
                    m_Filter[0].ProcessLP(psData, SWV_FRAME_SAMPLES);
                if (IsEQFiltering())
                    m_Filter[1].ProcessEQ(psData, SWV_FRAME_SAMPLES);
            }
        }
    }
    unsigned int nChannels;
    if (bPreMixCallback) {
        _CBUFFERDESC desc;
        CDATACALLBACK pfnCallback = pSource->GetPreMixCallback();
        nChannels = m_pMixBuffer->GetNumChannels();
        if (m_BufferDesc.nChannels == 1 && nChannels > 1)
            for (unsigned int nChannel = 1; nChannel < nChannels; ++nChannel)
                m_ProcessBuffer.CopyChannel(nChannel, 0);
        desc.ffFormat = C_FORMAT_INT16;
        desc.nChannels = m_pMixBuffer->GetNumChannels();
        desc.nSamplesPerSec = g_SalCaps.SWMixer.nSamplesPerSec;
        desc.cbSize = m_ProcessBuffer.GetNumObjects() * m_ProcessBuffer.GetObjectSize() * nChannels;
        desc.cbLoopStart = 0;
        desc.cbLoopEnd = 0;
        desc.pvData = m_ProcessBuffer.GetBuffer();
        pfnCallback(pSource, &desc, 0);
        ffRet |= C_MIXING;
    } else
        nChannels = m_BufferDesc.nChannels;
    CSalSwBuffer* pProcessBuffer;
    if (bProcess)
        pProcessBuffer = &m_ProcessBuffer;
    else
        pProcessBuffer = &m_PlayBuffer;
    bool bReverb = false;
    CCodaEAX* pEAX = CODA.GetEAX();
    if (pSource->GetCaps() & (((pEAX && !pEAX->IsHardwareEAX()) ? C_CAPS_EAX : 0) | C_CAPS_REVERB)) {
        CSalReverb* pReverb = g_pSal->GetReverb();
        if (pReverb)
            if (pReverb->IsActive())
                bReverb = true;
    } else if (pSource->GetCaps() & ((pEAX && pEAX->IsHardwareEAX()) ? C_CAPS_EAX : 0))
        bReverb = true;
    Mix(*pProcessBuffer, nChannels, bReverb);
    SetNextPlayBuffer(pSource);
    if (!m_PlayBuffer.IsCreated()) {
        if (IsRunningOut())
            --m_nRunOutFrames;
        else if (bPreMixCallback)
            return ffRet;
        else
            StartRunOut(time);
        if (!m_nRunOutFrames) {
            m_ffParams = 0;
            return ffRet;
        }
    }
    if (IsStopped()) {
        if (!bPreMixCallback)
            m_ffParams &= ~0x100;
        ffRet |= C_STOPPED;
    } else if (IsReleasingEnvelopes())
        ffRet |= C_RELEASING;
    else
        ffRet |= C_PLAYING;
    return ffRet;
}

static short samples[512];
static unsigned callbacks; static CCodaSource* expectedSource; static unsigned callbackChannels;
static void premix(void* p,const _CBUFFERDESC* d,int interleaved) {
    ++callbacks;
    check(!interleaved && p==expectedSource && d->ffFormat==1 && d->cbLoopStart==0 && d->cbLoopEnd==0,"callback identity and mode");
    check(d->nChannels==callbackChannels && d->nSamplesPerSec==48000 && d->cbSize==128*2*callbackChannels && d->pvData==samples,"callback description");
}
static void setup(CSalSwBaseVoice& v) {
    g_SalCaps.RefTimeTicksPerSec=44100; g_SalCaps.SWMixer.nSamplesPerSec=48000;
    CSalSwBuffer& p=v.m_ProcessBuffer;p=CSalSwBuffer();p.data=samples;p.objects=128;p.bytes=2;
    v.m_PlayBuffer.data=samples;v.m_PlayBuffer.valid=256;v.mixBuffer.channels=2;
    v.m_BufferDesc.nChannels=1; v.buffer.descriptor.ffFormat=1; v.buffer.descriptor.nChannels=1;
    v.buffer.descriptor.pvData=(void*)0;
    expectedSource=&v.source;callbackChannels=2;callbacks=0;CODA.eax=0;platform.reverb=0;
}
static void fx(int mask,int stereo,bool pre,int mode,int cap,int active) {
    CSalSwBaseVoice v; setup(v); CCodaEAX e; CSalReverb r;
    e.hardware=mode==2; CODA.eax=mode?&e:0;r.active=active==2;platform.reverb=active?&r:0;
    v.source.caps=(cap&1?0x80:0)|(cap&2?0x2000:0);
    const unsigned flags[]={0,0x20000,0x40000,0x80000,0x100000,0x1e0000};v.m_ffStatus=flags[mask];
    v.source.stereo=stereo!=0;v.source.callback=pre?premix:0;
    unsigned got=v.Update(&v.source,10);
    check(got==(pre?0x202u:2u) && v.mixes==1 && v.nMixChannels==(pre?2u:1u),"callback and playing flags");
    bool selected=(cap&1) || ((cap&2)&&mode==1);
    bool rev=selected?active==2:((cap&2)&&mode==2);
    check(v.observedReverb==rev && v.usedProcess==(mask!=0||pre),"reverb and mix buffer");
    check(callbacks==(pre?1u:0u) && v.m_ProcessBuffer.copies==(pre?1u:0u),"callback and duplicate count");
    bool lp=(flags[mask]&0xa0000)!=0,eq=(flags[mask]&0x140000)!=0;
    if(stereo) {
        for(int i=0;i<2;++i){
            bool selectedChannel=(flags[mask]&(i==0?0x60000:0x180000))!=0;
            check(v.m_Filter[i].lp==(selectedChannel&&lp) && v.m_Filter[i].eq==(selectedChannel&&!lp),"stereo filters");
            if(selectedChannel)check(v.m_Filter[i].last==samples+128*i,"stereo plane");
        }
    } else check(v.m_Filter[0].lp==lp && v.m_Filter[1].eq==eq,"mono filters");
}
static void control(unsigned scenario) {
    CSalSwBaseVoice v;setup(v); unsigned expected=2;
    switch(scenario){
    case 0: break;
    case 1: v.buffer.descriptor.ffFormat=2;break;
    case 2: v.buffer.descriptor.nChannels=2;break;
    case 3: v.buffer.descriptor.pvData=(void*)(((size_t)samples|1));break;
    case 4: v.m_PlayBuffer.valid=128;break;
    case 5: v.source.bufferCallback=true;break;
    case 6: v.history=true;v.quantum=32;break;
    case 7: v.resampling=true;break;
    case 8: v.m_rtBufferPlay=42;break;
    case 9: v.m_rtBufferPlay=400;break;
    case 10:v.m_ffParams=0x80;v.m_rtStop=70;expected=8;break;
    case 11:v.m_ffParams=0x80;v.m_rtStop=200;break;
    case 12:v.m_ffStatus=0x20;expected=4;break;
    case 13:v.m_ffParams=0x100;v.m_ffStatus=0x20000;expected=8;break;
    case 14:v.m_PlayBuffer.valid=0;break;
    case 15:v.willDrain=true;expected=0;break;
    case 16:v.willDrain=true;v.source.callback=premix;expected=0x200;break;
    case 17:v.m_PlayBuffer.data=0;v.m_nRunOutFrames=1;expected=0;break;
    case 18:v.m_PlayBuffer.data=0;v.m_nRunOutFrames=2;break;
    case 19:v.m_nRunOutFrames=3;v.history=true;break;
    case 20:v.m_ffParams=0x180;v.source.callback=premix;expected=0x208;break;
    case 21:v.m_PlayBuffer.valid=0;v.m_ffParams=0x80;v.m_rtStop=15;expected=8;break;
    case 22:v.mixBuffer.channels=1;callbackChannels=1;v.source.callback=premix;expected=0x202;break;
    case 23:v.m_BufferDesc.nChannels=2;v.source.callback=premix;expected=0x202;break;
    }
    const unsigned result=v.Update(&v.source,10);check(result==expected,"control result");
    if(scenario>=1&&scenario<=7)check(v.rendered==128 && v.usedProcess,"process path");
    if(scenario==6)check(v.chunks==4 && v.next==5,"partial buffers");
    if(scenario==8)check(v.silence==32 && v.rendered==96,"scheduled start");
    if(scenario==9||scenario==14)check(v.silence==128 && !v.rendered,"fully silent buffer");
    if(scenario==10)check(v.stops==1 && v.rendered==0 && v.silence==68,"scheduled stop");
    if(scenario==11)check(!v.stops,"future stop");
    if(scenario==13)check(v.m_Filter[0].cleared==1 && v.m_Filter[1].cleared==1 && !(v.m_ffParams&0x100),"stopped filter clear");
    if(scenario==15||scenario==16)check(v.runout==(scenario==15),"end of buffer");
    if(scenario==17||scenario==18)check(v.m_nRunOutFrames==scenario-17,"runout countdown");
    if(scenario==19)check(v.rendered==128,"runout history");
    if(scenario==20)check((v.m_ffParams&0x100)!=0,"callback preserves stop");
    if(scenario==21)check(v.stops==1&&v.silence==128,"stop without valid buffer");
    if(scenario>=22)check(v.m_ProcessBuffer.copies==0,"skip channel copy");
}
int main() {
    for(int f=0;f<6;++f)for(int s=0;s<2;++s)for(int p=0;p<2;++p)
        for(int e=0;e<3;++e)for(int c=0;c<4;++c)for(int a=0;a<3;++a)fx(f,s,p!=0,e,c,a);
    for(unsigned i=0;i<24;++i)control(i);
    if(failures)return 1;
    puts("00c5b7c0_TEST PASS");return 0;
}
