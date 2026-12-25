// CCreatureAction_PerformExpressionExtended::CCreatureAction_PerformExpressionExtended(const CCreatureAction_PerformExpressionExtended&) -- copy constructor: base copy, add-ref'd expression def, the target pointer, then the expression settings
// Leaf: ??0CCreatureAction_PerformExpressionExtended@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084BE30, length 146 bytes (+ int3 padding). Vtable 0x012744FC.
// Callees: CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) @ 0x0062EBC0, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: `ret 4`; explicit memberwise copy in declaration order. PExpressionDef is a CDefPointer whose inline copy constructor copies
// the pointer and bumps the def's count at +4 (`inc dword ptr [eax+4]`) when non-null; PPerformToThing's inline copy constructor is the
// base ctor, its vtable (0x01238C6C), then SetPItem(other.GetPItem()). Members = PDB names (PDB +0xb4.. sit 0xc high).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCREATUREACTION_PERFORMEXPRESSIONEXTENDED_IMPLICIT_DTOR
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#include "fable_compiler.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_PerformExpressionExtended.h"
#include "engine/CExpressionDef.h"
CCreatureAction_PerformExpressionExtended::CCreatureAction_PerformExpressionExtended(const CCreatureAction_PerformExpressionExtended& other)
    : CCreatureActionBase(other)
    , PExpressionDef(other.PExpressionDef)
    , PPerformToThing(other.PPerformToThing)
    , ExpressionItemDefIndex(other.ExpressionItemDefIndex)
    , EmoteIconAdded(other.EmoteIconAdded)
    , FrameCount(other.FrameCount)
    , ReplacedAction(other.ReplacedAction)
    , SoundEffectID(other.SoundEffectID)
{
}

namespace {
void ReferenceDestructor(CCreatureAction_PerformExpressionExtended& action) { action.CCreatureAction_PerformExpressionExtended::~CCreatureAction_PerformExpressionExtended(); }   // unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
