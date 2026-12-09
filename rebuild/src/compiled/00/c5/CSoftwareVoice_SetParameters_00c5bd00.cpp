// CSalSwBaseVoice::InitParams(const CCodaSource* pcSource, const CODASOURCE& rParams) -- slot 22 of the GameCODA software voice vtables:
//   build the update mask for a starting voice (the requested update flags; a default rendering mode from the source's caps when none of
//   0xE02 is requested; plus 4, 8 with a level envelope and 0x10 with a multi-function envelope) while initialising the level envelope,
//   the multi-function envelope (in line), the pitch LFO and the multi-function LFO (update, then its delay in frames); returns the mask
// Leaf: ?InitParams@CSalSwBaseVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5BD00, 203 bytes, thiscall `ret 8`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSwBaseVoice.obj defines ?InitParams@CSalSwBaseVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z,
//   protected virtual). One source: descriptive_names basis one-source:gamecoda-sdk (R-NFB23-1). Body comparison (NFB24
//   runs/initp/evidence/SDKCMP.txt): the SDK COMDAT has the same 69 instructions in the same order and no structural difference; it is
//   200 bytes against retail's 203 because the native m_nMultiEnvFrames is at +0x84 (disp32) where the SDK's is at +0x7C (disp8); 7
//   instructions differ in a displacement or a branch offset only. Was the stand-in
//   ?SetParameters@CSoftwareVoice@@UAEKPAVCCodaBuffer@@PBUSVoiceDesc@@@Z (NFB24 run initp, SalSw wave).
// Identity: slot 22 (+0x58) of the software voice vtables 0x012B5C60 / 0x012B5CD0; called directly (qualified) from the 3D and 2D
//   overrides 0x00C551D0 / 0x00C5C2D0, both rows of the same run.
// Model: `this` is engine/CSalSwBaseVoice.h: m_ffStatus +0x28, m_fMultiEnvPitch +0x74, m_fMultiEnvCutoff +0x7C, m_nMultiEnvFrames +0x84,
//   m_nMultiLFOFrames +0xAC; the source's caps +0x0C (CCodaSource::GetCaps).
// Callees: 0x00C59C20 and 0x00C59FC0 are the SDK's CSalBaseVoice::InitLevelEnvelope / InitPitchLFO (SDK COMDATs of the same bytes), still
//   on their landed stand-in selves ?StartEnvelope@CCodaVoice@@... / ?StartVibrato@CCodaVoice@@..., called through a row-local view
//   (D-NFB24-1; their respell is its own cut, F-NFB24-1); CSalBaseVoice::TimeToFrames 0x00C59B00 (x2);
//   CSalSwBaseVoice::UpdateMultiFuncLFO 0x00C5A9D0 (the header's spelling, its landed self; this row bound it as
//   ?SetModulation@CCodaVoice@@... before).
// Shape (kept from the landed row): the caps are read into a local first (`mov eax,[esp+4] ; mov eax,[eax+0Ch]` ahead of the pushes).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#include "engine/CSalSwBaseVoice.h"
#include "engine/CCodaSource.h"

struct SEnvelopeParams;
struct SVibratoParams;
class CCodaVoice {                                      // landed stand-in spelling of the voice base for the two callees below
public:
    void StartEnvelope(const SEnvelopeParams* env);     // 0x00C59C20 (SDK CSalBaseVoice::InitLevelEnvelope)
    void StartVibrato(const SVibratoParams* vib);       // 0x00C59FC0 (SDK CSalBaseVoice::InitPitchLFO)
};

unsigned int CSalSwBaseVoice::InitParams(const CCodaSource* pcSource, const CODASOURCE& rParams)
{
    unsigned int ffCaps = pcSource->GetCaps();
    unsigned int ffUpdate = rParams.ffUpdate;
    if (!(ffUpdate & 0xe02)) {
        if (ffCaps & 0x40000)
            ffUpdate |= 0x800;
        else if (ffCaps & 0x20000)
            ffUpdate |= 0x400;
        else
            ffUpdate |= 2;
    }
    ffUpdate |= 4;
    reinterpret_cast<CCodaVoice*>(this)->StartEnvelope(reinterpret_cast<const SEnvelopeParams*>(rParams.pLevelEnv));
    if (rParams.pLevelEnv)
        ffUpdate |= 8;
    const _CMULTIFUNCENVELOPE* pMultiEnv = rParams.pMultiEnv;
    m_ffStatus &= ~0x7e20;
    if (pMultiEnv)
        m_nMultiEnvFrames = TimeToFrames(pMultiEnv->fDelay);
    m_fMultiEnvPitch = 1.0f;
    m_fMultiEnvCutoff = 1.0f;
    if (rParams.pMultiEnv)
        ffUpdate |= 0x10;
    reinterpret_cast<CCodaVoice*>(this)->StartVibrato(reinterpret_cast<const SVibratoParams*>(rParams.pPitchLFO));
    const _CMULTIFUNCLFO* pMultiLFO = rParams.pMultiLFO;
    UpdateMultiFuncLFO(pMultiLFO);
    m_ffStatus &= ~0x18000;
    if (pMultiLFO)
        m_nMultiLFOFrames = TimeToFrames(pMultiLFO->fDelay);
    return ffUpdate;
}
