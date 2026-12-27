// CStaticFontBank::GetFontMaxHeight() const -- the height of the font
// Leaf: ?GetFontMaxHeight@CStaticFontBank@@UBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AB7A50, 19 bytes; slot 2 of the class table 0x0129EAD4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Shape: the height is unsigned long, so the code adds 2^32 (0x0122DCB4) when the top bit is set.
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_BASE
#define FABLE_RETAIL_CSTATICFONTBANK
#include "engine/CStaticFontBank.h"

float CStaticFontBank::GetFontMaxHeight() const
{
    return (float)FontHeight;
}
