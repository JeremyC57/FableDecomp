#ifndef FABLE_CSALMIXER_H
#define FABLE_CSALMIXER_H
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CCodaObjectBase.h"
// Layout: original SDK classes; native C591F0 has six pointers and 772 int samples.
// Limiter constructor C3EFA0 creates six 380-byte CSalLimiter objects at+c34.
enum LimiterState {LIMITER_STATE_INACTIVE,LIMITER_STATE_WARM_UP,LIMITER_STATE_ACTIVE};
class CSalLimiter {
public: CSalLimiter();virtual ~CSalLimiter();
#ifdef FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
 void Reset();
 void ProcessFrame(short* pOutput,unsigned int nTotalChannels,const int* pInput,unsigned int headroomBits);
private:
 void ProcessAGCSample();
#endif
private:
 int m_buffer[88];unsigned int m_cursor;
 float m_fMagnitudePeak,m_fMagnitudeTrackerValue;
 unsigned int m_magnitudeCount;LimiterState m_state;unsigned int m_warmupCount;
};
// Native table has 11 slots. This older fork has gain-taking int/float overloads;
// newer SDK has only three MixFrame overloads and adds two-channel virtuals.
class CSalMixer:public CCodaObjectBase {
public:
 CSalMixer();virtual ~CSalMixer();
#ifdef FABLE_RETAIL_CSALMIXER_DISCRETE_QUAD
 // Four 128-sample integer planes at 00c58630.
 void MixFrameDiscreteQuad(const int*);
#endif
#ifdef FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
 // One source frame of 128-sample planes to the output planes (0x00C581D0..0x00C58ED0, called by the software voices). Mono, Stereo and their
 // Fade forms are SDK 2.10 members; the quad and 5.1 forms exist only in the older fork in the game and follow the SDK's spelling.
 void MixFrameMono(const short* pInput, const unsigned short* const gains);
 void MixFrameMonoFade(const short* pInput, const unsigned short* const gains, const short* const steps);
 void MixFrameDiscreteStereo(const short* pInput, const unsigned short* const gains);
 void MixFrameDiscreteStereo(const int* pInput);
 void MixFrameDiscreteStereo(const float* pInput);
 void MixFrameDiscreteStereoFade(const short* pInput, const unsigned short* const gains, const short* const steps);
 void MixFrameDiscreteQuad(const short* pInput, const unsigned short* const gains);
 void MixFrameDiscreteQuad(const float* pInput);
 void MixFrameDiscreteQuadFade(const short* pInput, const unsigned short* const gains, const short* const steps);
 void MixFrameDiscrete5Point1(const short* pInput, const unsigned short* const gains);
 void MixFrameDiscrete5Point1Fade(const short* pInput, const unsigned short* const gains, const short* const steps);
#endif
#ifdef FABLE_RETAIL_CSALPLATFORM_SETHEADROOM
 // Retail opt-in (GEN_SDK_3; default off): SDK 2.10 ?SetHeadroom@CSalMixer@@QAEXI@Z (pick-any: inline in the SDK header).
 void SetHeadroom(unsigned int headroomBits){m_headroomBits=headroomBits;Reset();}
#endif
#ifdef FABLE_RETAIL_CSALMIXER_SETOUTPUTCHANNELS
 // Opt-in (row 0x00C3F110): SDK 2.10 public SetOutputChannels(unsigned int), inline there. Fable.exe has it expanded at 0x00C3F187 (m_nOutputChannels
 // +0x20, then the call of virtual slot 1) and no copy of its own.
 void SetOutputChannels(unsigned int nChannels){m_nOutputChannels=nChannels;Reset();}
#endif
 virtual void Reset();virtual void MixFrameClear();
 virtual void MixFrame(const float*,int*);
 virtual void MixFrame(const float*,int*,unsigned short);
 virtual void MixFrame(const float*,int*,float);
 virtual void MixFrame(const int*,int*);
 virtual void MixFrame(const int*,int*,unsigned short);
 virtual void MixFrame(const short*,int*,unsigned short);
 virtual void MixFrameFade(const short*,int*,unsigned short,short);
#ifdef FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
 // Retail slot 10 accepts an output pointer and a channel.
 int* (&GetMixBufs())[6] { return m_mixBufs; }
 virtual void GetFrame(short*,unsigned int);
private:
 short ConvertSample32To16(int inSample) const {
#if defined(_MSC_VER) && _MSC_VER == 1310 && defined(_M_IX86)
     return Clip16(inSample >> m_headroomBits);
#else
     // The retail x86 SAR masks the count to its low five bits.
     return Clip16(inSample >> (m_headroomBits & 31u));
#endif
 }
 static short Clip16(int value) {
     if (value > 32767) return 32767;
     if (value < -32768) return -32768;
     return static_cast<short>(value);
 }
public:

#else
 virtual void GetFrame(short*);
#endif
protected:
 int* m_mixBufs[6];unsigned int m_headroomBits,m_nOutputChannels;int m_buffer[772];
};
class CSalMixerLimiter:public CSalMixer { public:
#ifndef FABLE_RETAIL_CSALMIXERLIMITER_IMPLICIT_CTOR   // 0x00C3EFA0 is left to the compiler in the file that creates the mixers (CSalPlatform::CreateSw 0x00C3F9D0)
 CSalMixerLimiter();
#endif
#ifndef FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
 virtual ~CSalMixerLimiter();
#endif
 virtual void Reset();
#ifdef FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
 virtual void GetFrame(short* pOutput,unsigned int channel);
#else
 virtual void GetFrame(short*);
#endif
private: CSalLimiter m_limiter[6];
};
class CSalMixerLimiterMMX:public CSalMixerLimiter { public:
 virtual void MixFrameClear();
 virtual void MixFrame(const short*,int*,unsigned short);
 virtual void MixFrameFade(const short*,int*,unsigned short,short);
};
class CSalMixerLimiterSSE2:public CSalMixerLimiterMMX {
public:
 virtual void MixFrame(const float*,int*);
 virtual void MixFrame(const int*,int*);
 virtual void MixFrame(const short*,int*,unsigned short);
 virtual void MixFrameFade(const short*,int*,unsigned short,short);
};
FABLE_STATIC_ASSERT_AT(87, sizeof(CSalLimiter)==380);
FABLE_STATIC_ASSERT_AT(88, sizeof(CSalMixer)==0xc34);
FABLE_STATIC_ASSERT_AT(89, sizeof(CSalMixerLimiter)==0x151c);
#endif
#endif
