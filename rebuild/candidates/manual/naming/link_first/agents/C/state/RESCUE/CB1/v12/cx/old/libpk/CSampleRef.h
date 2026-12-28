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
 ~CSampleRef();
 void Bind(CSoundSample*,long,long,long);
 void Release();
 CSoundSample* Sample;
 long Key1,Key2,Key3;
};
#endif
