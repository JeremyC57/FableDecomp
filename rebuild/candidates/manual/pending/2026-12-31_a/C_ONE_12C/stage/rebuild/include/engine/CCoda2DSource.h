#ifndef FABLE_CCODA2DSOURCE_H
#define FABLE_CCODA2DSOURCE_H
#if defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) || defined(FABLE_RETAIL_CCODACONTEXT_CREATE2D)
#include "engine/CCodaSource.h"
#include "engine/Coda2DSourceTypes.h"
class CCoda2DSource:public CCodaSource {
#ifndef FABLE_RETAIL_CCODA2DSOURCE_IMPLICIT_DTOR
public:CCoda2DSource();virtual ~CCoda2DSource();
#else
public:CCoda2DSource();
// Retail opt-in (CX1_CODADTOR_1, row 0x00C3D0D0): the destructor is compiler-generated. Retail 0x00C3D0D0 is a bare `jmp` to the
// CCodaSource destructor with no vptr store, the shape VC7.1 gives only an implicit destructor of a class with nothing of its own to
// destroy (a user-declared empty destructor stores ??_7CCoda2DSource first); GameCODA 2.10 CODAApi.lib emits it as a pick-any COMDAT.
#endif
#ifdef FABLE_RETAIL_CCODACONTEXT_CREATE2D
// Retail opt-in (Codex pass22): original SDK CodeView plus native00C3DA60 virtual Create.
virtual bool Create(unsigned int);
#endif
#ifdef FABLE_RETAIL_CCODA2DSOURCE_SETPAN_ONE
 void SetPan(float fPan);                                              // opt-in (row 0x00C445C0): SDK 2.10 Coda2DSource.obj, public. Declaration only.
#endif
#ifdef FABLE_RETAIL_CCODA2DSOURCE_SETREVERBLEVEL
 void SetReverbLevel(int iLevel);                                      // opt-in (rows 0x00C44880, 0x00C4EA30): SDK 2.10 Coda2DSource.obj, public. Declaration only.
#endif
#ifdef FABLE_RETAIL_CCODA2DSOURCE_EFFECTIVEGAIN
 virtual float GetEffectiveGain() const;   // GameCODA SDK 2.10 Coda2DSource.obj; row 0x00C445B0
#endif
#ifdef FABLE_RETAIL_CSALSW2D_CALCPARAMS_PASS29
 const CODA2DSOURCE& Get2DParams() const { return m_2D; }
#endif
#ifdef FABLE_RETAIL_CCODA2DSOURCE_FILTERS
// Retail opt-in (CX1_CODAFILT_1, rows 0x00C44720 / 0x00C44760 / 0x00C447A0 / 0x00C44800): the GameCODA SDK 2.10 Coda2DSource.obj overrides
// of the CCodaSource filter slots (6 and 7 of the 2D source vftable 0x012B7B88) and the public stereo filter setters; needs
// FABLE_RETAIL_CCODASOURCE_EAX and FABLE_RETAIL_CCODASOURCE_FILTERS. Add-only.
public:
 virtual void SetLPFilter(const _CLPFILTER* pFilter);
 virtual void SetEQFilter(const _CEQFILTER* pFilter);
 void SetStereoLPFilter(const _CLPFILTER* pLeft, const _CLPFILTER* pRight);
 void SetStereoEQFilter(const _CEQFILTER* pLeft, const _CEQFILTER* pRight);
#endif
#ifdef FABLE_RETAIL_CCODA2DSOURCE_ALLOCATEVOICE
// Retail opt-in (rows 0x00C44580, 0x00C448A0 and 0x00C449A0): the override of slot 8 of CCodaSource (0x00C448A0), protected as in the GameCODA SDK 2.10.
// Declaration only; needs FABLE_RETAIL_CCODASOURCE_EAX and FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE.
protected:
 virtual int AllocateVoice(const CSalBuffer* pBuffer, CSalVoice** ppVoice);
#endif
private:
#ifdef FABLE_RETAIL_CCODA2DSOURCE_CREATEPARAMS
// Retail opt-in (rows 0x00C448D0 and 0x00C449C0): GameCODA SDK 2.10 Coda2DSource.obj ?CreateParams@CCoda2DSource@@AAE_NXZ.
 bool CreateParams();
#endif
 CODA2DSOURCE m_2D;
 _CSPEAKERGAINS m_SpeakerGains;
 _CSPEAKERLEVELS m_SpeakerLevels;
 _CSPEAKERGAIN m_SpeakerGain[8];
 _CSPEAKERLEVEL m_SpeakerLevel[8];
 _CLPFILTER m_StereoLPFilter;
 _CEQFILTER m_StereoEQFilter;
};
#ifdef FABLE_RETAIL_CCODACONTEXT_CREATE2D
#if !defined(FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS) || defined(FABLE_RETAIL_CCODACONTEXT_PROCESS)
inline CCoda2DSource* CCodaSource::Get2D()const {
 return Is3D()?0:static_cast<CCoda2DSource*>(const_cast<CCodaSource*>(this));
}
#endif
FABLE_STATIC_ASSERT_AT(27,sizeof(CCoda2DSource)==444);
#endif
#endif
#endif
