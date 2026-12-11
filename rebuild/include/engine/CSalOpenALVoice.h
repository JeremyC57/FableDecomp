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
#ifdef FABLE_RETAIL_CSALOPENALVOICE_CTOR
// Opt-in (NFB27 run oal, row 0x00C72600; R-NFB27-1, add-only): SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj public
// ??0CSalOpenALVoice@@QAE@XZ (18 bytes, the same 7 instructions as retail 0x00C72600). The class declares no destructor (the derived
// destructors 0x00C564B0 / 0x00C56850 / 0x00C568E0 jump straight to ??1CSalBaseVoice).
public:
    CSalOpenALVoice();
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
// Opt-in (NFB27 run oal; add-only): the remaining SDK 2.10 SalOpenALVoice.obj public virtual overrides that fill retail vftable 0x012BEE40
// (slots 1 / 2 / 3 / 9 / 11 / 13 / 14: 0x00C72930 Create, 0x00C72620 Release, 0x00C72D00 SetBuffer, 0x00C73050 Update, 0x00C727B0 Stop,
// 0x00C71E00 GetPlayCursor, 0x00C72800 SetPlayCursor). Each overrides a CSalVoice / CSalBaseVoice virtual, so the slot order is
// unchanged. EAXSet / EAXGet (15 / 16) and GetBufferID (19) have their own opt-ins below; PlayQueue (slot 8, 0x00C72FE0) too, and
// is declared here only when that pair (CALCPARAMS_PASS31 + PLAYQUEUE_PASS31) is off. Declarations only.
public:
    virtual int Create(const CCodaSource *);
    virtual void Release();
    virtual int SetBuffer(const CCodaSource *);
    virtual unsigned int Update(CCodaSource *,CREFTIME );
    virtual bool Stop(CREFTIME );
    virtual unsigned int GetPlayCursor() const;
    virtual void SetPlayCursor(unsigned int );
#if !(defined(FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31) && defined(FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31))
    virtual unsigned int PlayQueue(CCodaSource*, CREFTIME);   // slot 8 (0x00C72FE0); declared below when those two opt-ins are on
#endif
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
// Opt-in (b1208 run 18, rows 0x00C71E10 / 0x00C71E90): the OpenAL voice's overrides of CSalBaseVoice::EAXSet / EAXGet (slots 15 / 16 of
// vtable 0x012BEE40, = CSalOpenALVoice per 0x00C724F0; base 0x00C597E0). Declarations only: no ctor, dtor or vftable is emitted.
public:
    virtual int EAXSet(const _GUID *,int ,void * ,int );
    virtual int EAXGet(const _GUID *,int ,void * ,int );
#endif
protected:
#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
    CSalOpenAL& GetOpenAL() const { return g_OpenAL; }
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
    virtual int GetBufferID(CSalBuffer&, unsigned int&);
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_SETBUFFER
    // GameCODA 2.10 SalOpenALVoice.obj defines the protected overload and CreateQueue.
    int SetBuffer(CSalBuffer&);
    int CreateQueue(const CCodaBufferQueue&) {
        m_nQueueAdd = 0;
        m_nQueued = 0;
        m_pcBuffer = 0;
        return 0;
    }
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
