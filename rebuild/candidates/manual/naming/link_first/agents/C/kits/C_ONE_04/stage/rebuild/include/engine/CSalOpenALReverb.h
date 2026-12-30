#ifndef FABLE_CSAL_OPENAL_REVERB_H
#define FABLE_CSAL_OPENAL_REVERB_H
#include "CodaEnvironment.h"
class CSalPlatform;
// Layout: SDK class names and hierarchy, native vtable012b95c4 has eight slots.
// Retail omits the later SDK's CCodaObject list base on this mix-only hierarchy.
class CSalReverb:public CCodaObjectBase {
public:
#ifdef FABLE_RETAIL_CSALREVERB_INLINE_DTOR       // opt-in, row 0x00C6AC50: expanded there, no call and no store of the table 0x012B95A8
 virtual ~CSalReverb() { }
#else
 virtual ~CSalReverb();
#endif
 virtual int Create(CSalPlatform*);
 virtual void Release();
 virtual bool IsSoftware()const;
 virtual void AddSwInput(const int*);
 virtual void Update(const CCodaEnvironment*)=0;
 virtual void Process()=0;
#ifdef FABLE_RETAIL_CSALSW_UPDATE_PASS30
bool IsActive() const { return m_bActive; }
#endif
protected:bool m_bActive;
};
class CSalBaseReverb:public CSalReverb {
public:
#ifdef FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
 // The retail software voice obtains this base through CSalPlatform::GetReverb.
 // Both mono entries and both discrete multichannel entries are direct calls.
 void MixSourceMono(const short*,unsigned short);
 void MixSourceMonoFade(const short*,unsigned short,short);
 void MixSourceDiscreteMultichannel(const short*,unsigned int,unsigned short);
 void MixSourceDiscreteMultichannelFade(const short*,unsigned int,unsigned short,short);
#endif
#ifdef FABLE_RETAIL_CSALBASEREVERB_CTOR         // opt-in, row 0x00C71710: declaration only
 CSalBaseReverb();                              // 0x00C6AD70
#endif
 virtual ~CSalBaseReverb();
 virtual void GetFrame(short*);
protected:
 // Native ctor00c6ad70 points +21c at the aligned mix buffer inside this storage.
#ifdef FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
 bool m_bInputValid;
 unsigned char Opaque009[0x213];
#else
 unsigned char Opaque008[0x214];
#endif
 int* m_pMixBuffer;
#ifdef FABLE_RETAIL_CSALBASEREVERB_CLEAR_ONE
public:
 // Opt-in (row 0x00C3E760): expanded there; descriptive name. The mix buffer is one frame of 128 samples.
 void Clear() { m_bInputValid = false; memset(m_pMixBuffer, 0, 0x80 * sizeof(int)); }
#endif
};
// Layout: native ctor00c71710 adds no data; factory allocates0x220 bytes.
class CSalOpenALReverb:public CSalBaseReverb {
public:
#ifdef FABLE_RETAIL_CSALOPENALREVERB_CTOR       // opt-in, row 0x00C71710
 CSalOpenALReverb();                            // 0x00C71710
#endif
 virtual ~CSalOpenALReverb();
 virtual int Create(CSalPlatform*);
 virtual void Release();
 virtual void Update(const CCodaEnvironment*);
 virtual void Process();
 virtual void GetFrame(short*);
};
#endif
