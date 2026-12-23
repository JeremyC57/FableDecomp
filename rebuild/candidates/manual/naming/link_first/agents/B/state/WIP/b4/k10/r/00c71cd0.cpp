// CSalOpenALReverb::`scalar deleting destructor'(unsigned int) -- ~CSalOpenALReverb 0x00C71CF0, then the GameCODA free hook 0x00C3C370 when bit 0 of the flags is set; returns this
// Leaf: ??_GCSalOpenALReverb@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C71CD0, 30 bytes, thiscall, `ret 4`; slot 0 of the vftable 0x012BEDF4, its only reference.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenALReverb.obj has the symbol, with the same bytes.
// TU: VC7.1 emits it beside the vftable, in the unit of the constructor, included below with no code of its own (Option S, the landed form of 0x00C3CB00).
#define FABLE_RETAIL_CSALBASEREVERB_CTOR
#define FABLE_RETAIL_CSALOPENALREVERB_CTOR
#include "engine/CSalOpenALReverb.h"

CSalOpenALReverb::CSalOpenALReverb()
{
}
