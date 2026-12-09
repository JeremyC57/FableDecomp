// CSalBaseVoice::Create(const CCodaSource* pcSource) -- slot 1 of the GameCODA voice base vtable: clear the parameter flags and the
//   buffer pointer and take the source's EAX source record (null without a source); returns 0
// Leaf: ?Create@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C596E0, 38 bytes, thiscall `ret 4`.
// Name: slot position. Slot 1 of the voice base vtable 0x012B5C10, where the SDK 2.10 class has ?Create@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z
//   (CODAApi.lib Release SalBaseVoice.obj, public virtual); CSalSwBaseVoice::Create 0x00C5A1D0 tail-jumps here exactly as the SDK's
//   tail-jumps to the SDK symbol. The body differs: the SDK COMDAT is 11 bytes (the two clears and `ret 4`), the native fork also copies
//   the source's EAX source pointer (4 v 13 instructions). descriptive_names basis `slot-position (SDK 2.10 fork; body differs)`
//   (R-NFB18-1). Was the stand-in ?Initialise@CVtable_012B5C10@@UAEJPAVCAudioObject@@@Z (NFB24 run createp, SalSw wave).
// Identity: slot 1 of 0x012B5C10 (data reference 0x012B5C14); code references: the tail jump of 0x00C5A1D0 and the direct call of the
//   OpenAL voice's slot 1 0x00C72930 (both rows of this run).
// Model: `this` is engine/CSalBaseVoice.h: m_pcBuffer +0x0C, m_ffParams +0x2C, m_pEAXSource +0x50; the source's private m_pEAXSource
//   +0xF4 (engine/CCodaSource.h, opt-in FABLE_RETAIL_CCODASOURCE_SALBASEVOICE_FRIEND).
// Shape (kept from the landed row): the zero register edx serves the argument test and the three clears; both arms store +0x50 and
//   return `xor eax,eax`.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CCODASOURCE_SALBASEVOICE_FRIEND
#include "engine/CSalBaseVoice.h"
#include "engine/CCodaSource.h"

int CSalBaseVoice::Create(const CCodaSource* pcSource)
{
    m_ffParams = 0;
    m_pcBuffer = 0;
    if (pcSource)
        m_pEAXSource = pcSource->m_pEAXSource;
    else
        m_pEAXSource = 0;
    return 0;
}
