// Leaf: ?GetMaxExtraMaxStamina@CTCHeroStats@@QBEJXZ
// CTCHeroStats::GetMaxExtraMaxStamina() const -- the hero-stats definition's cap on bonus stamina points, read through a counted def-pointer copy
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057A962, 39 bytes.
// Retry (Fable landing session): the sibling-proven by-value accessor form the author left ungraded grades RELOCATION_MATCH.
// Callees: CTCBase::GetDefinitionManager() @ 0x006869D0 (ParentThing's definition holder: the global @ 0x013B8A1C, +0x20),
//          CHeroStatsDef virtual slot 1 (+0x04, destroy when the count drops to zero).
//
// Shape: the holder's CDefPointer<const CHeroStatsDef> (+0xDC) copied into a local through an inline accessor that
// returns it by value (`test ecx,ecx ; je ; inc dword ptr [ecx+4]`), the cap read into esi, then the release with no
// null test (`dec dword ptr [ecx+4] ; jne ; call [vt+4]`) through inline members of the pointee. Size TU.
// Graded forms: (1) copy ctor by reference + release in the pointer's destructor: `add eax,0DCh` and the `dec`
// hoisted above the read (40v39); (2) raw-pointer constructor + pointee AddRef/Release: right order, object in eax
// (41v39); (3) raw-pointer constructor + destructor release: eax and hoisted `dec` (41v39); (4) reference copy +
// pointee members: only the `add eax,0DCh ; mov ecx,[eax]` remains (40v39).
// Layout: retail CHeroStatsDef sits 0x14 below the PDB here: MaxExtraMaxStaminaPoints +0xDC (PDB +0xF0).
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

long CTCHeroStats::GetMaxExtraMaxStamina() const
{
    CDefPointer<const CHeroStatsDef> def = GetDefinitionManager().GetPHeroStatsDef();
    return def->MaxExtraMaxStaminaPoints;
}
