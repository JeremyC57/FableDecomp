// CSalSwBaseVoice::SetPlayCursor(unsigned int cbCursor) -- slot 14 of the GameCODA software voice vtables: when the play buffer exists,
//   rewind it and skip cbCursor bytes' worth of objects; then clear the sample-rate converter count and the history count
// Leaf: ?SetPlayCursor@CSalSwBaseVoice@@UAEXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5A250, thiscall `ret 4`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSwBaseVoice.obj defines ?SetPlayCursor@CSalSwBaseVoice@@UAEXI@Z; public virtual,
//   declared after GetPlayCursor, which is retail's slot 13 / 14 pair). One source: descriptive_names basis one-source:gamecoda-sdk. Was
//   the stand-in ?SeekBytes@CSoftwareVoice@@UAEXK@Z (NFB22 run cur, SalSw wave step 04).
// Identity: slot 14 (+0x38) of the software voice vtables 0x012B5C60 / 0x012B5CD0 / 0x012B5D70 / 0x012B8AE0 (the four data references);
//   no code reference.
// Model: `this` is engine/CSalSwBaseVoice.h (FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23 for the six-channel history): m_PlayBuffer +0xB4,
//   m_nHistorySamples +0x1E4, m_uiSrcCount +0x1EC.
// Callees: CSalSwBuffer::Validate 0x00C5CEB0 (NFB23 run bufsz: the callee is respelt with this row, its one caller; was called through a
//   row-local view on the stand-in spelling ?Reset@CAudioRingBuffer@@QAEXXZ), then CSalSwBuffer::Remove 0x00C5CF20.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSWBUFFER_VALIDATE_SETSIZE
#include "engine/CSalSwBaseVoice.h"

void CSalSwBaseVoice::SetPlayCursor(unsigned int cbCursor)
{
    if (m_PlayBuffer.IsCreated()) {
        unsigned int cbObject = m_PlayBuffer.GetObjectSize();
        m_PlayBuffer.Validate();
        m_PlayBuffer.Remove(cbCursor / cbObject);
    }
    m_uiSrcCount = 0;
    m_nHistorySamples = 0;
}
