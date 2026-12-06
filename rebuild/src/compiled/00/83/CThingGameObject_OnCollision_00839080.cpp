// CThingGameObject::OnCollision(ECollideType type, const C3DVector& position, const C3DVector& normal, CThing* other) -- runs the CThing collision handler, forwards the collision to the kind-0x77 component, and removes the kind-0x2a component if present
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- the interface lookup written as the ternary entry pick (`((it == last || type < it->type) ? last : it)->component`, the landed 0x00584157 idiom): the component loads straight into ecx
// Leaf: ?OnCollision@CThingGameObject@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00839080, length 123 bytes (`ret 10h`, + int3 padding).
// Callees: CThing::OnCollision @ 0x004C8DA0, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (inlined GetTC of
// kind 0x77 = bit 23 of CThing+0x2c), the component's virtual slot 28 (+0x70, its OnCollision with the same four arguments),
// CThing::RemoveTC(long) @ 0x004C9840 (kind 0x2a = bit 10 of CThing+0x24; manifest "CBaseObject::OnPropertyChanged" is a
// propagated label).
// Layout: retail CThing component bits +0x20, interface map +0x44 (HEAD local model; now the shared headers, agent BEH17).
// Shape: a qualified base call, then HasTC + GetTC with the component used directly as `this` (the lookup key homed in
// the dead `other` argument slot, the arguments kept in ebx/ebp), then HasTC + RemoveTC.
// Agent BEH17 (2026-12-06), slot-41 unit (port, R522-7): the self is the PDB virtual
//   ?OnCollision@CThingGameObject@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z (Ego_r 0x00814110 / FableWin 0x027F0A50); retail
//   CThingGameObject vftable 0x01244F7C slot 41 = 0x00839080 (RTTI). Classes from the shared headers: engine/CThingGameObject.h
//   (new add-only FABLE_RETAIL_CTHINGGAMEOBJECT_ONCOLLISION override declaration), engine/CThing.h (_ORIGINAL_VTABLE slot 41 =
//   CThing::OnCollision, bound as ?OnCollision@CThing@@UAEXW4ECollideType@@ABVC3DVector@@1PAV1@@Z, the 0x004C8DA0 self in this unit;
//   _GETTC_EXPANDED; RemoveTC 0x004C9840 under _STATEACCESS), NThingShot::CTCShotDefinitionBase (engine/NThingShot_CTCShotDefinitionBase.h
//   _ONHITBYMELEE: slot 28 OnCollision, `call [eax+70h]`) for component TCI_SHOT_DEFINITION 119 (0x77); component TCI_ROTATE 42
//   (0x2A) is removed when present.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONCOLLISION
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/ECollideType.h"
#include "engine/CThing.h"
#include "engine/CThingGameObject.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

void CThingGameObject::OnCollision(ECollideType collide_type, const C3DVector& pos, const C3DVector& normal, CThing* thing)
{
    CThing::OnCollision(collide_type, pos, normal, thing);
    NThingShot::CTCShotDefinitionBase* shot_definition;
    if (GetTC(TCI_SHOT_DEFINITION, &shot_definition))
        shot_definition->OnCollision(collide_type, pos, normal, thing);
    if (HasTC(TCI_ROTATE))
        RemoveTC(TCI_ROTATE);
}
