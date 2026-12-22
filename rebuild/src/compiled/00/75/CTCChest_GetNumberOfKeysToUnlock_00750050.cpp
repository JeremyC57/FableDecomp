// CTCChest::GetNumberOfKeysToUnlock(CCharString& keyName) const -- how many opener objects the chest needs and the display name of that opener; 0 and "" when the chest def asks for none
// Leaf: ?GetNumberOfKeysToUnlock@CTCChest@@QBEJAAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00750050, 186 bytes (`ret 4`).
// Callees: CDefClassBase::GetSubDef<CChestDef>(CDefPointer<const CChestDef>*) @ 0x0074F7D0 (manifest
// "GetSubDef<CAICreatureWillPowerIndicatorDef>", byte twin, as the landed GetOpenAnimationForCreature 0x00750240),
// CTCBase::GetDefinitionManager() @ 0x006869D0, CDefinitionManager::GetDefNameFromGlobalIndex(long) @ 0x009ACCC0 (a CDefString
// by hidden pointer), CDefStringTable::GetString(long) @ 0x009D49B0 on GDefStringTable @ 0x013CA828, CCharString::operator=
// (const CCharString&) @ 0x0099EFB0 and (const char*) @ 0x0099EFE0, ~CCharString @ 0x0099EAE0, the def's virtual slot 1 on the
// last release. Literal "" @ 0x0122D70E.
// Layout: CTCBase ParentThing +0x04; CThing def +0x70; CChestDef OpenerObject +0x34, OpenersRequired +0x38 (GOTCHAS chest facts).
// Shape: the landed GetOpenAnimationForCreature 0x00750240 model verbatim (thing def local, out CDefPointer, `found`, holder
// released on both returns) with the same-TU GetSubDef stand-in (the out word no longer escapes: 8-byte frame, the GetString
// temporary and the CDefString share it with the out word). The condition reads OpenerObject/OpenersRequired through
// `out.Object` and the body through the holder `def`: two base variables, so VC7.1 re-reads [esi+34h] for the push (retail)
// instead of CSE-ing the test's load. The key name is a block-scoped named local (RVO into the frame slot, passed to
// operator= by its address) -- an unnamed temporary passes GetString's returned eax.
// B_STRONG_21 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x0074F7D0 is called under the home row's own name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHESTDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCHESTDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCCHEST_MEMBERS
#define FABLE_RETAIL_CTCBASE_GAMEQUERIES
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CChestDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCChest.h"
#include "engine/CDefString.h"
#include "engine/CGameDefinitionManager.h"

long CTCChest::GetNumberOfKeysToUnlock(CCharString& key_name) const
{
    CDefPointer<const CChestDef> def;
    if (ParentThing->PeekBaseDef().GetSubDef(&def) && def->OpenerObject > 0 && def->OpenersRequired > 0) {
        key_name = GetDefinitionManager().GetDefNameFromGlobalIndex(def->OpenerObject);
        return def->OpenersRequired;
    }
    key_name = "";
    return 0;
}
