// Leaf: ?Main@CHTE_AmbushPoint@CQ_HangingTreeEvilScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
// Inferred: dead conditional temporary -- 00D6BACF [esp+0Ch] is the unused
// initial flag store. Without the conditional the body is 174/187 bytes.
// Ego_d and FableWin show no extra local. Only Return expands away.
// The bytes require a conditional temporary, but determine neither its
// expression nor its placement. The selected exit is an inference.
#define FABLE_RETAIL_AMBUSH_POINT_VIRTUALS_PASS33
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_HANGING_TREE_EVIL_AMBUSH_POINT
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"

#include "engine/CQ_SunnyvaleMasterData.h"
#define FABLE_RETAIL_AMBUSH_WAIT_PASS33
#include "engine/CQ_HangingTreeEvilScript.h"

// Fidelity: scaffolding, not retail. Retain the registered factory.
namespace {
typedef NScript::CQ_HangingTreeEvilScript Quest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Quest&, CScriptDataBase*, const CScriptThing&);
Factory ReferenceAmbushFactory() { return &Quest::CHTE_AmbushPoint::Alloc; }
}
