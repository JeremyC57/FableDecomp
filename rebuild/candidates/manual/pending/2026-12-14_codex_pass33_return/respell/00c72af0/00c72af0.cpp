// Flags: /O2 /Oy /W3
// Leaf: ?InitializeProperties@CAudioSource@@QAEKPAVCAudioObject@@PBUCAudioSourceProperties@@_J@Z
// Keep the existing owner names. Both pitch callees take the same object type.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#include "engine/CCodaSource.h"
#include "engine/CSalOpenALVoice.h"
#include "engine/CodaCaps.h"

class CAudioObject { public:
    virtual void v00();
    virtual bool IsStreamed();                           // slot 1
    unsigned char _pad04[8];
    unsigned long Flags;                                 // +0x0c
};
struct SPitchProperties { float m_time, m_rate, m_depth; };
struct CAudioSourceProperties {
    unsigned long  Flags;                                // +0x00
    unsigned char  _pad04[0x14];
    const float*   FadeTime;                             // +0x18
    unsigned char  _pad1c[4];
    const SPitchProperties* PitchTime;                            // +0x20
};
struct CAudioSource {
    unsigned char  _pad00[0x28];
    unsigned long  Flags;                                // +0x28
    unsigned char  _pad2c[4];
    float          FadeGain;                             // +0x30
    unsigned char  _pad34[0x24];
    unsigned long  SourceId;                             // +0x58
    unsigned char  _pad5c[0xc];
    __int64        FadeEndTime;                          // +0x68
    unsigned char  _pad70[8];
    __int64        PitchEndTime;                         // +0x78
    void SetPitchProperties(const SPitchProperties* pitchTime, __int64 now);   // 0x00C71F10
    unsigned long InitializeProperties(CAudioObject* sound, const CAudioSourceProperties* props, __int64 now);
};

unsigned long CAudioSource::InitializeProperties(CAudioObject* sound, const CAudioSourceProperties* props, __int64 now)
{
    unsigned long soundFlags = sound->Flags;
    unsigned long flags = props->Flags;
    if (!(flags & 0xe02)) {
        if (soundFlags & 0x40000)
            flags |= 0x800;
        else if (soundFlags & 0x20000)
            flags |= 0x400;
        else
            flags |= 2;
    }
    const float* fade = props->FadeTime;
    flags |= 5;
    unsigned long f = Flags & ~0x5e;
    Flags = f;
    if (fade) {
        FadeEndTime = (__int64)(g_SalCaps.RefTimeTicksPerSec * *fade) + now;
        FadeGain = 0.0f;
        Flags = f;
    } else
        FadeGain = 1.0f;
    if (props->FadeTime)
        flags |= 8;
    const SPitchProperties* pitch = props->PitchTime;
    SetPitchProperties(pitch, now);
    if (pitch && pitch->m_time > 0.0f)
        PitchEndTime = (__int64)(g_SalCaps.RefTimeTicksPerSec * pitch->m_time) + now;
    if (props->PitchTime)
        flags |= 0x20;
    if (!(sound->Flags & 0x2000)) {
        if (sound->IsStreamed())
            flags |= 0x1000000;
        else
            flags |= 0x4000;
    }
    g_OpenAL.SourceF(SourceId, 0x1021, 0.0f);
    return flags;
}