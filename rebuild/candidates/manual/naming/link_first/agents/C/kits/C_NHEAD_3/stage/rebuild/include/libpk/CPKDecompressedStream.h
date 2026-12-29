#ifndef FABLE_LIBPK_CPKDECOMPRESSEDSTREAM_H
#define FABLE_LIBPK_CPKDECOMPRESSEDSTREAM_H
// CPKDecompressedStream -- a sound file and the decoder over it (0x14 bytes, `push 14h ; call operator new` in CASyncDecoder::Run 0x00C47F10), and C16BitSamplePtr, the
// cursor over interleaved 16-bit samples that it decodes into. C16BitSamplePtr has its name from the trace file name .\C16BitSamplePtr.cpp (0x012B9374) of its constructor
// 0x00C62A50. All other names are descriptive: libpk has no PDB or RTTI.
#ifndef FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#endif
#include "libpk/IAudioStream.h"
class CAudioFile;
class PKCFileManager;

class C16BitSamplePtr {
public:
    C16BitSamplePtr(short* samples, long channels);                      // 0x00C62A50
    ~C16BitSamplePtr();                                                  // 0x00C62A20
    void Advance(long frames);                                           // 0x00C62A30
    short* m_pSamples;                                                   // +0x00
    long   m_channels;                                                   // +0x04 samples of one frame
};

class CPKDecompressedStream {
public:
    CPKDecompressedStream(PKCFileManager* opener, const unsigned short* name, const PKCBufferedReaderParams& segment);   // 0x00C62920
    ~CPKDecompressedStream();                                            // 0x00C62750
    long Seek(long mode, float amount, long userData);                   // 0x00C626A0
    long GetPosition();                                                  // 0x00C62780
    long Read(C16BitSamplePtr* destination, unsigned long frames);       // 0x00C62790
    long GetLength();                                                    // 0x00C628A0 in frames
    long GetUserData();                                                  // 0x00C628C0
    long GetRate();                                                      // 0x00C628D0
    long GetChannels();                                                  // 0x00C628F0
    CAudioFile*   m_source;                                              // +0x00
    IAudioStream* m_stream;                                              // +0x04
    long          m_position;                                            // +0x08 -1: not open or an error
    long          m_userData;                                            // +0x0C loops left: -1 for ever, 0 the last pass
    bool          m_finished;                                            // +0x10
};
FABLE_STATIC_ASSERT(sizeof(C16BitSamplePtr) == 8);
FABLE_STATIC_ASSERT(sizeof(CPKDecompressedStream) == 0x14);
#endif // FABLE_LIBPK_CPKDECOMPRESSEDSTREAM_H
