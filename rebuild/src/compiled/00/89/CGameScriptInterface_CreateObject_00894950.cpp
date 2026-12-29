// CGameScriptInterface::CreateObject(const CCharString& defName, const C3DVector& position, float angle, const CCharString& scriptName) const -- create a thing object from the named def at the position, turned by the angle (an Euler-built orientation), player 4, and return its script thing (the null script thing when creation failed)
// Leaf: ?CreateObject@CGameScriptInterface@@UBE?AVCScriptThing@@ABVCCharString@@ABVC3DVector@@M0@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00894950, length 324 bytes (+ int3 padding), `ret 14h` (hidden result + 4).
// The float overload of the landed CreateObject 0x00894820 (same TU): identical apart from the orientation, a
//   CRightHandedSet built by its Euler-angle constructor @ 0x00A229E0 from C3DAngles(angle, 0, 0) (both frame locals).
// Callees: CDefinitionManager::GetDefGlobalIndexFromName @ 0x009AD410, CDefinitionManager::GetDef<CThingObjectDef>
//   @ 0x0042B040, CRightHandedSet::CRightHandedSet(const C3DAngles&) @ 0x00A229E0, CThingObject::Create(long, const
//   C3DVector&, long, const CRightHandedSet*, unsigned long, const CCharString&) @ 0x00703210 (static __fastcall),
//   CThing::GetScriptThing() @ 0x004C7E50 (by value), CScriptThing::operator= @ 0x008AB980, CBaseClass ctor/dtor
//   @ 0x0099A2D0 / 0x0099A2E0, operator delete @ 0x00BFE9BC, the def's slot 1. CScriptThing vtable 0x01238C8C.
// Layout / shape: as the landed 0x00894820 (CDefPointer homed in the dead defName slot, named result local, no NRVO).
#include "fable_compiler.h"
void __cdecl operator delete(void* p);                  // 0x00BFE9BC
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
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#include "engine/CThing.h"
#include "engine/C3DVector.h"
// NF192 (q5209): CRightHandedSet / C3DAngles from the shared headers (FABLE_RETAIL_CRIGHTHANDEDSET_ANGLES: Ego_r.pdb
//   ??0CRightHandedSet@@QAE@ABVC3DAngles@@@Z 0x00A229E0; FABLE_RETAIL_C3DANGLES_CTOR: the inline ??0C3DAngles@@QAE@MMM@Z, as the landed
//   0x006A5D90); was a row-local CRightHandedSet whose (const C3DVector&) ctor bound ??0CRightHandedSet@@QAE@ABVC3DVector@@@Z.
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_ANGLES
#define FABLE_RETAIL_CRIGHTHANDEDSET_RIGHT_COMPONENTS   // GetRight (unused here) in its component form: this TU has C3DVector.h (via CThing.h) without operator^
#define FABLE_RETAIL_C3DANGLES_CTOR
#include "engine/C3DAngles.h"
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

CScriptThing CGameScriptInterface::CreateObject(const CCharString& defName, const C3DVector& position, float angle,
                                                const CCharString& scriptName) const
{
    long index = DefinitionManager->GetDefGlobalIndexFromName(defName);
    CDefPointer<const CThingObjectDef> def;
    DefinitionManager->GetDef(index, &def);
    CRightHandedSet orientation(C3DAngles(angle, 0.0f, 0.0f));
    CThingObject* object = CThingObject::Create(index, position, 4, &orientation, 0, scriptName);
    CScriptThing result;
    if (object)
        result = object->GetScriptThing();
    return result;
}
