// CSalOpenAL::CreateReverb() -- `new` of the EAX reverb object (0x220 bytes through CodaMalloc, constructor 0x00C71710)
// Leaf: ?CreateReverb@CSalOpenAL@@UAEPAVCSalBaseReverb@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C55F00, 89 bytes; EH-framed so that a throwing constructor frees the block.
// Name: descriptive, one source (GameCODA SDK 2.10 CODAApi.lib, SalOpenAL.obj ??_7CSalOpenAL@@6B@): slot 6 of the class table 0x012B8C18.
// The object is a CSalOpenALReverb: its constructor 0x00C71710 stores the class table 0x012BEDF4 (shared header; 0x220 bytes).
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_CSALOPENALREVERB_CTOR
#include "engine/CSalOpenAL.h"
#include "engine/CSalOpenALReverb.h"

CSalBaseReverb* CSalOpenAL::CreateReverb()
{
    return new CSalOpenALReverb;
}
