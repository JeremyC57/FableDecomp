#ifndef FABLE_CSALSW2DVOICE_H
#define FABLE_CSALSW2DVOICE_H
#include "engine/CSalSwVoice.h"
#ifdef FABLE_RETAIL_CSALSW2D_CALCPARAMS_PASS29
#include "engine/Coda2DSourceTypes.h"
// SDK CodeView ChanId and the original six-way switch in SalSw2DVoice.obj.
enum ChanId { SAL_CHAN_UNKNOWN=-1, SAL_CHAN_LEFT, SAL_CHAN_RIGHT, SAL_CHAN_LEFT_REAR, SAL_CHAN_RIGHT_REAR, SAL_CHAN_CENTRE, SAL_CHAN_LFE };
#endif
class CCoda2DSource;
// Original public method and base chain. Unused derived tail is not projected here.
class CSalSw2DVoice:public CSalSwVoice {
public: void CalcParams(const CCoda2DSource*,unsigned int);
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
 CSalSw2DVoice();virtual ~CSalSw2DVoice();
#ifdef FABLE_RETAIL_CSALSW2D_CALCPARAMS_PASS29
private:
 static ChanId FABLE_CDECL SpeakerIdToChannel(CSPEAKERID);
 void SetSingleChannelGain(unsigned int,float);
 void SetReverbLevel(int);
#endif
#ifdef FABLE_RETAIL_CSALSW2D_INITPLAY
 // Retail opt-in (NFB23, row 0x00C5C290): SDK 2.10 CODAApi.lib Release SalSw2DVoice.obj protected virtual override
 // ?InitPlay@CSalSw2DVoice@@MAEXXZ (slot 17 of the 2D voice vftable 0x012B5D70) and the private static frame storage it aligns,
 // ?m_asFrameBuffer@CSalSw2DVoice@@0PAFA (native 0x0143BFA8).
protected:
 virtual void InitPlay();
private:
 static short m_asFrameBuffer[];
#endif
#ifdef FABLE_RETAIL_CSALSW2D_CREATE
 // Retail opt-in (NFB24, row 0x00C5C1B0): SDK 2.10 CODAApi.lib Release SalSw2DVoice.obj public virtual override
 // ?Create@CSalSw2DVoice@@UAEHPBVCCodaSource@@@Z (slot 1 of the 2D voice vftable 0x012B5D70). It overrides CSalSwBaseVoice::Create, so
 // the slot order is unchanged.
public:
 virtual int Create(const CCodaSource *);
#endif
#ifdef FABLE_RETAIL_CSALSW2D_INITPARAMS
 // Retail opt-in (NFB24, row 0x00C5C2D0): SDK 2.10 CODAApi.lib Release SalSw2DVoice.obj protected virtual override
 // ?InitParams@CSalSw2DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z (slot 22 of the 2D voice vftable 0x012B5D70). It overrides
 // CSalSwBaseVoice::InitParams, so the slot order is unchanged.
protected:
 virtual unsigned int InitParams(const CCodaSource *,const CODASOURCE &);
#endif
#ifdef FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES
 // Retail opt-in (NFB27 run u2a, row 0x00C3F760 ??0CSalSw2DVoice; needs PASS23): the SDK 2.10 CODAApi.lib Release SalSw2DVoice.obj
 // protected virtual overrides ?MixReverbInput@CSalSw2DVoice@@MAEXPAVCSalReverb@@AAVCSalSwBuffer@@I@Z and
 // ?MixChannel@CSalSw2DVoice@@MAEXAAVCSalSwBuffer@@II@Z, which fill slots 25 / 26 of the 2D voice vftable 0x012B5D70 (retail
 // 0x00C5CDC0 / 0x00C5CA00; the SDK COMDATs have the same instructions). Each overrides a CSalSwBaseVoice virtual, so the slot
 // order is unchanged.
protected:
 virtual void MixReverbInput(CSalReverb *,CSalSwBuffer &,unsigned int );
 virtual void MixChannel(CSalSwBuffer &,unsigned int ,unsigned int );
#endif
private:
 // Original SDK member names; native fork has six gain channels and history channels.
 CSalSwBuffer m_FrameBuffer;
 float m_fGains[6];
 bool m_bUpdateGain;
 unsigned short m_gainArray[6];
 unsigned short m_gainArrayNew[6];
 int m_iReverbLevel;
 bool m_bUpdateEnvironmentGain;
 unsigned short m_gainEnvironment;
 unsigned short m_gainEnvironmentNew;
#endif
};
#endif
