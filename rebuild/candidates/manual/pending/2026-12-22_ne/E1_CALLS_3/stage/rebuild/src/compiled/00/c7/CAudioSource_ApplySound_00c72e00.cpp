// CSalOpenALVoice::CalcParams(const CCodaSource* pcSource, CREFTIME rtTime) -- recalculate an OpenAL voice's parameters for a tick: the changed-parameter flags (InitParams on the first tick), the AL_LOOPING state, the release of the envelopes when the release time has come, the level envelope, the pitch LFO, then the 3D or 2D parameter pass when anything changed
// Leaf: ?CalcParams@CSalOpenALVoice@@AAEXPBVCCodaSource@@_J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C72E00, 475 bytes, thiscall, ret 0Ch. Callers 0x00C7300B (PlayQueue 0x00C72FE0) and
//   0x00C73068 (Update 0x00C73050), its only retail references.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?CalcParams@CSalOpenALVoice@@AAEXPBVCCodaSource@@_J@Z: the
//   same instruction sequence as retail (475 bytes both, 179 / 179 instructions, 0 structural differences, 4 layout-only differences;
//   compared over the catalog length), and the SDK bodies of PlayQueue and Update call it at the two retail call sites. No PDB set names
//   it. Was the stand-in ?ApplySound@CAudioSource@@QAEXPAVCAudioObject@@_J@Z on a row-local voice model (NFB30 run calc).
// Callees: the 3D branch calls CSalOpenAL3DVoice::CalcParams 0x00C880A0 (engine/CSalOpenAL3DVoice.h; SDK name, NFB36 run a3d, was the
//   stand-in ?ApplyHardware@CAudioSource). Five members still landed under stand-in spellings, bound through the row-local binder
//   CAudioSource so that their spellings do not change in this run (the SDK relocations at the same sites name them, a one-source lead,
//   F-NFB30-1): InitializeProperties 0x00C72AF0 (SDK InitParams), StartExponentialFade 0x00C720C0 (CalcLevelEnvDecay), UpdateGain
//   0x00C72200 (CalcLevelEnvelope), SetPitchProperties 0x00C71F10 (UpdatePitchLFO), ComputePitchScale 0x00C71F80 (CalcPitchLFO),
//   CSalOpenAL2DVoice::CalcParams 0x00C733D0 (GameCODA 2.10 SalOpenALVoice.obj; pass 33 kit g51 respelled the call from the
//   stand-in CAudioSource::ApplySoftware, as the 3D branch already calls CSalOpenAL3DVoice::CalcParams). The source keeps the landed row-local
//   layout CAudioObject (the stand-in parameter type of those callees); the platform object is B's engine/CSalOpenAL.h model
//   (g_OpenAL 0x0143BDB0, GetUpdateFlags +0x108, the inline SourceI resolver of alSourcei +0x5C; AL_LOOPING = 0x1007), which replaces
//   the row-local stand-in CAudioContext / g_AudioContext of the landed row. Bit tests are (unsigned char)(x >> N) & 1 (retail
//   shr ; test reg8,1); the stream / sample ternaries go through named locals.
// Model: engine/CSalOpenALVoice.h for the self (B's existing opt-ins FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31 / PLAYQUEUE_PASS31
//   declare the member; m_rtRelease +0x20, m_ffStatus +0x28, m_ffParams +0x2C, m_uiVoice +0x58; virtual Is3D slot 5).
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
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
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
struct CAudioSourceProperties {
    unsigned long  Flags;                                // +0x00
    unsigned char  _pad04[0x14];
    const CFadeParams* Fade;                             // +0x18
    unsigned char  _pad1c[4];
    const float*   PitchTime;                            // +0x20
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
struct SPitchProperties;
struct CAudioSource { public: void SetPitchProperties(SPitchProperties const*, __int64); public: void ComputePitchScale(SPitchProperties const*, __int64); public:                                    // binder only: the landed stand-in spellings of members of this voice class
                          // 0x00C71F80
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
        ((CAudioSource*)pThis)->SetPitchProperties((SPitchProperties const*)props->PitchTime, rtTime);
    if (props->PitchTime) {
        ((CAudioSource*)pThis)->ComputePitchScale((SPitchProperties const*)props->PitchTime, rtTime);
        flags |= 0x20;
    }
    if (flags || g_pAudioMaster->PendingUpdate) {
        if (Is3D()) {
            const CCoda3DSource* stream = sound->IsStreamed() ? (const CCoda3DSource*)sound : 0;
            static_cast<CSalOpenAL3DVoice*>(this)->CalcParams(stream, flags);
        } else {
            const CCoda2DSource* sample = sound->IsStreamed() ? 0 : (const CCoda2DSource*)sound;
            static_cast<CSalOpenAL2DVoice*>(this)->CalcParams(sample, flags);
        }
    }
    m_ffStatus &= ~1;
}
