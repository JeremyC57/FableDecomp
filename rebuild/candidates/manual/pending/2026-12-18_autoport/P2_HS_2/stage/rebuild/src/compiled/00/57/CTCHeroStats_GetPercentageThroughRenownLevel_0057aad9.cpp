// Leaf: ?GetPercentageThroughRenownLevel@CTCHeroStats@@QBEMXZ
// CTCHeroStats::GetPercentageThroughRenownLevel() const -- renown points earned in the current level as a fraction of that level's cost (0 outside the cost table)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057AAD9, 59 bytes.
// Callee: CTCBase::GetDefinitionManager() @ 0x006869D0 (ParentThing's definition holder; +0xDC its CDefPointer<CHeroStatsDef>).
// Globals: 0.0f @ 0x0122DEDC.
//
// Shape: the level is range-checked signed (`test ecx,ecx ; jl`) and then unsigned against the cost vector's size
// (`cmp ; jae`, vector addressed through one materialised pointer `add eax,0ACh`); the in-range path is
// `fild points ; fidiv cost` = `(float)RenownPointsInLevel / cost` with the long divisor used straight from memory;
// the fall-back `return 0.0f` loads the pool constant.
// Layout: retail CTCHeroStats sits 8 bytes below the PDB here: RenownLevel +0x70 (PDB +0x78), RenownPointsInLevel
// +0x78 (PDB +0x80); CHeroStatsDef::RenownLevelCosts +0xAC (PDB +0xB4, a 12-byte vector).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_PERSONALITY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_HEROSTATSDEF
#define FABLE_RETAIL_CHEROSTATSDEF_RENOWNLEVELS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CHeroStatsDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCHeroStats.h"

float CTCHeroStats::GetPercentageThroughRenownLevel() const
{
    const CHeroStatsDef* def = GetDefinitionManager().PHeroStatsDef;
    if (RenownLevel >= 0 && (unsigned long)RenownLevel < def->RenownLevelCosts.size())
        return (float)RenownPointsInLevel / def->RenownLevelCosts[RenownLevel];
    return 0.0f;
}
