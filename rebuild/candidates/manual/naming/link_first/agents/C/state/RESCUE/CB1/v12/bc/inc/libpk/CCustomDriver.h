#ifndef FABLE_LIBPK_CCUSTOMDRIVER_H
#define FABLE_LIBPK_CCUSTOMDRIVER_H
#ifdef FABLE_RETAIL_BANK_CLASS      // the whole sample family (libpk/CStreamSoundBank.h): every opt-in of this header
#define FABLE_RETAIL_SAMPLE_CLASSES
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_MEMORY_SAMPLE_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
#endif
#include "engine/LHA_CCustomDrivers.h"
#include "libpk/CSoundPlayParameters.h"
#ifdef FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CAudioFormat.h"
#endif
#ifdef FABLE_RETAIL_BANK_CLASS                 // opt-in (kit C_BANK_CLASS_1): the bank by its one name; the old one goes with C_BANK_CLASS_2
class CStreamSoundBank; typedef CStreamSoundBank CScriptHost;
#else
class CScriptHost;
#endif
#ifdef FABLE_RETAIL_MEMORY_SAMPLE_PASS33
struct CStreamBuffer;
struct CSoundEventManager;
#include "libpk/CPtrArray.h"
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
#ifdef FABLE_RETAIL_SAMPLE_CLASSES
    CStreamedSample(CScriptHost* bank, unsigned long position, const CAudioFormat& format);   // 0x00C1D880
    virtual ~CStreamedSample();                                 // 0x00C1D8B0, slot 0 0x00C1DD30
    virtual long CopyData(void* buffer);                        // slot 2: 0x00C1D950
    virtual long IsStreamed();                                  // slot 3: 0x00C1D930
    virtual long IsCompressed();                                // slot 4: 0x00C1D940
#endif
    unsigned long m_position;                                   // +0x20
    virtual long GetStreamPosition();                           // slot 6: 0x00C1D9B0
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
#ifdef FABLE_RETAIL_SAMPLE_CLASSES
// A sample of the bank that is in memory because an event asked for it (table 0x012B33C0, 0x2C bytes; made by the bank's CreateBufferedSample 0x00C0E7E0).
struct CBufferedSample : CSample {
    CBufferedSample(CScriptHost* bank, unsigned long position, long headerSize, long compressed, const CAudioFormat& format);     // 0x00C1E110
    virtual ~CBufferedSample();                                 // 0x00C1E180, slot 0 0x00C1E230
    virtual long CopyData(void* buffer);                        // slot 2: 0x00C1E210
    virtual long IsStreamed();                                  // slot 3: 0x00C1E1E0
    virtual long IsCompressed();                                // slot 4: 0x00C1E1F0
    virtual long GetHeaderSize();                               // slot 5: 0x00C1E200
    virtual long GetStreamPosition();                           // slot 6: 0x00C1E220
    const unsigned long& GetPosition() const { return m_position; }                                 // the key of CBufferedSampleList
    long m_compressed;                                          // +0x20
    long m_headerSize;                                          // +0x24 the 0x24 bytes that a .lut bank has in front of each sample
    unsigned long m_position;                                   // +0x28 where it starts in the file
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
#if defined(FABLE_RETAIL_BANK_LISTS) || defined(FABLE_RETAIL_BANK_CLASS)
    CSample* const& GetSample() const { return m_pSample; }            // the key of CDriverList (libpk/CStreamSoundBank.h)
#endif
    CSample* m_pSample;
    CSoundPlayParameters Params;
};
#endif
