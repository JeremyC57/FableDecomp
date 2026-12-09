#ifndef FABLE_CSALSW3DVOICE_H
#define FABLE_CSALSW3DVOICE_H
#include "engine/CSalSwVoice.h"
class CCoda3DSource;
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalIIRFilter.h"
class CSalRender;
#ifdef FABLE_RETAIL_CSALSW3D_CREATE
#include "engine/CodaProcessingTypes.h"
#endif
#endif
// Original public method and base chain. Unused derived tail is not projected here.
class CSalSw3DVoice:public CSalSwVoice {
public: void CalcParams(const CCoda3DSource*,unsigned int);
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
 CSalSw3DVoice();virtual ~CSalSw3DVoice();
#ifdef FABLE_RETAIL_CSALSW3D_CREATE
 // NF445 opt-in (rows 0x00C556E0 Create, 0x00C55680 Initialize, 0x00C55270 CreateRenderer; needs PASS23): SDK 2.10 CODAApi.lib
 // SalSw3DVoice.obj symbols ?Create@CSalSw3DVoice@@UAEHPBVCCodaSource@@@Z (public virtual, retail vftable 0x012B8AE0 slot 1),
 // ?Initialize@CSalSw3DVoice@@AAE_NW4CHRTFMODE@@@Z and ?CreateRenderer@CSalSw3DVoice@@AAEPAVCSalRender@@W4CHRTFMODE@@@Z (private).
 // Create overrides CSalSwBaseVoice::Create, so the slot order is unchanged.
 virtual int Create(const CCodaSource*);
private:
 bool Initialize(CHRTFMODE);
 CSalRender* CreateRenderer(CHRTFMODE);
#endif
#ifdef FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
 // Retail opt-in (H-NFB4-2, NFB18; needs PASS23): the SDK 2.10 CODAApi.lib SalSw3DVoice.obj overrides that fill retail vftable 0x012B8AE0
 // (slots 5 / 22 / 24-27: 0x00C551A0 Is3D, 0x00C551D0 InitParams, 0x00C54F30 Mix, 0x00C551C0 MixReverbInput, 0x00C551B0 MixChannel,
 // 0x00C54C00 StartRunOut). Each overrides a CSalVoice / CSalSwBaseVoice virtual, so the slot order is unchanged. Access as the SDK
 // symbols: ?Is3D@CSalSw3DVoice@@UBE_NXZ, ?Mix / ?MixReverbInput / ?MixChannel / ?StartRunOut@CSalSw3DVoice@@UAE..., ?InitParams@CSalSw3DVoice@@MAE...
public:
 virtual bool Is3D() const;
 virtual void Mix(CSalSwBuffer &,unsigned int ,bool );
 virtual void MixReverbInput(CSalReverb *,CSalSwBuffer &,unsigned int );
 virtual void MixChannel(CSalSwBuffer &,unsigned int ,unsigned int );
 virtual void StartRunOut(CREFTIME );
protected:
 virtual unsigned int InitParams(const CCodaSource *,const CODASOURCE &);
#endif
#ifdef FABLE_RETAIL_CSALSW3D_REVERBMIX
 // Retail opt-in (NFB28 run mix3d, rows 0x00C54F30 Mix, 0x00C54EA0; needs PASS23; add-only, declaration only): the SDK 2.10 CODAApi.lib
 // Release SalSw3DVoice.obj private member ?ProcessReverbMix@CSalSw3DVoice@@AAEXPBF@Z (native 0x00C54EA0): the one call of the SDK Mix
 // COMDAT between its two CSalIIRFilter::Process calls, where retail 0x00C54FD2 calls it. Parameter name descriptive.
private:
 void ProcessReverbMix(const short* psSamples);
#endif
private:
 // SDK names and native ctor00c555e0: frame1f0, render220, filters224/230.
 CSalSwBuffer m_FrameBuffer;
 float m_fAzimuth;
 float m_fElevation;
 float m_fMacroFXGain[2];
 CSalRender* m_pRender;
 CSalIIRFilter m_filterDirect;
 CSalIIRFilter m_filterEnvironment;
 unsigned short m_gainEnvironment;
 unsigned short m_gainEnvironmentNew;
 bool m_bUpdateEnvironmentGain;
#endif
};
#endif
