# the header part for the samples: libpk/CCustomDriver.h
def samples(rd,wrp,sub,INC):
    p=INC+'CCustomDriver.h'
    sub(p,('#include "engine/LHA_CCustomDrivers.h"\n','''#if defined(FABLE_RETAIL_BANK_CLASS) || defined(FABLE_RETAIL_BANK_LISTS)      // the whole sample family (libpk/CStreamSoundBank.h): every opt-in of this header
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
'''),
    ('    unsigned long m_position;\n    virtual long GetStreamPosition();\n','''#ifdef FABLE_RETAIL_SAMPLE_CLASSES
    CStreamedSample(CStreamSoundBank* bank, unsigned long position, const CAudioFormat& format);   // 0x00C1D880
    virtual ~CStreamedSample();                                 // 0x00C1D8B0, slot 0 0x00C1DD30
    virtual long CopyData(void* buffer);                        // slot 2: 0x00C1D950
    virtual long IsStreamed();                                  // slot 3: 0x00C1D930
    virtual long IsCompressed();                                // slot 4: 0x00C1D940
#endif
    unsigned long m_position;                                   // +0x20
    virtual long GetStreamPosition();                           // slot 6: 0x00C1D9B0
'''),
    ('struct CDriver : LHA::CDriver {\n','''#ifdef FABLE_RETAIL_SAMPLE_CLASSES
// A sample of the bank that is in memory because an event asked for it (table 0x012B33C0, 0x2C bytes; made by the bank's CreateBufferedSample 0x00C0E7E0).
struct CBufferedSample : CSample {
    CBufferedSample(CStreamSoundBank* bank, unsigned long position, long headerSize, long compressed, const CAudioFormat& format);     // 0x00C1E110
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
'''))
    for h in ('CCustomDriver','CDriverGroup'): wrp(INC+h+'.h',rd(INC+h+'.h').replace('#ifdef FABLE_RETAIL_BANK_LISTS','#if defined(FABLE_RETAIL_BANK_LISTS) || defined(FABLE_RETAIL_BANK_CLASS)'))
