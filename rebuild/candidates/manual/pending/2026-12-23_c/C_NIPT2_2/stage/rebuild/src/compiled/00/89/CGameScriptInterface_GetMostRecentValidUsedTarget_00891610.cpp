// CGameScriptInterface::GetMostRecentValidUsedTarget() const -- the script thing of the quest manager's last used target, or an empty one
// Leaf: ?GetMostRecentValidUsedTarget@CGameScriptInterface@@UBE?AVCScriptThing@@XZ
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_SETMOSTRECENTVALIDUSEDTARGET
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() { }
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CQuestManager.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CGameScriptInterface.h"

CScriptThing CGameScriptInterface::GetMostRecentValidUsedTarget() const
{
    CThing* thing = CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().GetMostRecentValidUsedTarget();
    if (thing && !thing->IsDead()) {
        CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().SetMostRecentValidUsedTarget(0);
        return thing->GetScriptThing();
    }
    return CScriptThing();
}
