// C2DBoxF::C2DBoxF(const C2DBoxF&) -- copy the four coordinates
// Leaf: ??0C2DBoxF@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041A7C0, 34 bytes, `ret 4`. Both PDBs name it. Its only caller NPlayerGui::GFToScreen 0x00643BEF
// returns a C2DBoxF by value through it.
#define FABLE_RETAIL_C2DBOXF_COPY_OUTOFLINE
#include "engine/C2DBoxF.h"

C2DBoxF::C2DBoxF(const C2DBoxF& other)
    : TLX(other.TLX), TLY(other.TLY), BRX(other.BRX), BRY(other.BRY)
{
}
