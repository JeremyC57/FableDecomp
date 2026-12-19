// CTCBed::Clear -- LF1 link-first respell (group 1)
// Leaf: ?Clear@CTCBed@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00746810
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb 0x00758FF0 + FableWin.pdb 0x02590FD0 ?Clear@CTCBed@@QAEXXZ (Empty = true, GettingIn = GettingOut = false: +0x0C / +0x0D / +0x0E); engine/CTCBed.h (FABLE_RETAIL_CTCBED_CLEAR_PASS27) declares it and the landed callers bind it.
//   Was the stand-in `Init`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBED_CLEAR_PASS27
#include "fable_string.h"
#include "engine/CTCBed.h"
void CTCBed::Clear()
{
    Empty = true;
    GettingIn = false;
    GettingOut = false;
}
