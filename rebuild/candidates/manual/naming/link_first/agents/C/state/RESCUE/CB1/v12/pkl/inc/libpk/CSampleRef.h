#ifndef FABLE_LIBPK_CSAMPLEREF_H
#define FABLE_LIBPK_CSAMPLEREF_H
// Descriptive library names; native C25C50/C25C70/C25CB0, existing CSampleRef destructor binding.
#ifdef FABLE_RETAIL_EVENT_ATTACH_SAMPLE_PASS33
// AddRef retains the CSoundSample spelling of the existing Bind member.
class CSoundSample {
public:
    void AddRef();
};
#else
class CSoundSample;
#endif
class CSampleRef {
public:
 CSampleRef();
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
 struct CSample* GetSample();
#endif
#ifdef FABLE_RETAIL_CSAMPLEREF_GETSAMPLE
 struct CSample* GetSample() const;                  // 0x00C25C60
#endif
 ~CSampleRef();
 void Bind(CSoundSample*,long,long,long);
 void Release();
#ifdef FABLE_RETAIL_CSAMPLEREF_GETSAMPLE
 struct CSample* Sample;                             // the sample of libpk/CCustomDriver.h; CSoundSample is an older name of it (Bind)
#else
 CSoundSample* Sample;
#endif
 long Key1,Key2,Key3;
};
#if defined(FABLE_RETAIL_LIBPK_LIST_KEYS) || defined(FABLE_RETAIL_CSAMPLEREF_GETSAMPLE)   // the keys of the list by sample (libpk/CSoundEventLists.h)
bool __fastcall operator==(const CSampleRef& a, const CSampleRef& b);     // 0x00C25CE0
bool __fastcall operator<(const CSampleRef& a, const CSampleRef& b);      // 0x00C25D50
#endif
#endif
