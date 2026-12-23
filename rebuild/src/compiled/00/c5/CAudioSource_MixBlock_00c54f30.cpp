// CSalSw3DVoice::Mix(CSalSwBuffer& rBuffer, unsigned int, bool bReverb) -- mix one 128-sample block of the 3D software voice: copy the block
//   at the buffer's read cursor to an aligned frame; with reverb, run the environment filter into a second frame and feed it to the reverb
//   mix (always when the platform has a mixer object and it is enabled, else only under EAX version 1); then run the direct filter on the
//   block, hand it to the renderer with the platform mixer's mix buffers, and remove 0x80 samples from the buffer
// Leaf: ?Mix@CSalSw3DVoice@@UAEXAAVCSalSwBuffer@@I_N@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C54F30, 245 bytes, thiscall `ret 0Ch`, ebp frame realigned to 16 with the /GS
//   cookie (__security_cookie 0x0139C8A8, check 0x00BFE9F9). Only retail reference: slot 24 of ??_7CSalSw3DVoice@@6B@ 0x012B8AE0 (0x012B8B40).
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). Slot 24 of the CSalSw3DVoice vftable is the Mix slot (0x00C5ACB0-family
//   order of engine/CSalSwBaseVoice.h; SDK ??_7CSalSw3DVoice holds ?Mix@CSalSw3DVoice@@UAEXAAVCSalSwBuffer@@I_N@Z there). The SDK 2.10
//   SalSw3DVoice.obj COMDAT is the same function without the fork's additions (177 v 245 bytes, sdkcmp2 19 structural differences): the
//   same aligned frames and `rep movsd` block copy, ?Process@CSalIIRFilter@@QAEXPAFPBF@Z on the second filter, the ProcessReverbMix call,
//   ?Process@CSalIIRFilter@@QAEXPAF@Z on the first filter, the renderer's slot 2 with the mixer's buffers, ?Remove@CSalSwBuffer@@QAEXI@Z
//   with 0x80. Retail adds the /GS cookie and the `else if` arm on the EAX version. No PDB set names it. Was the libpk-style stand-in
//   ?MixBlock@CAudioSource@@QAEXPAVCAudioRingBuffer@@PAX_N@Z (NFB28 run mix3d).
// Members (engine/CSalSw3DVoice.h): m_pRender +0x220 (CSalRender, slot 2 = Process(const short*, int*(&)[4])), m_filterDirect +0x224,
//   m_filterEnvironment +0x230. The buffer read is the header's inline CSalSwBuffer::GetReadBuffer.
// Callees: ?ProcessReverbMix@CSalSw3DVoice@@AAEXPBF@Z 0x00C54EA0 (was ?ApplyVolume@CAudioSource), the two CSalIIRFilter::Process bodies
//   0x00C6C530 / 0x00C6C0F0, ?Remove@CSalSwBuffer 0x00C5CF20. Unchanged stand-in spellings (their own cuts): the globals g_pAudioMaster
//   0x0143BC2C (= the SDK's g_pSal: mixer object +0x17C, CSalMixer +0x58 whose +4 is the mix-buffer array) ; the EAX object is
//   CODA.m_EAX, 0x0143BB58 + 0x18 (EAX version +0xE8).
// Shape: two `__declspec(align(16))` 0x100-byte blocks give the realigned ebp frame, and their short arrays the /GS
//   cookie (64-float blocks compile the same body with no cookie, 221v245); the block copy is the implicit
//   struct assignment (`rep movsd`, 0x40 dwords); the two reverb arms tail-merge into one ProcessReverbMix call.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALSW3D_REVERBMIX
#include "engine/CSalSw3DVoice.h"
#include "engine/CSalRender.h"
struct SAudioBlock {                               // one mix block: 0x80 16-bit frames (the SDK's short[128] buffers)
    short m_samples[0x80];
};

struct CVolumeScaler {                             // the master object's +0x17c member
    unsigned char _pad[4];
    bool          m_bEnabled;                      // +0x04
};

struct SMixFormat {
    long m_0;
    int* m_mixBufs[4];                             // +0x04 (the SDK's CSalMixer::GetMixBufs array)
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
#include "engine/CCodaContext.h"   // CODA 0x0143BB58

void CSalSw3DVoice::Mix(CSalSwBuffer& rBuffer, unsigned int, bool bReverb)
{
    __declspec(align(16)) SAudioBlock block;
    __declspec(align(16)) SAudioBlock processed;
    block = *(const SAudioBlock*)rBuffer.GetReadBuffer();
    if (bReverb) {
        CVolumeScaler* scaler = g_pAudioMaster->m_pScaler;
        if (scaler) {
            m_filterEnvironment.Process(processed.m_samples, block.m_samples);
            if (scaler->m_bEnabled)
                ProcessReverbMix(processed.m_samples);
        } else if (CODA.GetEAX() && ((CEAXManager*)CODA.GetEAX())->m_version == 1) {
            m_filterEnvironment.Process(processed.m_samples, block.m_samples);
            ProcessReverbMix(processed.m_samples);
        }
    }
    m_filterDirect.Process(block.m_samples);
    m_pRender->Process(block.m_samples, g_pAudioMaster->m_pMixFormat->m_mixBufs);
    rBuffer.Remove(0x80);
}
