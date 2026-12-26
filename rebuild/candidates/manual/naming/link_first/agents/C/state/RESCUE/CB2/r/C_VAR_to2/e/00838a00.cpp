// CThingGameObject::~CThingGameObject() -- take the object off the thing manager's game-object list, destroy PThingStandingOn, then run ~CThingPhysical
// Leaf: ??1CThingGameObject@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00838A00, 40 bytes, thiscall, tail `jmp` to the base destructor.
// Identity (proven): the body stores vtable 0x01244F7C = .?AVCThingGameObject@@ (RTTI COL base array CThingGameObject -> CThingPhysical
//   -> CThing -> CClass -> CBaseObject -> CBaseClass) and chains to 0x006A5D50, which stores the CThingPhysical vtable 0x01244E84 (so it is
//   ~CThingPhysical); its callers are the ??_G of CThingGameObject (0x005298C0, vtable 0x01244F7C slot 0) and the derived destructors
//   (12 sites). Name: Ego_r.pdb ??1CThingGameObject@@UAE@XZ (landed callers already bind this spelling at 0x00529BA0).
// Callees: CThingManager::RemoveFromGameObjectList(CThingGameObject&) 0x0051DFF0 (an empty `ret 4` in the release build: Ego_r donor
//   order AddToPhysicalList, AddToGameObjectList, AddToRenderList, RemoveFromPhysicalList, RemoveFromGameObjectList, RemoveFromRenderList
//   = retail 0x0051DF60, 0x0051DF70, AddToRenderList 0x0051DF80, 0x0051DFE0 (called only by ~CThingPhysical), 0x0051DFF0 (called only
//   here), RemoveFromRenderList 0x0051E000), CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (PThingStandingOn +0xC0),
//   CThingPhysical::~CThingPhysical 0x006A5D50. Global: CThing::PCurrentThingManager 0x013B8A1C (private static, read through the
//   protected inline accessor CThing::GetThingManager()).
// Layout: engine/CThingGameObject.h (retail STLport sizes): PThingStandingOn +0xC0, the AddToComboMultiplierOnHit.. bitfield byte +0xC8,
//   sizeof 0xD0; engine/CThingPhysical.h gives sizeof CThingPhysical 0xC0. The class is theirs, with the slots of the class table.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_GETTHINGMANAGER
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_REMOVEFROMGAMEOBJECTLIST
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#include "fable_string.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingManager.h"

namespace {
void DestroyOne(CThingGameObject* thing) { thing->CThingGameObject::~CThingGameObject(); }   // Fidelity: scaffolding, not retail; a second user of the destructor, so that the deleting destructor calls it
}
#pragma auto_inline(off)   // the deleting destructor beside the class table calls the destructor, as the retail one does
CThingGameObject::~CThingGameObject()
{
    GetThingManager().RemoveFromGameObjectList(*this);
}
#pragma auto_inline(on)
