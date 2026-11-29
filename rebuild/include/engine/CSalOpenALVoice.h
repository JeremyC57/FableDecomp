#ifdef FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#ifndef FABLE_ENGINE_CSALOPENALVOICE_H
#define FABLE_ENGINE_CSALOPENALVOICE_H
#include "engine/CSalBaseVoice.h"
#include "engine/CodaCaps.h"
// SDK debug TPI 1577 and native member accesses in the envelope state machine.
#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#include "engine/CSalOpenAL.h"
#endif
class CSalOpenALVoice : public CSalBaseVoice {
protected:
#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
    CSalOpenAL& GetOpenAL() const { return g_OpenAL; }
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
    virtual int GetBufferID(CSalBuffer&, unsigned int&);
#endif
    unsigned int m_uiVoice;
    unsigned int m_nQueueAdd;
    unsigned int m_nQueued;
private:
#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#ifdef FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
public:
    virtual unsigned int PlayQueue(CCodaSource*, CREFTIME);
private:
    int UpdateQueue(const CCodaBufferQueue&, CREFTIME, bool);
    void InitLevelEnvelope(const _CLEVELENVELOPE* pcEnv, CREFTIME rtStart) {
        m_ffStatus &= ~0x5e;
        if (pcEnv) {
            m_rtLevelEnvEnd = rtStart + TimeToRefTime(pcEnv->fDelay);
            m_fLevelEnvGain = 0.0f;
            m_ffStatus |= 0;
        } else m_fLevelEnvGain = 1.0f;
    }
    void InitPitchLFO(const _CPITCHLFO* pcLFO, CREFTIME rtStart) {
        UpdatePitchLFO(pcLFO, rtStart);
        if (pcLFO && pcLFO->fDelay > 0) {
            m_rtPitchLFODelayEnd = rtStart + TimeToRefTime(pcLFO->fDelay);
            m_ffStatus |= 0;
        }
    }
#endif
    unsigned int InitParams(const CCodaSource*, const CODASOURCE&, CREFTIME);
    void CalcParams(const CCodaSource*, CREFTIME);
    void UpdatePitchLFO(const _CPITCHLFO*, CREFTIME);
    void CalcPitchLFO(const _CPITCHLFO*, CREFTIME);
#endif
    CREFTIME m_rtLevelEnvEnd, m_rtLevelEnvDuration;
    CREFTIME m_rtPitchLFODelayEnd, m_rtPitchLFOCycleLength;
    CREFTIME TimeToRefTime(float time) const {return (CREFTIME)(g_SalCaps.RefTimeTicksPerSec*time);}
    void CalcLevelEnvAttack(CREFTIME,float);
    void CalcLevelEnvDecay(CREFTIME,float);
    bool CalcLevelEnvelope(const _CLEVELENVELOPE*,bool,CREFTIME);
};
#endif
#endif
