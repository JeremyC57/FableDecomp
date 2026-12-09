// CSalSw2DVoice::Create(const CCodaSource* pcSource) -- slot 1 of the GameCODA 2D software voice vtable: the software voice's Create
//   and, when it succeeds, the per-channel state: no pending gain update, six Q15 gains at 0x7FFF, six float gains at 1.0, reverb level 0,
//   no pending environment-gain update, the environment gain at 0x7FFF
// Leaf: ?Create@CSalSw2DVoice@@UAEHPBVCCodaSource@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5C1B0, 114 bytes, thiscall `ret 4`.
// Name: slot position. Slot 1 of the 2D voice vtable 0x012B5D70, where the SDK 2.10 class has ?Create@CSalSw2DVoice@@UAEHPBVCCodaSource@@@Z
//   (CODAApi.lib Release SalSw2DVoice.obj, public virtual). The body is the SDK's statement for statement, but its instructions differ:
//   the native fork has six gain channels where the SDK has four, so three more stores (SDK COMDAT 96 bytes / 22 instructions, retail
//   114 / 25; 3 structural differences, 11 displacement-only; NFB24 runs/createp/evidence/SDKCMP.txt). descriptive_names basis
//   `slot-position (SDK 2.10 fork; body differs)` (R-NFB23-1: a body whose instructions differ). Was the stand-in
//   ?Setup@CSoftwareStreamVoice@@UAEJPAUCVoiceDesc_00c556e0@@@Z (NFB24 run createp, SalSw wave).
// Identity: slot 1 of 0x012B5D70 (data reference 0x012B5D74 only); no code reference, no binding as a target. The 2D identity of that
//   vtable: its constructor 0x00C3F760 is bound as ??0CSalSw2DVoice@@QAE@XZ by the landed 0x00C3F800.
// Model: engine/CSalSw2DVoice.h (opt-in FABLE_RETAIL_CSALSW2D_CREATE): m_fGains +0x210, m_bUpdateGain +0x228, m_gainArray +0x22A,
//   m_iReverbLevel +0x244, m_bUpdateEnvironmentGain +0x248, m_gainEnvironment +0x24A.
// Callee: CSalSwBaseVoice::Create 0x00C5A1D0 (qualified, direct; respelt in this run).
// Shape (kept from the landed row): two counted loops (shorts, then floats) that VC7.1 unrolls: the six 0x7FFF shorts are merged into
//   three 0x7FFF7FFF dword stores and the 1.0f stores share one register.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW2D_CREATE
#include "engine/CSalSw2DVoice.h"

int CSalSw2DVoice::Create(const CCodaSource* pcSource)
{
    int hr = CSalSwBaseVoice::Create(pcSource);
    if (hr >= 0) {
        m_bUpdateGain = false;
        for (int i = 0; i < 6; ++i)
            m_gainArray[i] = 0x7fff;
        for (int j = 0; j < 6; ++j)
            m_fGains[j] = 1.0f;
        m_iReverbLevel = 0;
        m_bUpdateEnvironmentGain = false;
        m_gainEnvironment = 0x7fff;
    }
    return hr;
}
