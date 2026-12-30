// CCreatureActionBase::HasPerformedAction() const
// Leaf: ?HasPerformedAction@CCreatureActionBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006925A0.
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#include "engine/CCreatureActionBase.h"

bool CCreatureActionBase::HasPerformedAction() const
{
    return PerformedAction;
}
