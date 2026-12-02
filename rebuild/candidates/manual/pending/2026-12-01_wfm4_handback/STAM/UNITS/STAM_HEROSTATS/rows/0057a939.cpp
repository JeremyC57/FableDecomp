// CTCHeroStats::GetStartingMaxStamina() const -- the stamina cap at magic-power level 0 from the hero-stats definition, read through a counted def-pointer copy
// Leaf: ?GetStartingMaxStamina@CTCHeroStats@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057A939, 41 bytes. Size TU (`#pragma optimize("s", on)` after the includes).
// Name: Ego_r.pdb 0x0056DEB5 / FableWin.pdb 0x01E64B67 ?GetStartingMaxStamina@CTCHeroStats@@QBEJXZ (declared in engine/CTCHeroStats.h).
// Callees: CTCBase::GetDefinitionManager() const 0x006869D0; the copy's destructor releases through CIVCountedPointeeBase::Release, which
//          calls Delete (virtual slot 1, `call [eax+4]`) when the count reaches zero.
// Shape: GetPHeroStatsDef() returns the manager's CDefPointer<const CHeroStatsDef> (+0xDC) BY VALUE: the copy ctor's inline add-ref
// (`test ecx,ecx ; je ; inc dword ptr [ecx+4]`), MaxStaminaPointsPerMagicPowerLevel[0] (+0x114) read into esi, then the temporary's
// release with no null test (`dec dword ptr [ecx+4] ; jne ; call [eax+4]`). Port (WM4STAM, 2026-12-02) of the row-local
// CTCHeroStats_Retail / CHeroStatsDefPointer model onto the engine headers; leaf bytes and the one relocation unchanged.
#define FABLE_RETAIL_HUD_STAMINA_PASS30
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_STAMINA
#define FABLE_RETAIL_CTCHEROSTATS_MODIFYSTAMINA
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_DEFPOINTERS
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22

#include "engine/CHeroStatsDef.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCHeroStats.h"
#pragma optimize("s", on)

long CTCHeroStats::GetStartingMaxStamina() const
{
    return GetDefinitionManager().GetPHeroStatsDef()->MaxStaminaPointsPerMagicPowerLevel[0];
}
