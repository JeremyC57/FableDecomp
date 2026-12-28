// CTCContainer::InsertItem(long defIndex, const CCharString& name) -- append (def index, name) to the container's item list; a container whose thing does not persist its game state yet starts doing so when the item's def asks for it
// Leaf: ?InsertItem@CTCContainer@@QAEXJABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008ED1F0, 184 bytes (`ret 8`).
// Callees: CCharString(const CCharString&) @ 0x0099EC30 (the pair, then the placement copy), the item vector's
// _M_insert_overflow @ 0x0074FCE0 (manifest "std::vector_InsertRangeWithCopy"), ~CCharString @ 0x0099EAE0,
// CThing::IsGameStatePersisted() const @ 0x004C8280, CTCBase::GetDefinitionManager() @ 0x006869D0, CDefinitionManager::GetDef<T>
// (long, CDefPointer*) @ 0x0042AF3C (manifest "GetDef<CSpecialAbilitiesDrunkennessDef>", byte twin), CThing::
// SetAsGameStatePersisted(bool) @ 0x004C7880, the def's virtual slot 1 on the last release.
// Layout: CTCContainer (Ego_r.pdb) ContainerItems vector<pair<long, CCharString>> +0x0c (8-byte elements); the item def's flag
// byte +0x42 bit 1 (named descriptively).
// Shape: a pair<long, CCharString> local (index stored next to the string copy) handed to the inline STLport push_back
// (placement memberwise copy / _M_insert_overflow with the __false_type tag in the dead index slot); the def out pointer also
// reuses the dead index slot, the def taken out of it into a holder whose release loses its null test after the flag read.
// NF254 (2026-11-22, CODEXP27 L4 / L5 family): the item vector and its element were the row-local CContainerItemVector / SContainerItem /
//   CCharString stand-ins (bound 0x0074FCE0 as ?_M_insert_overflow@CContainerItemVector@@...); they now come from the shared headers
//   (fable_string.h CCharString, stlport/fable_containers.h vector<pair<long, CCharString> > with the overflow declaration only:
//   FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY), so the call binds the protected STLport spelling the self row 0x0074FCE0 defines.
//   The other local models are as at HEAD.
// Callee body: the genuine GetDef<CThingBaseDef> of engine/CDefinitionManager.h, as the size-mode copy Fable.exe holds (0x0042AF3C); the caller
// needs it visible. The hand-written stand-in body and the local models are gone (header set of the landed 0x008EC870).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCContainer.h"

void CTCContainer::InsertItem(long defIndex, const CCharString& name)
{
    ContainerItems.push_back(std::pair<long, CCharString>(defIndex, name));
    if (!ParentThing->IsGameStatePersisted()) {
        CDefPointer<const CThingBaseDef> def;
        GetDefinitionManager().GetDef(defIndex, &def);
        if (def->GameStatePersisted)
            ParentThing->SetAsGameStatePersisted(true);
    }
}
