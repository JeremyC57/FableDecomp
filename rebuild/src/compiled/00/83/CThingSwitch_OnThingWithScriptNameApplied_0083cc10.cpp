// CThingSwitch::OnThingWithScriptNameApplied(const CCharString& name, const C3DVector& position, CThingCreatureBase& creature) -- a switch of trigger type 6 that is not yet triggered fires when the applied thing's script name is its TriggerableObjectScriptName and the thing is within the trigger radius (2D): queue a CEventTriggered for the creature (component 0x42) and latch Triggered
// Leaf: ?OnThingWithScriptNameApplied@CThingSwitch@@UAEXABVCCharString@@ABVC3DVector@@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083CC10, length 340 bytes (`ret 0Ch`); CThingSwitch vtable 0x012453FC slot 71.
//   Name and signature from Ego_r.pdb (`?OnThingWithScriptNameApplied@CThingSwitch@@UAEXABVCCharString@@ABVC3DVector@@AAVCThingCreatureBase@@@Z`).
// Callees: CThing::GetDefinitionManager @ 0x004C7990, CDefinitionManager::GetDef<CThingSwitchDef>(long, CDefPointer&)
//   @ 0x0083CFA0, the def's virtual slot 1 on the last release,
//   Compare(const char*, const char*) @ 0x00411570 (`__fastcall`, the inlined CCharString equality), CThing::PeekPos()
//   const @ 0x006A4D00, the switch's virtual GetTriggerRadius (slot 62, +0xf8), LowerBound @ 0x0040F020, operator new
//   @ 0x00BFEA1A, NEntityEvents::CEventTriggered(CThing&) @ 0x0083CF20, CTCEntityEvents::AddEvent @ 0x008113C0.
// Layout (retail): interface bitset +0x20, interface map +0x44, def global index +0x8c, Triggered +0xdc,
//   TriggerableObjectScriptName +0xe0 (Ego_r.pdb +0xf4/+0xf8, CThingPhysical 0x18 lower); CThingSwitchDef::TriggerType
//   +0x70 (PDB +0x74). CCharString data block {chars, length}.
// Shape: PeekDefinition() returns the def pointer by value (PDB) and is inlined: the out-slot local is copied into the
//   result (+1) and destroyed (-1), the trigger type is read before the result is released (ebx pushed only around it).
//   GetDef's body is in view (engine/CDefinitionManager.h; the def address does not escape, so VC forwards the pointer and
//   merges the null tests); the release goes through the def's inline Release() (load / dec / store order). The distance is a named
//   float and the test is written `distance < GetTriggerRadius()` (computed and spilled before the virtual call); the
//   squared terms are written dx-first (VC7.1 evaluates the right operand of a float `+` first).
// Model: the shared headers of the classes.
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
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGSWITCHDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGSWITCH_PEEKDEFINITION_EXPANDED
#define FABLE_RETAIL_CTHINGSWITCH_OVERRIDES
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/_quarantine/CThingSwitchDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingGameObject.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventTriggered.h"
#include "engine/CThingSwitch.h"

#include <math.h>
#pragma intrinsic(sqrt, fabs)
void CThingSwitch::OnThingWithScriptNameApplied(const CCharString& name, const C3DVector& pos, CThingCreatureBase& thing)
{
    ESwitchTriggerType trigger_type = PeekDefinition()->TriggerType;
    if (trigger_type == (ESwitchTriggerType)6 && !Triggered && TriggerableObjectScriptName == name) {
        const C3DVector& here = PeekPos();
        float dx = here.X - pos.X;
        float dy = here.Y - pos.Y;
        float distance = (float)fabs(sqrt(dx * dx + dy * dy));
        if (distance < GetTriggerRadius()) {
            CTCEntityEvents* events;
            if (GetTC(&events))
                events->AddEvent(new NEntityEvents::CEventTriggered(thing));
            Triggered = true;
        }
    }
}
