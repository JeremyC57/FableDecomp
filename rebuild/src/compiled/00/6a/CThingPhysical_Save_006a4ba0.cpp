// CThingPhysical::Save(CCharString&) -- append the physical thing's save text after CThing's: "Health <h>;\r\n", "ObjectScale <s>;\r\n" when the scale differs from 1, and "CanComeBetweenCameraAndHero <n>;\r\n" when that value is set
// Leaf: ?Save@CThingPhysical@@MAEXAAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A4BA0, length 322 bytes (virtual, `ret 4`).
// Callees: CThing::Save(CCharString&) @ 0x004C9120, CCharString::FormatDouble(long digits, double) @ 0x009A08B0 and
//   GFIntToCharString(long) @ 0x0099F830 (both LTCG `__fastcall` with the hidden result in ecx),
//   operator+(const char*, const CCharString&) @ 0x0099F690, operator+(const CCharString&, const char*) @ 0x0099F600,
//   CCharString::operator+=(const CCharString&) @ 0x0099F0A0, ~CCharString @ 0x0099EAE0.
//   Pool constants: 1.0f @ 0x0122DED8, 1e-4f @ 0x0129BA3C; literals "Health ", "ObjectScale ",
//   "CanComeBetweenCameraAndHero ", ";\r\n".
// Agent BEH20 (2026-12-06, PRIORITY beh20, the CThingPhysical cascade B): off the local model onto engine/CThingPhysical.h (retail
//   offsets Scale +0x9C, Health +0xB4, CanComeBetweenCameraAndObservedThing +0xB8), self respelled from the public
//   ?Save@CThingPhysical@@UAEXAAVCCharString@@@Z to Ego_r.pdb (0x00683BD0) + FableWin.pdb (0x01F1FE70) ?Save@CThingPhysical@@MAEXAAVCCharString@@@Z
//   (protected virtual: FABLE_RETAIL_CTHINGPHYSICAL_SAVE_CALLED; vftable 0x01244E84 slot 2). CThing::Save through
//   FABLE_RETAIL_CTHING_ORIGINAL_SAVE (rsC's CThing.h hunk), GFFloatToCharString / GFIntToCharString through engine/fable_script_text.h.
// Shape: each line is one `out += prefix + value + ";\r\n"` expression; the right-hand literal is pushed first, the
//   three string temporaries take the two frame words and the dead `out` argument slot.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_SAVE_CALLED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GFFLOATTOCHARSTRING
#include <math.h>
#pragma intrinsic(fabs)
#include "fable_string.h"
#include "engine/fable_script_text.h"
#include "engine/CThingPhysical.h"

void CThingPhysical::Save(CCharString& out)
{
    CThing::Save(out);
    out += "Health " + GFFloatToCharString(Health, 6) + ";\r\n";
    if (fabs(Scale - 1.0f) > 1e-4f)
        out += "ObjectScale " + GFFloatToCharString(Scale, 6) + ";\r\n";
    if (CanComeBetweenCameraAndObservedThing != -1)
        out += "CanComeBetweenCameraAndHero " + GFIntToCharString(CanComeBetweenCameraAndObservedThing) + ";\r\n";
}