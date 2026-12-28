// CTCGold::GetGold() const -- the gold amount: the component's own value when set, else the amount in the owner thing def's CGoldDef sub-def
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007CBDC0, length 166 bytes (+ int3 padding). __fastcall, `ret`.
//         Ego_r.pdb: `?GetGold@CTCGold@@QBEJXZ`.
// Callees: CTCBase::GetDefinitionManager() const @ 0x006869D0, CDefinitionManager::GetDef<T>(long, CDefPointer<const T>*) const
//          @ 0x0042AF3C (the thing's def; T taken as CThingBaseDef, the instantiation shared by 119 callers including CThing),
//          CDefClassBase::GetSubDef<CGoldDef>(CDefPointer<const T>*) const @ 0x006AE320, the defs' virtual slot 1.
// Shape: both definitions are CDefPointer locals of their blocks; the owner thing is read before the first is zeroed. On the hit path the
//        gold def's release has no null test (it was just
//        dereferenced) and the amount is returned straight, else the member is re-read.
// Layout: Ego_r.pdb CTCGold: Gold +0x0C; retail CThing DefGlobalIndex (unsigned short) +0x8C; retail CGoldDef amount +0x28.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // the copy of GetDef<CThingBaseDef> has the size-mode body of its home 0x0042AF3C
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // 0x00485033, 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CGOLDDEF
#define FABLE_RETAIL_CGOLDDEF_TYPENAME_INLINE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGoldDef.h"
#include "engine/CTCGold.h"
#include "engine/CGameDefinitionManager.h"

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
