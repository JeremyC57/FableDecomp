// CCreatureAction_DragonFireBlastBase::CCreatureAction_DragonFireBlastBase(const CCreatureAction_DragonFireBlastBase&) -- copy constructor: base CCombatActionBase(other), own vtable (0x01293F9C), PShot (CIntelligentPointer) and Line1 (CEnginePrimitiveHandle) copy-constructed inline
// Leaf: ??0CCreatureAction_DragonFireBlastBase@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953D60, length 96 bytes.
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: the landed CIntelligentPointer copy idiom (base ctor, its vtable 0x01238C6C, SetPItem(other.GetPItem())) for PShot at
// +0x114, then CEnginePrimitiveHandle's inline copy: vtable 0x0122F598 and the counted data pointer copied with an
// intrusive add-ref (`test ; mov ; je ; inc [p+4]`). Member names from the engine header (PDB +0x12c/+0x134; retail
// CCombatActionBase is 0x114 bytes). `ret 4`: one argument.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_VT_CCREATUREACTION_DRAGONFIREBLASTBASE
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
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTBASE_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonFireBlastBase.h"
CCreatureAction_DragonFireBlastBase::CCreatureAction_DragonFireBlastBase(const CCreatureAction_DragonFireBlastBase& other)
    : CCombatActionBase(other)
    , PShot(other.PShot)
    , Line1(other.Line1)
{
}
