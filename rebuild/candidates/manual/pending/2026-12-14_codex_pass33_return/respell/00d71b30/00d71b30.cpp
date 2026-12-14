#define FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_MAIN_PASS33
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_FAMILY_PASS33
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33
// Leaf: ?Main@CHTG_Prisoner@CQ_HangingTreeGoodScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
// 00D71B30, 1453 bytes. Original FableWin Main+0x5CB calls CScriptThing::GetName.
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() {}
#include "engine/CBaseObject.h"
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

#include "engine/CIsThingAlive.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) {}
inline NScript::CIsThingAlive::~CIsThingAlive() {}
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_PASS32
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_HangingTreeGoodScript.h"

// Fidelity: scaffolding, not retail. R2 fallback for the split actor constructor.
// The factory-address controls independently match this full Main. Their
// factory differs because Main expands the default actor constructor and
// Alloc calls it. The separate 00D71980 unit retains the native call.
namespace {
typedef NScript::CQ_HangingTreeGoodScript Parent;
Parent::CHTG_Prisoner* Construct(Parent& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return new Parent::CHTG_Prisoner(parent,data,me);
}
}
