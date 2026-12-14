// Leaf: ?GetParentScript@CGuardToLeadTheWay@CQ_MinionClifftopChaseScript@NScript@@UBEPAVCScriptBase@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_MINION_LEAD_ALLOC_PASS33
#define FABLE_RETAIL_MINION_LEAD_GUARD_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
#include "engine/CSpawnedFuncBase.h"
#define FABLE_RETAIL_MINION_LEAD_PARENT_PASS33
#include "engine/CQ_MinionClifftopChaseScript.h"

namespace {
// Fidelity: scaffolding, not retail. The original factory at 00DA6560.
typedef NScript::CQ_MinionClifftopChaseScript Parent;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Parent&, CScriptDataBase*, const CScriptThing&);
Factory ReferenceGuard() { return &Parent::CGuardToLeadTheWay::Alloc; }
}
