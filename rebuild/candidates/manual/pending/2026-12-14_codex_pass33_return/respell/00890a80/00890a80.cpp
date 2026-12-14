// Leaf: ?EntityUnsetAsOpinionSource@CGameScriptInterface@@UBEXABVCScriptThing@@_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CWorld.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::EntityUnsetAsOpinionSource(const CScriptThing& target, bool popOneDef) const
{
    CThing* thing = target.GetPThing();
    if (thing)
        World->GetOpinionReactionManager().ClearOpinionSource(*thing, popOneDef);
}
