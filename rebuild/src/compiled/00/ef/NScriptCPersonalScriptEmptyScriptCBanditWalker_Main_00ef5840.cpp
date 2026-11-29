// 00ef5840 NScript::CPersonalScript_EmptyScript::CBanditWalker::Main
// Leaf: ?Main@CBanditWalker@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Flags: none
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
// Original register_scripts.obj defines Main in the entity class and registers the real Alloc factory.
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTRESOURCE_ORIGINAL_ACCESS
#define FABLE_RETAIL_C3DVECTOR
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#include "engine/CIsThingAlive.h"
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#include "engine/CPredicate_And.h"



#include "engine/CEmptyData.h"
#define FABLE_RETAIL_BANDITWALKER_FACTORY_PASS31
#define FABLE_RETAIL_BANDITWALKER_MAIN_PASS31
#include "engine/CPersonalScript_EmptyScript.h"

// Fidelity: scaffolding, not retail. Retain the real inline script factory for this single-row object.
namespace {
typedef NScript::CPersonalScript_EmptyScript Script;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Allocator)(Script&, CScriptDataBase*, const CScriptThing&);
Allocator GetWalkerAllocator() { return &Script::CBanditWalker::Alloc; }
}