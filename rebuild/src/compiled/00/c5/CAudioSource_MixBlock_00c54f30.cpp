// CAudioSource::MixBlock(CAudioRingBuffer* ring, void* context, bool effects) -- mix one 0x100-byte block of the voice: copy the block at the ring's read cursor to an aligned frame buffer; with effects, run the +0x230 processor into a second buffer and apply the voice volume to it (always when the master's scaler exists and is enabled, else only under EAX version 1); then run the +0x224 processor on the block, write it to the decoded stream with the master's mix format, and commit 0x80 frames read
// Leaf: ?MixBlock@CAudioSource@@QAEXPAVCAudioRingBuffer@@PAX_N@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C54F30, 245 bytes, thiscall `ret 0Ch`, ebp frame realigned to 16 with the /GS
//   cookie (__security_cookie 0x0139C8A8, check 0x00BFE9F9).
// Identity (descriptive; GameCODA/libpk have no PDB or RTTI): slot 12 of the software mixer voice vtable (0x012B8B40),
//   the "voice mixer" the landed CAudioSource::ApplyVolume 0x00C54EA0 names as its only caller (call 0x00C54FD2). The
//   catalog's `AudioBuffer_ApplyGainFilter` is a propagated description. The second argument is never read.
// Callees: CAudioSource::ApplyVolume 0x00C54EA0, the +0x230 / +0x224 CSalIIRFilter members (GameCODA 2.10 SDK names,
//   engine/CSalIIRFilter.h): Process(short*, const short*) 0x00C6C530 and Process(short*) 0x00C6C0F0, the stream's slot 2, CAudioRingBuffer::CommitRead 0x00C5CF20; globals g_pAudioMaster
//   0x0143BC2C (scaler +0x17C, mix format +0x58) and g_pEAXManager 0x0143BB70 (EAX version +0xE8), as the landed rows spell them.
// Shape: two `__declspec(align(16))` 0x100-byte blocks give the realigned ebp frame, and their short arrays the /GS
//   cookie (64-float blocks compile the same body with no cookie, 221v245); the block copy is the implicit
//   struct assignment (`rep movsd`, 0x40 dwords); the two effect arms tail-merge into one ApplyVolume call.
// Binder port (NFB19 bufdef, PRIORITY nfb6, R-NFB4-2): the calls to the buffer definers 0x00C5CF00 / 0x00C5CF20 / 0x00C5CFD0 / 0x00C5CEA0
//   are spelt with their GameCODA SDK 2.10 selves on engine/CSalSwBuffer.h (Add / Remove / ZeroChannel / Invalidate), through a cast of the
//   stand-in ring (same layout: vptr, data +4, objects +8, object size +0xC, channels +0x10, read +0x14, write +0x18, valid +0x1C). The
//   self and every other callee / global keep their landed stand-in spellings until their own cut lands.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwBuffer.h"
#include "engine/CSalIIRFilter.h"
struct SAudioBlock {                               // one mix block: 0x80 16-bit frames (the SDK's short[128] buffers)
    short m_samples[0x80];
};

class CAudioRingBuffer {                           // vtable 0x012B8FC4, 0x20 bytes (landed ctor 0x00C5D0A0)
public:
    virtual void v00();
    unsigned char* m_pData;                        // +0x04 sample memory
    unsigned long  m_capacity;                     // +0x08 frames
    unsigned long  m_frameBytes;                   // +0x0c bytes per frame
    unsigned long  m_channels;                     // +0x10
    unsigned long  m_readPos;                      // +0x14 read cursor (frames)
};

struct CVolumeScaler {                             // the master object's +0x17c member
    unsigned char _pad[4];
    bool          m_bEnabled;                      // +0x04
};

struct SMixFormat {
    long m_0;
    long m_format;                                 // +0x04
};

struct CAudioMaster {                              // the global master object 0x0143BC2C
    unsigned char  _pad[0x58];
    SMixFormat*    m_pMixFormat;                   // +0x58
    unsigned char  _pad5c[0x17c - 0x5c];
    CVolumeScaler* m_pScaler;                      // +0x17c
};
extern CAudioMaster* g_pAudioMaster;               // 0x0143BC2C

class CEAXManager {
public:
    unsigned char _pad[0xe8];
    long          m_version;                       // +0xe8
};
extern CEAXManager* g_pEAXManager;                 // 0x0143BB70

struct CDecodedStream {
    virtual void v00();
    virtual void Rewind();                         // slot 1 (+0x04)
    virtual void Write(SAudioBlock* block, long* format);   // slot 2 (+0x08)
};

struct CAudioSource {
    void*                 __vftable;               // +0x00
    unsigned char         _pad4[0x21c];
    CDecodedStream*       m_pStream;               // +0x220
    CSalIIRFilter         m_filter;                // +0x224 (12 bytes)
    CSalIIRFilter         m_effect;                // +0x230
    void ApplyVolume(void* dest);                  // 0x00C54EA0
    void MixBlock(CAudioRingBuffer* ring, void* context, bool effects);
};

void CAudioSource::MixBlock(CAudioRingBuffer* ring, void* context, bool effects)
{
    __declspec(align(16)) SAudioBlock block;
    __declspec(align(16)) SAudioBlock processed;
    block = *(SAudioBlock*)(ring->m_readPos * ring->m_frameBytes + ring->m_pData);
    if (effects) {
        CVolumeScaler* scaler = g_pAudioMaster->m_pScaler;
        if (scaler) {
            m_effect.Process(processed.m_samples, block.m_samples);
            if (scaler->m_bEnabled)
                ApplyVolume(&processed);
        } else if (g_pEAXManager && g_pEAXManager->m_version == 1) {
            m_effect.Process(processed.m_samples, block.m_samples);
            ApplyVolume(&processed);
        }
    }
    m_filter.Process(block.m_samples);
    m_pStream->Write(&block, &g_pAudioMaster->m_pMixFormat->m_format);
    reinterpret_cast<CSalSwBuffer*>(ring)->Remove(0x80);
}