// Leaf: ?Main@CDragonGate@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/TRetVoid.h"

inline NScript::CIsThingAlive::~CIsThingAlive() {}

#define FABLE_RETAIL_DRAGON_GATE_MAIN_PASS33
#include "engine/CPersonalScript_GlobalThingsScript.h"

namespace {
// Fidelity: reference the original inline factory so the compiler emits the class table.
typedef NScript::CPersonalScript_GlobalThingsScript Parent;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Parent&, CScriptDataBase*, const CScriptThing&);
Factory ReferenceCDragonGate() { return &Parent::CDragonGate::Alloc; }
}
