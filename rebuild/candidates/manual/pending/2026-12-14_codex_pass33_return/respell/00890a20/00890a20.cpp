// Flags: /O2 /Oy /W3
// Slot 622, the named-source overload. Slot 11 supplies the live world object.
// Leaf: ?EntitySetAsOpinionSource@CGameScriptInterface@@UBEXABVCScriptThing@@ABVCCharString@@@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTACHOPINIONSOURCE
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CWorld.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::EntitySetAsOpinionSource(const CScriptThing& target, const CCharString& name) const
{
    CThing* thing = target.GetPThing();
    if (thing)
        World->GetOpinionReactionManager().AttachOpinionSource(*thing, name, 0);
}
