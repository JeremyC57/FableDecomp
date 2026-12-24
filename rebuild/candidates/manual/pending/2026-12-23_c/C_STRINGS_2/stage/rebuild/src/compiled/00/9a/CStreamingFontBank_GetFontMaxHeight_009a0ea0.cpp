// CStreamingFontBank::GetFontMaxHeight() const -- the font height (CFontBank::FontHeight, +0x04) as a float
// Leaf: ?GetFontMaxHeight@CStreamingFontBank@@UBEMXZ
// Name: Ego_r.pdb and FableWin.pdb, public virtual.
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A0EA0; slot 2 of the class table 0x0129AB54.
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_BASE
#define FABLE_RETAIL_CSTREAMINGFONTBANK
#include "engine/CStreamingFontBank.h"

float CStreamingFontBank::GetFontMaxHeight() const
{
    return (float)FontHeight;
}
