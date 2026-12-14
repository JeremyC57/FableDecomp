// Leaf: ?GetParentScript@CEntranceGuard2@CQ_ArenaHoldingScriptScript@NScript@@UBEPAVCScriptBase@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_ARENA_GUARD_MAIN_DECL_PASS33
#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_ENTRANCEGUARD2_INLINE
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_ArenaHoldingScriptScript.h"

CScriptBase* NScript::CQ_ArenaHoldingScriptScript::CEntranceGuard2::GetParentScript() const
{
    return &ParentClass;
}
