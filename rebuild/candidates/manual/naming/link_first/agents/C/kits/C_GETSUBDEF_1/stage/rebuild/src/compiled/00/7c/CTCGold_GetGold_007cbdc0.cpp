// CTCGold::GetGold() const -- the gold amount: the component's own value when set, else the amount in the owner thing def's CGoldDef sub-def
// Leaf: ?GetGold@CTCGold@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007CBDC0, length 166 bytes (+ int3 padding). __fastcall, `ret`.
//         Ego_r.pdb: `?GetGold@CTCGold@@QBEJXZ`.
// Callees: CTCBase::GetDefinitionManager() const @ 0x006869D0, CDefinitionManager::GetDef<T>(long, CDefPointer<const T>*) const
//          @ 0x0042AF3C (the thing's def; T taken as CThingBaseDef, the instantiation shared by 119 callers including CThing),
//          CDefClassBase::GetSubDef<CGoldDef>(CDefPointer<const T>*) const @ 0x006AE320, the defs' virtual slot 1.
// Shape: two CDefPointer locals share the one push-ecx word; on the hit path the gold def's release has no null test (it was just read through) and the
//        amount is returned straight, else the member is re-read. Both lookups are the shared bodies.
// Layout: Ego_r.pdb CTCGold: Gold +0x0C; retail CThing DefGlobalIndex (unsigned short) +0x8C; retail CGoldDef amount +0x28.
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CGOLDDEF
#define FABLE_RETAIL_CGOLDDEF_TYPENAME_INLINE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CGoldDef.h"
#include "engine/CTCGold.h"

long CTCGold::GetGold() const
{
    if (Gold == 0) {
        const CThing& parent = *ParentThing;
        CDefPointer<const CThingBaseDef> thing_def;
        if (GetDefinitionManager().GetDef(parent.GetDefGlobalIndex(), &thing_def)) {
            CDefPointer<const CGoldDef> gold_def;
            if (thing_def->GetSubDef(&gold_def))
                return gold_def->Gold;
        }
    }
    return Gold;
}
