// CV_AssassinAttacksScript::GetRegionIdForRegion(CCharString) -- index (0..4) of the region-info entry whose name equals the given region name, AA_LocationMax (5) when none does
// Leaf: ?GetRegionIdForRegion@CV_AssassinAttacksScript@NScript@@QAE?AW4AA_LocationIdentifier@12@VCCharString@@@Z
// (Ego_r.pdb / FableWin.pdb: the engine/CV_AssassinAttacksScript.h FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_GETREGIONIDFORREGION declaration,
// the nested enum AA_LocationIdentifier from that header (R489-3). NF551 moved the body off the row-local class / CCharString models
// onto the header class (RegionInfo +0x58) on the landed 0x00E37E40 preamble.)
// Retail: Fable.exe @ 0x00E38290, 48 bytes, `ret 4`. Called from 0x00E3815D and 0x00E3944A.
// Callees: CCharString::operator!=(const CCharString&) @ 0x0099E900 (landed), CCharString::~CCharString @ 0x0099EAE0
// (the by-value argument, destroyed by the callee).
// Shape: `for (i = 0; i < 5; ++i) if (!(RegionInfo[i].name != region)) break;` -- bottom-tested (the first test is
// folded), the element pointer strength-reduced into edi; the parameter's address goes to operator!= each time and
// its destructor runs before the return.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_GETREGIONIDFORREGION
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CTimer.h"
#include "engine/CV_AssassinAttacksScript.h"

NScript::CV_AssassinAttacksScript::AA_LocationIdentifier NScript::CV_AssassinAttacksScript::GetRegionIdForRegion(CCharString region)
{
    long i;
    for (i = 0; i < AA_LocationMax; ++i) {
        if (!(RegionInfo[i].name != region))
            break;
    }
    return (AA_LocationIdentifier)i;
}
