// CSalSwBaseVoice::PlayQueue(CCodaSource* pSource, CREFTIME rtTime) -- slot 8 of the GameCODA software voice vtables: when no play buffer
//   exists, clear the voice's buffer, prime the voice from the source's queue and InitPlay (slot 17); calculate the parameters at rtTime;
//   if the buffer play time is still short of rtTime plus one 128-frame mix block return 2, else calculate once more when a play buffer
//   exists and return 1
// Leaf: ?PlayQueue@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5B250, 162 bytes, thiscall `ret 0Ch`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSwBaseVoice.obj defines ?PlayQueue@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z,
//   public virtual). One source: descriptive_names basis one-source:gamecoda-sdk. Body comparison (NFB23 evidence/SDKCMP.txt): the SDK
//   COMDAT has the same 162 bytes and 63 instructions; 3 instructions differ, in a displacement only (m_PlayBuffer's buffer +0xB8 v SDK
//   +0xB0, twice; the InitPlay slot +0x44 v SDK +0x64). Was the stand-in ?StartSound@CSoftwareVoice@@UAEJPAVCAudioObject@@_J@Z (NFB23
//   run swleaf, SalSw wave step 04).
// Identity: slot 8 (+0x20) of the software voice vtables 0x012B5C60 / 0x012B5CD0 / 0x012B5D70 / 0x012B8AE0 (data references only); no
//   code reference, no binding as a target.
// Model: `this` is engine/CSalSwBaseVoice.h: m_pcBuffer +0x0C, m_rtBufferPlay +0x10, m_PlayBuffer +0xB4.
// Callees: 0x00C59BC0, still on its landed stand-in spelling ?BeginSound@CAudioSource@@QAEXPAVCAudioObject@@@Z (the SDK's
//   CSalBaseVoice::InitQueue; its own cut with the caller 0x00C72FE0, F-NFB23-1; called through a row-local view); virtual slot 17
//   InitPlay; CSalSwBaseVoice::CalcParams 0x00C5ACB0 (its landed self; this row bound it as ?ScheduleSound@CSoftwareVoice@@... before);
//   __allmul / __alldiv on the performance-counter frequency 0x0139CA20 (stand-in spelling ?g_AudioClockRate@@3_JA of the landed rows).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"

class CAudioObject;
class CAudioSource {                                    // landed stand-in spelling of the voice for the 0x00C59BC0 call
public:
    void BeginSound(CAudioObject* sound);               // 0x00C59BC0
};
extern __int64 g_AudioClockRate;                        // 0x0139CA20

unsigned int CSalSwBaseVoice::PlayQueue(CCodaSource* pSource, CREFTIME rtTime)
{
    if (!m_PlayBuffer.IsCreated()) {
        m_pcBuffer = 0;
        reinterpret_cast<CAudioSource*>(this)->BeginSound(reinterpret_cast<CAudioObject*>(pSource));
        InitPlay();
    }
    CalcParams(pSource, rtTime);
    if (m_rtBufferPlay < g_AudioClockRate * 128 / 44100 + rtTime)
        return 2;
    if (m_PlayBuffer.IsCreated())
        CalcParams(pSource, rtTime);
    return 1;
}
