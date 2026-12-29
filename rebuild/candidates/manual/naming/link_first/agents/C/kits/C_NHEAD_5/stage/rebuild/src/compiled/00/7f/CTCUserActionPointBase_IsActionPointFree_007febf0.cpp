
// Leaf: ?IsActionPointFree@CTCUserActionPointBase@@QBE_NXZ
// Naming (R1, 2026-12-24): the self was ?Free@C@@QAE_NXZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_ACTIONPOINTFREE_PASS26
#define FABLE_RETAIL_SINGLE_USER_ACTION_POINTS_CREATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CTCUserActionPointBase.h"
bool CTCUserActionPointBase::IsActionPointFree() const { return !FreeActionPointIndexes.empty(); }
