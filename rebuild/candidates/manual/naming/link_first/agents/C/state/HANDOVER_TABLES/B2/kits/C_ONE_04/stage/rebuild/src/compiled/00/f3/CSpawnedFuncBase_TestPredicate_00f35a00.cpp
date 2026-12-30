// Leaf: ?TestPredicate@CSpawnedFuncBase@@QBE_NXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CPredicateBase.h"
#include "engine/CSpawnedFuncBase.h"

bool CSpawnedFuncBase::TestPredicate() const
{
    const NScript::CPredicateBase* predicate = PPredicate.Data;
    if (!predicate)
        return true;
    return (*predicate)();
}
