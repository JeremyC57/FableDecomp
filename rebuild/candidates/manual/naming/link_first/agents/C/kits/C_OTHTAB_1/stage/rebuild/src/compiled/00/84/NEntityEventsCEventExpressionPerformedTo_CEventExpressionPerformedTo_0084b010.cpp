// NEntityEvents::CEventExpressionPerformedTo::CEventExpressionPerformedTo(CThingCreatureBase* performed_by, long duration_in_frames, const CDefPointer<const CExpressionDef>& expression_def, long extra_data1, long extra_data2) -- the event starts at world frame 0 and takes the creature, the counted definition and the three numbers
// Leaf: ??0CEventExpressionPerformedTo@NEntityEvents@@QAE@PAVCThingCreatureBase@@JABV?$CDefPointer@$$CBVCExpressionDef@@@@JJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084B010, length 87 bytes. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 and SetPItem 0x00A01B90 (on +8). Class table 0x01274240.
// Shape: the inline constructor of CEventBase stores WorldFrame = 0 before the class table, the counted copy is `test ; mov ; je ; inc [eax+4]`,
// the three trailing words are loaded together; `ret 14h`.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_SCRIPTEDTHING_STOP_INLINE_SIZE
#define FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_CTOR_BODY
#define FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETLIFETIME
#include "engine/CBaseObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
namespace {
// The constructor is an inline member of the class; the compiler writes it, the class table and the functions in it where an object is made.
void* MakeOne(CThingCreatureBase* performed_by, const CDefPointer<const CExpressionDef>& expression_def)   // Fidelity: scaffolding, not retail; makes the compiler write the class table and the functions in it
{
    return new NEntityEvents::CEventExpressionPerformedTo(performed_by, 0, expression_def, 0, 0);
}
}
