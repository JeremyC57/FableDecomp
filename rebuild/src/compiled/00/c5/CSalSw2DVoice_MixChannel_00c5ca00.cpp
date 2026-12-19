// CSalSw2DVoice::MixChannel(CSalSwBuffer& rBuffer, unsigned int nChannel, unsigned int nSourceChannel) -- slot 26 of the 2D voice
//   vftable 0x012B5D70: copies one 128-sample plane of the source buffer into channel nChannel of the voice's mix buffer, and mixes the block after the last channel
// Leaf: ?MixChannel@CSalSw2DVoice@@MAEXAAVCSalSwBuffer@@II@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5CA00, 89 bytes, thiscall, ret 0Ch; slot 26 of 0x012B5D70 (cell 0x012B5DD8; slot 25 is MixReverbInput 0x00C5CDC0).
// Name: one-source (GameCODA SDK 2.10): engine/CSalSw2DVoice.h (FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES) declares this override for retail
//   0x00C5CA00; ?MixChannel@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@II@Z (0x00C3F590) is the base slot. Parameter names descriptive.
// Callees: the block mix 0x00C5C360, landed as ?MixRingBlock@CSoftwareStreamVoice@@QAEXXZ (descriptive). Its class CSoftwareStreamVoice is
//   the old stand-in for CSalSw2DVoice (vtable 0x012B5D70, see the 0x00C5C800 row), so this call goes through that spelling (NAME_FIXES).
// Shape: source = the read position of rBuffer plus nSourceChannel planes; destination = the write position of m_pMixBuffer plus nChannel
//   planes; 0x100 bytes (`rep movsd`, 0x40 dwords); then `nChannel == m_BufferDesc.nChannels - 1` calls the mix.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALSWBUFFER_INLINE_DTOR
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW2D_INITPLAY
#define FABLE_RETAIL_CSALSW2D_CREATE
#define FABLE_RETAIL_CSALSW2D_INITPARAMS
#define FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALSW2D_REVERBMIX
#include <string.h>
#include "engine/CSalSw2DVoice.h"

// The landed self of 0x00C5C360 (descriptive; the stand-in class name of the 2D voice).
class CSoftwareStreamVoice {
public:
    void MixRingBlock();
};

void CSalSw2DVoice::MixChannel(CSalSwBuffer& rBuffer, unsigned int nChannel, unsigned int nSourceChannel)
{
    const short* psSrc = (const short*)rBuffer.GetReadBuffer() + nSourceChannel * rBuffer.GetNumObjects();
    short* psDst = (short*)m_pMixBuffer->GetWriteBuffer() + nChannel * m_pMixBuffer->GetNumObjects();
    memcpy(psDst, psSrc, 0x100);
    if (nChannel == m_BufferDesc.nChannels - 1)
        reinterpret_cast<CSoftwareStreamVoice*>(this)->MixRingBlock();
}
