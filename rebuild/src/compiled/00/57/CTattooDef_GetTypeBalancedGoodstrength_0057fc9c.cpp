// CTattooDef::GetTypeBalancedGoodstrength(const vector<CAppearanceModifierScalingDef>& scalings) -- the tattoo's Goodstrength scaled by the tattoo entry (index 4) of the appearance-modifier scaling table when the table holds all five entries, else the raw Goodstrength
// Leaf: ?GetTypeBalancedGoodstrength@CTattooDef@@QBEMABV?$vector@VCAppearanceModifierScalingDef@@V?$allocator@VCAppearanceModifierScalingDef@@@std@@@std@@@Z
// (Ego_r.pdb / FableWin.pdb: the engine/CTattooDef.h FABLE_RETAIL_CTATTOODEF_TYPEBALANCED declaration. NF551 moved the body off the
// CTattooDef_Methods carrier and its row-local CRetailVector / scaling-def models onto the header class, the STLport vector and
// engine/CAppearanceModifierScalingDef.h, as the landed sibling GetTypeBalancedAttractiveness 0x0057FC46.)
// Retail: Fable.exe @ 0x0057fc9c, 43 bytes (no padding: a size-optimised def module). No callees.
// Pragma: #pragma optimize("s", on), after the includes (F519-3) -- `push 48h ; cdq ; pop edi ; idiv edi` for the element-count division and the
// unaligned function start are the /Os module shape.
// Label: the manifest gives all three siblings 0x0057FC46 / 0x0057FC71 / 0x0057FC9C the name GetTypeBalancedAttractiveness;
// only 0x0057FC46 reads Attractiveness (+0x54). This one reads Goodstrength (+0x5c) -- CTattooDef's PDB member at that
// offset -- and its caller (0x0057D488 / 0x0057D49B) sums the three results into separate totals.
// Layout: engine/CTattooDef.h (Attractiveness +0x54, Scariness +0x58, Goodstrength +0x5c). The retail scaling def is
// 0x48 bytes (the element stride of the division): the 0x3c-byte CParentDefClassBase (see the landed copy constructor
// 0x004784B3) then the PDB's Attractiveness / Scariness / Goodstrength floats, so element 4's Goodstrength is at +0x164
// from the vector's first element. The VC6-era vector keeps first/last at +0/+4.
// Shape: `fld [element] ; fmul [this]` is `Goodstrength * element.Goodstrength`; the size test is the signed pointer
// difference divided by 0x48 compared with 5.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_CTATTOODEF_TYPEBALANCED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefClassBase.h"
#include "engine/CTattooDef.h"
#include "engine/CAppearanceModifierScalingDef.h"
#pragma optimize("s", on)

float CTattooDef::GetTypeBalancedGoodstrength(const std::vector<CAppearanceModifierScalingDef>& scalings) const
{
    if (scalings.size() == 5)
        return scalings[4].Goodstrength * Goodstrength;
    return Goodstrength;
}
