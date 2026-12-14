// Leaf: ?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CPredicateBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptBase.h"
#include "engine/CEntityScriptBase.h"

void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& predicate)
{
    GetParentScript()->SetPredicate(predicate);
}
