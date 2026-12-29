// CGameScriptInterface::CreateObjectOnEntity(const CCharString& defName, const CScriptThing& entity, const CCharString& scriptName) const -- when the entity is alive, create a thing object from the named def at the entity's position, give its physics component the orientation of the entity's (ResetRHSet) when both have one, and return its script thing (the null script thing otherwise)
// Leaf: ?CreateObjectOnEntity@CGameScriptInterface@@UBE?AVCScriptThing@@ABVCCharString@@ABV2@0@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008946E0, length 315 bytes (+ int3 padding), `ret 10h`.
// Signature from Ego_r.pdb: ?CreateObjectOnEntity@CGameScriptInterface@@UBE?AVCScriptThing@@ABVCCharString@@ABV2@0@Z.
// Callees: the CreateObject 0x00894820 set (GetDefGlobalIndexFromName 0x009AD410, GetDef<CThingObjectDef> 0x0042B040,
//   CThingObject::Create 0x00703210, GetScriptThing 0x004C7E50, CScriptThing::operator= 0x008AB980) plus the out-of-line
//   ~CScriptThing @ 0x004AA840 for the GetScriptThing temporary; the entity's CScriptThing slots 75 IsAlive, 6 GetPosition,
//   11 GetPThing; the physics component at CThing +0x60: CTCPhysicsBase slot 32 ResetRHSet (+0x80) on the new object's, slot 72
//   GetRHSet() const (+0x120) on the entity's (as in CreateCreatureOnEntity 0x00894500).
// Layout: as CreateObject; CThing +0x60 is PhysicsTC (engine/CThing.h).
// Shape: the result local is built first; the def pointer lives in the dead `defName` slot; the inline-once band puts
//   the GetScriptThing temporary's destructor out of line and the result's inline (block end first).
#include "fable_compiler.h"
void __cdecl operator delete(void* p);                  // 0x00BFE9BC
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // 0x00485033, 0x0048550C
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::CScriptThing() {}
inline CScriptThing::~CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingObjectDef.h"
#include "engine/CThingObject.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CGameDefinitionManager.h"

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
// The definition lookup 0x0042B040 with the text and the settings of its own row; a strong definition there, as at HEAD here.
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template<> bool CDefinitionManager::GetDef<CThingObjectDef>(long index, CDefPointer<const CThingObjectDef>* out) const
{
    if (index > 0) {
        CDefPointer<const CDefClassBase> def = GetPDefFromGlobalIndex(index);
        if (def.Get()) {
            out->SetDynamicCast(def);
            return true;
        }
    }
    return false;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

CScriptThing CGameScriptInterface::CreateObjectOnEntity(const CCharString& defName, const CScriptThing& entity,
                                                        const CCharString& scriptName) const
{
    CScriptThing result;
    if (entity.IsAlive()) {
        long index = DefinitionManager->GetDefGlobalIndexFromName(defName);
        CDefPointer<const CThingObjectDef> def;
        DefinitionManager->GetDef(index, &def);
        CThingObject* object = CThingObject::Create(index, entity.GetPos(), 4, 0, 0, scriptName);
        if (object) {
            CTCPhysicsBase* physics = object->GetPhysicsTC();
            if (physics) {
                CTCPhysicsBase* entity_physics = entity.GetPThing()->GetPhysicsTC();
                if (entity_physics)
                    physics->ResetRHSet(entity_physics->GetRHSet());
            }
            result = object->GetScriptThing();
        }
    }
    return result;
}
