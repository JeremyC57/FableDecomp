#ifndef FABLE_LIBPK_CPKRIFFREADER_H
#define FABLE_LIBPK_CPKRIFFREADER_H
// The reader over a block of memory (table 0x012B4F9C) and the RIFF wave reader over it (table 0x012B4FAC, five slots). Descriptive names
// (libpk has no PDB or RTTI). Slots: 0 the destructor, 1 Open, 2 Close, 3 Read, 4 (derived only) 0x00C34AF0.
struct SWaveFormat {
    unsigned short FormatTag;
    unsigned short Channels;
    unsigned long  SamplesPerSec;
    unsigned long  AvgBytesPerSec;
    unsigned short BlockAlign;
    unsigned short BitsPerSample;
    unsigned short Size;
};
struct SRiffChunk {
    unsigned long m_id;
    unsigned long m_size;
    unsigned long m_offset;
};
class StreamReader {
public:
    StreamReader() : m_pBuffer(0), m_size(0) { }
    virtual ~StreamReader() { StreamReader::Close(); }              // inline: 0x00C34710, 0x00C34780, 0x00C347B0
    virtual bool Open(const void* data, unsigned long size);       // 0x00C426C0
    virtual void Close();                                          // 0x00C426E0
    virtual bool Read(void* buffer, unsigned long size);           // 0x00C42720
    bool AdvancePositionRelative(long offset);                     // 0x00C426F0
    const unsigned char* m_pBuffer;                                // +0x04
    unsigned long        m_position;                               // +0x08
    unsigned long        m_size;                                   // +0x0C
};
class CPKRiffReader : public StreamReader {
public:
#ifdef FABLE_RETAIL_CPKRIFFREADER_DTOR
    virtual ~CPKRiffReader();                                      // 0x00C34780: compiler-generated; Fable.exe calls it out of line from 0x00C34790
#endif
    virtual bool Open(const void* data, unsigned long size);       // 0x00C42850
    virtual unsigned long GetBlockAlign();                         // 0x00C34AF0
    bool FindChunk(SRiffChunk* pChunk, bool fromStart);            // 0x00C427D0
    SWaveFormat          m_format;                                 // +0x10
    unsigned long        m_unknown24;
    unsigned long        m_channels;                               // +0x28
    unsigned long        m_sampleRate;                             // +0x2C
    unsigned long        m_dataSize;                               // +0x30
    unsigned long        m_loopStart;                              // +0x34
    unsigned long        m_loopEnd;                                // +0x38
    const unsigned char* m_pWaveData;                              // +0x3C
    unsigned long        m_dataOffset;                             // +0x40
    unsigned long        m_durationMs;                             // +0x44
};
#endif
