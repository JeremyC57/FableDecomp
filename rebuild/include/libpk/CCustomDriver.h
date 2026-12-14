#ifndef FABLE_LIBPK_CCUSTOMDRIVER_H
#define FABLE_LIBPK_CCUSTOMDRIVER_H
#include "engine/LHA_CCustomDrivers.h"
#include "libpk/CSoundPlayParameters.h"
#ifdef FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CAudioFormat.h"
#endif
class CScriptHost;
#ifdef FABLE_RETAIL_MEMORY_SAMPLE_PASS33
struct CStreamBuffer;
struct CSoundEventManager;
template<class T> struct CPtrArray {
    T* m_data;
    unsigned long m_capacity,m_count;
    void Grow(unsigned long);
    void Add(T entry) {
        if (m_capacity - m_count == 0) Grow(1);
        m_data[m_count++] = entry;
    }
    long Find(T entry) {
        long found=-1;
        for (long i=m_count-1; i>=0 && found<0; --i)
            if (m_data[i]==entry) found=i;
        return found;
    }
    void Remove(T);
};
#endif
struct CSample {
#ifdef FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
    long GetPaddedSize();
#endif
    virtual ~CSample();
#ifdef FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
    // Descriptive: this interface has no recovered private names.
#ifdef FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
    virtual long ReadIntoBuffer(CSoundEventManager*, CStreamBuffer*);
#else
    virtual void UnknownSlot1();
#endif
#ifdef FABLE_RETAIL_MEMORY_SAMPLE_PASS33
    CSample(CScriptHost*,const CAudioFormat&);
    virtual long CopyData(void* buffer)=0;
#else
    virtual long CopyData(void* buffer);
#endif
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#ifdef FABLE_RETAIL_MEMORY_SAMPLE_PASS33
    virtual long IsStreamed()=0;
#else
    virtual long IsStreamed();
#endif
#else
    virtual void UnknownSlot3();
#endif
#ifdef FABLE_RETAIL_MEMORY_SAMPLE_PASS33
    virtual long IsCompressed()=0;
#else
    virtual long IsCompressed();
#endif
    virtual long GetHeaderSize();
    virtual long GetStreamPosition();
    long GetStreamBlockPrefix();
    long GetStreamBlockPadding();
#endif
    CScriptHost* m_pHost;
#ifdef FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
    void Release();
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
    long LoadData(CSoundEventManager*,CStreamBuffer*);
#endif
#endif
#ifdef FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
    CAudioFormat m_format;
    unsigned short m_state;
    unsigned short m_references;
    bool IsUnreferenced() const;
#endif
};
#ifdef FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
// Descriptive: 012B32A0 is installed after the base sample constructor.
struct CStreamedSample : CSample {
#ifdef FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
    virtual long ReadIntoBuffer(CSoundEventManager*, CStreamBuffer*);
#endif
    unsigned long m_position;
    virtual long GetStreamPosition();
    unsigned long GetAlignedPosition();
    unsigned long GetPaddedSize();
    unsigned long GetReadLength();
    unsigned long GetFirstBlock();
    unsigned long GetBlockCount();
};
#endif
#ifdef FABLE_RETAIL_MEMORY_SAMPLE_PASS33
struct CMemorySample : CSample {
    CMemorySample(CScriptHost*,void*,unsigned int,const CAudioFormat&);
    virtual ~CMemorySample();
    virtual long CopyData(void*);
    virtual long IsStreamed();
    virtual long IsCompressed();
    void* Data;
    unsigned int ContainsRiffEncoding;
};
#endif
struct CDriver : LHA::CDriver {
#ifdef FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
// Descriptive: 012B33F0 implements the five LHA::CDriver operations.
// DeleteDriver destroys the concrete type directly. There is no destructor slot.
    virtual int CalculateNumBytesToHold16BitData();
    virtual int SyncLoad16BitData(void*, unsigned int&, unsigned int&);
    virtual int GetNumChannels();
    virtual int GetSampleRate();
    virtual float GetApproxDurationInSecs();
    CDriver(CSample*, const CSoundPlayParameters&);
    ~CDriver();
#endif
    CSample* m_pSample;
    CSoundPlayParameters Params;
};
#endif
