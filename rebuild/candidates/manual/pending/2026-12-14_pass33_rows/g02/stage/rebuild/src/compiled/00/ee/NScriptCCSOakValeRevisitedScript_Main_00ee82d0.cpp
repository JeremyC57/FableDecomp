// Leaf: ?Main@CCS_OakValeRevisitedScript@NScript@@UAEXXZ
// Flags: /O2 /Oy /W3
// Inferred: dead conditional temporary -- 00EE82D5 [esp+8] is the unused
// initial flag store. Without the conditional the body is 172/181 bytes.
// Ego_d and FableWin show no extra local. Only Return expands away.
// The bytes require a conditional temporary, but determine neither its
// expression nor its placement. The selected exit is an inference.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/TRetVoid.h"

// Editor at +0xe0 calls the script command with story entry 100.
void FABLE_FASTCALL AddLogbookStoryEntry(long);

#define FABLE_RETAIL_OAKBAY_WAIT_PASS33
#include "engine/CCS_OakValeRevisitedScript.h"

// Fidelity: scaffolding, not retail. Refer only to the public Main leaf.
namespace {
void ReferenceOakValeMain(NScript::CCS_OakValeRevisitedScript& script)
{
    script.NScript::CCS_OakValeRevisitedScript::Main();
}
}
