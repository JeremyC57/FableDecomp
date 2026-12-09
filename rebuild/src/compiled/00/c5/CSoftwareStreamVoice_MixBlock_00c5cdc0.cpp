// CSalSw2DVoice::MixReverbInput(CSalReverb*, CSalSwBuffer& rBuffer, unsigned int nChannels) -- slot 25 of the 2D voice vftable
//   0x012B5D70: feeds the buffer's read position to the reverb mix, mono (ProcessReverbMixMono) or multichannel
// Leaf: ?MixReverbInput@CSalSw2DVoice@@MAEXPAVCSalReverb@@AAVCSalSwBuffer@@I@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5CDC0, 56 bytes, thiscall, ret 0Ch.
// Callees: ?ProcessReverbMixMono@CSalSw2DVoice@@AAEXPBF@Z 0x00C5C800, ?ProcessReverbMixMultichannel@CSalSw2DVoice@@AAEXPBFI@Z 0x00C5C880.
// Name: one-source (GameCODA SDK 2.10). CODAApi.lib Release SalSw2DVoice.obj defines the symbol as a 56-byte COMDAT of the same 18
//   instructions (sdkcmp2: 0 structural, 0 layout differences outside its two relocations), and the address is slot 25 of the vftable
//   ??0CSalSw2DVoice stores (the slot of CSalSwBaseVoice::MixReverbInput). No PDB set names it. Was the descriptive stand-in
//   ?MixBlock@CSoftwareStreamVoice@@UAEXPAVCSoftwareMixer@@PAVCAudioRingBuffer@@K@Z (NFB27 run u2b).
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
#include "engine/CSalSw2DVoice.h"

void CSalSw2DVoice::MixReverbInput(CSalReverb* pReverb, CSalSwBuffer& rBuffer, unsigned int nChannels)
{
    if (nChannels == 1)
        ProcessReverbMixMono((const short*)rBuffer.GetReadBuffer());
    else
        ProcessReverbMixMultichannel((const short*)rBuffer.GetReadBuffer(), nChannels);
}
