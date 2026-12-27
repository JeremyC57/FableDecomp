// Grade: RELOCATION_MATCH (Fable landing 2026-10-19 after the Codex review hold: test exercises a hand-written stand-in, not the candidate)
// Leaf: ??0CCreatureAction_PerformExpression@@QAE@ABV0@@Z
// CCreatureAction_PerformExpression::CCreatureAction_PerformExpression(const CCreatureAction_PerformExpression&) -- member-wise
//   copy: base action copy, the counted expression-def pointer, the intelligent target pointer and the expression scalars
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084BD40, 0xB4 bytes. Callees: CCreatureActionBase::CCreatureActionBase(const
//   CCreatureActionBase&) 0x0062EBC0 (manifest), CBaseIntelligentPointer ctor/GetPItem/SetPItem 0x00A01B10/0x00A01B50/
//   0x00A01B90. Vtable stores: 0x012743DC = CCreatureAction_PerformExpression, 0x01238C6C = CIntelligentPointer.
// Layout: PDB (Ego_r) names/types; the TLC CCreatureActionBase is 0xa8 bytes (PDB 0xb4), so each retail offset is the
//   PDB offset - 0x0c. CDefPointer's pointee keeps its count at +0x04. Class: engine/CCreatureAction_PerformExpression.h.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 70 slots.
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CThingCreatureBase.h"
#include "engine/CExpressionDef.h"
#include "engine/CCreatureAction_PerformExpression.h"
CCreatureAction_PerformExpression::CCreatureAction_PerformExpression(const CCreatureAction_PerformExpression& other)
    : CCreatureActionBase(other)
    , PExpressionDef(other.PExpressionDef)
    , PPerformToThing(other.PPerformToThing)
    , ExpressionItemDefIndex(other.ExpressionItemDefIndex)
    , EmoteIconAdded(other.EmoteIconAdded)
    , ReplacedAction(other.ReplacedAction)
    , Extended(other.Extended)
    , ButtonHeld(other.ButtonHeld)
    , SoundEffectID(other.SoundEffectID)
    , ExtraData1(other.ExtraData1)
    , ExtraData2(other.ExtraData2)
{
}
