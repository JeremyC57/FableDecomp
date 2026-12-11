#define FABLE_RETAIL_ACTIVE_ENTITY_BASE_CLEANUP_PASS32
// Leaf: ??_G?$CActiveEntityScript@VCQ_TraderConflictEvilScript@NScript@@@@UAEPAXI@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_DTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_SHAREDATA_DECL_ONLY
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_TraderConflictEvilScript.h"
#include "engine/CActiveEntityScript.h"
#include "engine/CEntityScriptBinding.h"

typedef NScript::CQ_TraderConflictEvilScript TraderScript;
template CActiveEntityScript<TraderScript>::CActiveEntityScript(const CScriptThing&, FableNScriptUInt64, TraderScript*, void (TraderScript::*)(CScriptThing), unsigned long);
