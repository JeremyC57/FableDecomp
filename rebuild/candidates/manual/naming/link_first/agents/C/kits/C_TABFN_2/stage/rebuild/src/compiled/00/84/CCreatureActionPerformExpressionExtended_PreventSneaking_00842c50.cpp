// CCreatureAction_PerformExpressionExtended::PreventSneaking() const -- false for the script expression "Expression_Picklock"
// Leaf: ?PreventSneaking@CCreatureAction_PerformExpressionExtended@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00842C50, 20 bytes, thiscall; slot 55 of the class table 0x012744FC.
// Name: Ego_r.pdb and FableWin.pdb. The row had a class of its own and no result.
// Callee: CDefString::operator!=(const char*) const @ 0x005FA740.
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureAction_PerformExpressionExtended.h"
#include "engine/CExpressionDef.h"

bool CCreatureAction_PerformExpressionExtended::PreventSneaking() const
{
    return PExpressionDef->ScriptName != "Expression_Picklock";
}
