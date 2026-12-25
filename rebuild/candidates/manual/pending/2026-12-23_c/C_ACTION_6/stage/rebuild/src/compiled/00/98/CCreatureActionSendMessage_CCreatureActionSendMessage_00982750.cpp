// CCreatureAction_SendMessage::CCreatureAction_SendMessage(const CCreatureAction_SendMessage&) -- copy constructor: base CCreatureActionBase(other), own vtable, the counted message def (add-ref), Position, PReceiver and Extra
// Leaf: ??0CCreatureAction_SendMessage@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00982750, length 134 bytes.
// Callees: CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) @ 0x0062EBC0, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (the inline
// CIntelligentPointer copy constructor of the landed 0x0084C070 shape, this instantiation's vtable 0x0123E7D8). Own vtable 0x0129947C.
// Shape: the memberwise copy in declaration order: the def pointer's inline copy constructor (null test scheduled around the store,
// then the inline AddRef `inc dword ptr [eax+4]` on the def's reference count), the three Position words through eax/ecx/edx with no base
// register (separate scalar members: a C3DVector member is copied through `lea` base pointers),
// the intelligent pointer (its address in ebx), the Extra word. `ret 4`.
// Retail CCreatureActionBase is 0xa8 bytes, see PerformAction 0x008491E0.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CMessageEventDef.h"
#include "engine/CCreatureAction_SendMessage.h"
CCreatureAction_SendMessage::CCreatureAction_SendMessage(const CCreatureAction_SendMessage& other)
    : CCreatureActionBase(other)
    , PDef(other.PDef)
    , Pos(other.Pos)
    , PTarget(other.PTarget)
    , ExtraData(other.ExtraData)
{
}

namespace {
void ReferenceDestructor(CCreatureAction_SendMessage& action) { action.CCreatureAction_SendMessage::~CCreatureAction_SendMessage(); }   // Fidelity: scaffolding, not retail; unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
