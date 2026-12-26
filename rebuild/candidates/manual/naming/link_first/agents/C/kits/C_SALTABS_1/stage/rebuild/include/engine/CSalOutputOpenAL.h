#ifndef FABLE_CSALOUTPUTOPENAL_H
#define FABLE_CSALOUTPUTOPENAL_H
// The OpenAL software outputs of the libpk audio driver: CSalOutputOpenAL (class table 0x012B8ED4) and its reverb form CSalOutputOpenALReverb
// (0x012B8E20). CSalPlatform builds them where it builds CSalOutputDs and CSalOutputDsReverb in the DirectSound branch (0x00C3EE10 beside 0x00C3EC80), into the
// same two members. The slots are those of CSalOutput (engine/CSalOutputKS.h), one to one; the reverb form replaces slots 0 and 4 only, as CSalOutputDsReverb does.
// Names: the method names are CSalOutput's. The two class names and the member names are descriptive, in the library's own style (CSalOutputDs, CSalOpenALVoice):
// GameCODA SDK 2.10 has no OpenAL output, and no PDB of Fable knows the library. Layout: 0x00C3EE10 allocates 0x628 bytes; the offsets are those of the bodies.
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputKS.h"
class CSalOutputOpenAL : public CSalOutput {
public:
    CSalOutputOpenAL();                                     // 0x00C57780
    virtual ~CSalOutputOpenAL();                            // 0x00C577B0 (slot 0: 0x00C57D60)
    virtual bool Create(const GUID*, HWND, bool);           // slot 1: 0x00C57460
    virtual void Release();                                 // slot 2: 0x00C57490
    virtual bool CreateBuffer(unsigned int, unsigned int);  // slot 3: 0x00C57800 (slot 4 is the base's, 0x00C572C0)
    virtual void ReleaseBuffer();                           // slot 5: 0x00C579C0
    virtual bool FrameIsReady();                            // slot 6: 0x00C57AF0
    virtual void* FrameLock();                              // slot 7: 0x00C574A0
    virtual void FrameUnlock(void*);                        // slot 8: 0x00C57D80
    virtual unsigned int GetMinBufferSamples() const;       // slot 9: 0x00C57400
protected:
    void QueueFrame();                                      // 0x00C57B60: fills the next buffer from m_frame and queues it on the source
    void UnqueueFrame();                                    // 0x00C57C90: takes the oldest finished buffer off the source
    unsigned char m_frame[0x600];                           // +0x004 the frame that the mixer writes
    unsigned int* m_pBuffers;                               // +0x604 OpenAL buffer names of the ring
    unsigned int  m_source;                                 // +0x608 OpenAL source name
    int           m_format;                                 // +0x60C AL_FORMAT_*
    int           m_frameBytes;                             // +0x610
    bool          m_sourceCreated;                          // +0x614
    bool          m_buffersCreated;                         // +0x615
    unsigned int  m_bufferCount;                            // +0x618
    unsigned int  m_queuedCount;                            // +0x61C
    unsigned int  m_writeIndex;                             // +0x620 next buffer to fill
    unsigned int  m_readIndex;                              // +0x624 oldest queued buffer
};
class CSalOutputOpenALReverb : public CSalOutputOpenAL {
public:
    CSalOutputOpenALReverb();                               // 0x00C573E0
    virtual ~CSalOutputOpenALReverb();                      // 0x00C57410 (slot 0: 0x00C57440)
    virtual bool CreateReverbBuffer(unsigned int);          // slot 4: 0x00C57420
};
FABLE_STATIC_ASSERT(sizeof(CSalOutputOpenAL) == 0x628);
FABLE_STATIC_ASSERT(sizeof(CSalOutputOpenALReverb) == 0x628);
#endif
#endif
