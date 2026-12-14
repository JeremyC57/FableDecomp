// Flags: /O2 /Oy /W3
// Leaf: ?CalcParams@CSalOpenALVoice@@AAEXPBVCCodaSource@@_J@Z
// GameCODA 2.10 SalOpenALVoice.obj dispatches to the dimension-specific CalcParams members.
// Preserve the other existing caller bindings until their respective owners are migrated.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#include "engine/CCodaSource.h"
#include "engine/CSalOpenALVoice.h"
#include "engine/CSalOpenAL3DVoice.h"
#include "engine/CSalOpenAL2DVoice.h"
struct CAudioMaster {
    unsigned char  _pad00[0x54];
    long           PendingUpdate;                        // +0x54
};
extern CAudioMaster* g_pAudioMaster;                     // 0x0143BC2C

struct CFadeParams {
    float          Time;                                 // +0x00
    unsigned char  _pad04[0x10];
    float          Target;                               // +0x14
};
struct SPitchProperties;
struct CAudioSourceProperties {
    unsigned long  Flags;                                // +0x00
    unsigned char  _pad04[0x14];
    const CFadeParams* Fade;                             // +0x18
    unsigned char  _pad1c[4];
    const SPitchProperties* PitchTime;                            // +0x20
};
class CAudioObject {
public:
    virtual void v00();
    virtual bool IsStreamed();                           // slot 1
    unsigned char  _pad04[0x0c];
    unsigned long  StateFlags;                           // +0x10
    CAudioSourceProperties Properties;                   // +0x14
    unsigned char  _pad38[0x40];
    void*          LoopData;                             // +0x78
};
struct CAudioSource {                                    // binder only: the landed stand-in spellings of members of this voice class
    void SetPitchProperties(const SPitchProperties* pitchTime, __int64 now);                     // 0x00C71F10
    void ComputePitchScale(const SPitchProperties* pitchTime, __int64 now);                      // 0x00C71F80
    void StartExponentialFade(__int64 now, float duration);                           // 0x00C720C0
    bool UpdateGain(const CFadeParams* fade, bool restart, __int64 now);              // 0x00C72200
    unsigned long InitializeProperties(CAudioObject* sound, const CAudioSourceProperties* props, __int64 now);   // 0x00C72AF0
};

void CSalOpenALVoice::CalcParams(const CCodaSource* pcSource, CREFTIME rtTime)
{
    CAudioSource* pThis = reinterpret_cast<CAudioSource*>(this);
    CAudioObject* sound = (CAudioObject*)pcSource;
    const CAudioSourceProperties* props = &sound->Properties;
    unsigned long flags;
    if (m_ffStatus & 1)
        flags = pThis->InitializeProperties(sound, props, rtTime);
    else
        flags = props->Flags;
    flags |= GetOpenAL().GetUpdateFlags();
    if (flags & 1) {
        long looping;
        if (sound->LoopData && (unsigned char)(sound->StateFlags >> 8) & 1)
            looping = 1;
        else
            looping = 0;
        GetOpenAL().SourceI(m_uiVoice, 0x1007, looping);
    }
    if ((unsigned char)(m_ffParams >> 9) & 1) {
        if (m_rtRelease <= rtTime) {
            m_ffParams &= ~0x200;
            m_ffStatus &= ~0x5e;
            if (props->Fade && !(m_ffStatus & 0x20)) {
                m_ffStatus |= 0x20;
                pThis->StartExponentialFade(rtTime, props->Fade->Target);
            }
        }
    }
    if (!((unsigned char)(m_ffStatus >> 6) & 1)) {
        if (pThis->UpdateGain(props->Fade, (unsigned char)(flags >> 3) & 1, rtTime))
            flags |= 8;
    }
    if ((flags & 0x20) && !(m_ffStatus & 1))
        pThis->SetPitchProperties(props->PitchTime, rtTime);
    if (props->PitchTime) {
        pThis->ComputePitchScale(props->PitchTime, rtTime);
        flags |= 0x20;
    }
    if (flags || g_pAudioMaster->PendingUpdate) {
        if (Is3D()) {
            const CCoda3DSource* stream = sound->IsStreamed() ? (const CCoda3DSource*)sound : 0;
            static_cast<CSalOpenAL3DVoice*>(this)->CalcParams(stream, flags);
        } else {
            const CCoda2DSource* sample = pcSource->Get2D();
            static_cast<CSalOpenAL2DVoice*>(this)->CalcParams(sample, flags);
        }
    }
    m_ffStatus &= ~1;
}
