// CTCTargetingPlayer::IsTargetedThingInRange(unsigned long targeting_types) const -- true when the targeted thing has one of the targeting types and is in range: for
//   every type but 2 the player's Z targeting is enough; otherwise the distance is compared with the range of the definition and the carried weapon
// Leaf: ?IsTargetedThingInRange@CTCTargetingPlayer@@UBE_NK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008039A0, 371 bytes, `ret 4`; slot 38 of the class table 0x0124280C. Name: Ego_r.pdb and FableWin.pdb.
// Calls: the virtual GetPTargetedThing (slot 33, three times), CVectorMap::LowerBound 0x004365B0, CTCBase::PeekWorld 0x00686A80, CWorld::PeekMyPlayer 0x0049D9D0,
//   CDefClassBase::GetSubDef<CTargetingDef const> 0x007EA960, CTCCarrying::GetThingInPrimarySlot 0x006A1440, GetTargetingRangeForTargetType 0x008028D0, CThing::GetPos 0x004C73D0.
// Shape: the squared distance is added in the order Z, X, Y.
#define FABLE_RETAIL_TARGET_RANGE_COMPONENT_MAP_PASS30
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CTCTARGETINGPLAYER_ISTARGETEDTHINGINRANGE
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#include "fable_string.h"
#include "engine/CDefPointer.h"
class CDefClassBase;
class CTargetingDef;
// Fidelity: scaffolding, not retail. The bodies of engine/CDefPointer.h, compiled for size as their homes 0x00485033, 0x0048550C, 0x004D6954 and 0x004D9947 are;
// the function below still expands them.
#pragma optimize("s", on)
template<> FABLE_FORCEINLINE void CDefPointer<CDefClassBase>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0) object->Delete();
        Object = 0;
    }
}
template<> FABLE_FORCEINLINE CDefPointer<CDefClassBase>::~CDefPointer() { Release(); }
template<> FABLE_FORCEINLINE void CDefPointer<const CTargetingDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0) object->Delete();
        Object = 0;
    }
}
template<> FABLE_FORCEINLINE CDefPointer<const CTargetingDef>::~CDefPointer() { Release(); }
#pragma optimize("", on)
#include "engine/NPlayerTargeting.h"
#include "engine/CTCCarrying.h"
#include "engine/CTargetingDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> inline bool CThing::PeekTC<const CTCCarrying>(const CTCCarrying** out) const   // 0x0059422B, whose text this is
{
    if (UsingComponents.test(TCI_CARRYING)) {
        ETCInterfaceType type = TCI_CARRYING;
        const CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >* map = &Components;
        const CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >::value_type* it = map->LowerBound(type);
        if (it == map->end() || TCI_CARRYING < it->first)
            it = map->end();
        *out = reinterpret_cast<const CTCCarrying*>(it->second);
        return true;
    }
    return false;
}
#pragma optimize("", on)
#include "engine/CTCTargeted.h"
#include "engine/CTCTargetingPlayer.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

bool CTCTargetingPlayer::IsTargetedThingInRange(unsigned long targeting_types) const
{
    if (!GetPTargetedThing())
        return false;
    const CTCTargeted* ptc_targeted;
    GetPTargetedThing()->PeekTC(&ptc_targeted);
    if (!(ptc_targeted->GetTargetingFlags() & targeting_types))
        return false;
    if (targeting_types != 2 && PeekWorld().PeekMyPlayer()->IsZTargeting())
        return true;
    const CTCCarrying* ptc_carrying;
    CDefPointer<const CTargetingDef> ptarg_def(NULL_DEF);
    (*ParentThing).PeekBaseDef().GetSubDef(&ptarg_def);
    (*ParentThing).PeekTC(&ptc_carrying);
    float range = GetTargetingRangeForTargetType(targeting_types, *ptarg_def, (*ParentThing), ptc_carrying->GetThingInPrimarySlot());
    const CThing* owner = ParentThing;
    const C3DVector& target_pos = GetPTargetedThing()->GetPos();
    const C3DVector& owner_pos = owner->GetPos();
    C3DVector offset(owner_pos.X - target_pos.X, owner_pos.Y - target_pos.Y, owner_pos.Z - target_pos.Z);
    bool in_range = offset.Y * offset.Y + offset.X * offset.X + offset.Z * offset.Z <= range * range;
    return in_range;
}
