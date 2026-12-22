// CThingCreatureBase::GetPhonemeAnim(const CCharString& name) const -- the animation that the creature def maps to a phoneme name, or 0
// Leaf: ?GetPhonemeAnim@CThingCreatureBase@@MBEKABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00666850, 74 bytes, slot 71 of the CThingPlayerCreature vtable 0x012457FC.
// Name: Ego_r.pdb and FableWin.pdb ?GetPhonemeAnim@CThingCreatureBase@@MBEKABVCCharString@@@Z.
// Callees: CDefClassBase::GetSubDef on the thing's PBaseDef 0x00485815, the map's _M_find 0x0042B467, the def's release through vtable slot 1.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_VSLOTS2
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP_CCHARSTRING_LONG_CONSTFIND_SIZE_BODY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/EMovementType.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThingCreatureBase.h"

void* FindDef_CDefClassBase_GetSubDef_0();   // stand-in callee of the stand-in body below
// Stand-in body, as before (the real one is out of line in retail, 0x00485815): it writes the out slot only inline, so VC7.1 knows the def
// pointer's address does not escape the call (the landed 0x00848730 idiom). The other landed rows that define this template do so strongly
// too; the shared header's pick-any body would clash with them at link.
#pragma auto_inline(off)
template <> __declspec(noinline) bool CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>* out) const
{
    void* def = FindDef_CDefClassBase_GetSubDef_0();
    if (!def)
        return false;
    *(void**)out = def;
    return true;
}
#pragma auto_inline(on)

unsigned long CThingCreatureBase::GetPhonemeAnim(const CCharString& name) const
{
    CDefPointer<const CCreatureDef> creatureDef;
    PBaseDef->GetSubDef(&creatureDef);
    std::map<CCharString, long>::const_iterator it = creatureDef->PhonemeAnim.find(name);
    return it != creatureDef->PhonemeAnim.end() ? it->second : 0;
}
