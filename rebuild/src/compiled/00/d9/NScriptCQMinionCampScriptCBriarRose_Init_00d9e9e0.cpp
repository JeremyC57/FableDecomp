// NScript::CQ_MinionCampScript::CBriarRose::Init() -- Briar Rose at the start of the camp: more health, information over her, not pushable, not targetable; the count of hits comes from the script definitions
// Leaf: ?Init@CBriarRose@CQ_MinionCampScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D9E9E0, length 157 bytes (vtable 0x012D6D0C, slot 2). Name: Ego_r.pdb.
// Callees: the game interface's slots 265 ModifyThingHealth, 360 SetThingHasInformation, 844 SetIsPushableByHero (the CScriptThing by value) and
//   469 EntitySetTargetable; slot 89 SetTimer of pDSTGame 0x0143E8F8. MCNumHitsBetweenForcePushes stands at +0xd38 of the definition 0x0143E90C.
// Shape: the by-value CScriptThing is built in the argument area by the copy constructor that is expanded here; so are the destructor and
//   the assignment, which are defined below the headers.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_MinionCampScript.h"
#include "engine/fable_script_def_global.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8

inline CScriptThing::~CScriptThing() { }
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }

void NScript::CQ_MinionCampScript::CBriarRose::Init()
{
    Game->ModifyThingHealth(Me, 10000.0f, false);
    Game->SetThingHasInformation(Me, true, false, false);
    Game->SetIsPushableByHero(Me, false);
    Game->EntitySetTargetable(Me, false);
    NumHitsBetweenForcePushes = pGlobalScriptDef->MCNumHitsBetweenForcePushes;
    ParentClass.BriarState = BriarRoseState();
    pDSTGame->SetTimer(SpeechTimer.TimerIndex, 0);
}
