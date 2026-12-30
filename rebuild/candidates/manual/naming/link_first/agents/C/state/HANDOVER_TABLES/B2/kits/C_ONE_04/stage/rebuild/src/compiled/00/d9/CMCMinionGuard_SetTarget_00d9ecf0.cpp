// NScript::CQ_MinionCampScript::CMC_MinionGuard::SetTarget(const CScriptThing& target) -- the guard's best enemy target becomes the thing, which is kept as Target
// Leaf: ?SetTarget@CMC_MinionGuard@CQ_MinionCampScript@NScript@@AAEXABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D9ECF0, length 86 bytes. Name: Ego_r.pdb.
// Callee: the game interface's slot 451 GiveThingBestEnemyTarget; the assignment of the CScriptThing is expanded (operator delete 0x00BFE9BC for the count block).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_MINIONGUARD
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_MinionCampScript.h"

inline CScriptThing::~CScriptThing() { }
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }

void NScript::CQ_MinionCampScript::CMC_MinionGuard::SetTarget(const CScriptThing& target)
{
    Game->GiveThingBestEnemyTarget(Me, target);
    Target = target;
}
