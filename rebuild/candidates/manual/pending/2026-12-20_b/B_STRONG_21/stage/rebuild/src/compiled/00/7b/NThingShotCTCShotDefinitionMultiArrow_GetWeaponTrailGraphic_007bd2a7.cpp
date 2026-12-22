// NThingShot::CTCShotDefinitionMultiArrow::GetWeaponTrailGraphic() -- loads the shot's multi-arrow sub-def into a local def pointer and returns its weapon-trail graphic id
// Leaf: ?GetWeaponTrailGraphic@CTCShotDefinitionMultiArrow@NThingShot@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007BD2A7, length 42 bytes. Vtable 0x0126DF34
// (NThingShot::CTCShotDefinitionMultiArrow) slot 32, referenced from 0x0126DFB4; Ego_r.pdb names the virtual
// `?GetWeaponTrailGraphic@CTCShotDefinitionMultiArrow@NThingShot@@UBEJXZ` (const, returns long). The catalog label
// "CTCTavernGame::GetBanter" is propagated over this body and rejected.
// Callee: CDefClassBase::GetSubDef<T>(CDefPointer<const T>*) @ 0x007BE7EA (bool, result unused; manifest names a
// byte-identical instantiation "GetSubDef<CAbilityDef>"), called on the def object held at +0x38; the sub-def's virtual
// slot 1 destroys it when the last reference goes.
// Layout: the def object pointer at +0x38 (CTCShotDefinition), the graphic id at +0x3c of the sub-def (descriptive).
// Shape: a frame-pointer size TU (`push ebp ; mov ebp,esp`, `and dword ptr [ebp-4],0`, `leave`): `optimize("y",off)` +
// `("s",on)`. The local def pointer's release reads the count through the object with no null test (the def is known
// valid after the read of +0x3c): the destructor is an unconditional release through a LOCAL copy of the pointer (the
// member form re-reads the slot for the compare: `dec [eax+4] ; mov ecx,[ebp-4] ; cmp [ecx+4],0`).
// B_STRONG_21 (2026-12-22): the row-local models are replaced by the shared headers; 0x007BE7EA is called under the home row's own name. The class is NThingShot::CTCShotDefinitionMultiArrow and the function is virtual.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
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
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_MULTIARROW_GRAPHICS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SHOTACCESSORS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingMultiArrowShotDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"

long NThingShot::CTCShotDefinitionMultiArrow::GetWeaponTrailGraphic() const
{
    CDefPointer<const CThingMultiArrowShotDef> def;
    GetShotDef().GetSubDef(&def);
    return def->MultiArrowWeaponTrail;
}
