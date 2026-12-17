// Leaf: ?GetMaxExtraMaxHealth@CTCHeroStats@@QBEMXZ
// CTCHeroStats::GetMaxExtraMaxHealth() const -- the hero-stats definition's cap on bonus hit points, read through a counted def-pointer copy
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057A90B, 46 bytes.
// Callees: CTCBase::GetDefinitionManager() @ 0x006869D0 (ParentThing's definition holder: the global @ 0x013B8A1C, +0x20),
//          CHeroStatsDef virtual slot 1 (+0x04, destroy when the count drops to zero).
//
// Shape: GetStartingMaxStamina's (0x0057A939) counted copy -- an inline holder accessor returning the def pointer BY
// VALUE, add-ref / release as inline members of the pointee -- with a float result: the value is moved with integer
// registers into the one-word frame (`mov eax,[ecx+0D8h] ... mov [ebp-4],eax`, a named float local copied, not
// computed) and `fld [ebp-4]` after the release. The frame pointer (`push ebp ; mov ebp,esp ... leave`) is the
// size-optimised TU with frame-pointer omission off: #pragma optimize("y", off) + optimize("s", on). Under that
// pragma pair the by-value holder accessor must be `__forceinline` (plain `inline` is called out of line with the
// frame word as its hidden result).
// Layout: retail CHeroStatsDef sits 0x14 below the PDB here: MaxExtraMaxHitPoints +0xD8 (PDB +0xEC).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_APPLYBONUSITEMEFFECTS
#define FABLE_RETAIL_HUD_STAMINA_PASS30
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_DEFPOINTERS
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CHeroStatsDef.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCHeroStats.h"

float CTCHeroStats::GetMaxExtraMaxHealth() const
{
    CDefPointer<const CHeroStatsDef> def = GetDefinitionManager().GetPHeroStatsDef();
    return def->MaxExtraMaxHitPoints;
}
