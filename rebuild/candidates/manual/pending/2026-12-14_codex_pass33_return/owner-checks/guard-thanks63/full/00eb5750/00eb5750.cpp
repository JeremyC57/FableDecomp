// Leaf: ?DoAskingHeroToTalkToAssassin@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Flags: /O2 /Oy /W3
// Inline-budget: the ghost temporary and guard block have distinct teardown
// sites in the registration unit. See README.md for both destructor grades.
#define FABLE_RETAIL_ASSASSIN_GUARD_ASK_PASS33
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISGHOST

#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"

#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
inline CScriptThing::~CScriptThing() {}
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#include "engine/CIsThingAlive.h"


extern CGameScriptInterfaceBase* pDSTGame;               // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }

inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex,time); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
inline bool CTimer::operator==(long time) const { return GetTime()==time; }
// Emit the 00704580 assignment with its full cleanup before the caller depth limit.
template CCountedPointer<CScriptThing>& CCountedPointer<CScriptThing>::operator=(const CCountedPointer<CScriptThing>&);
// Inline-budget: both digging-point assignments call the nested counted-pointer assignment.
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
FABLE_FORCEINLINE CScriptThing& CScriptThing::operator=(const CScriptThing& other)
{
    PImp = other.PImp;
    return *this;
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing() { }

inline void CScriptThing::SetDataString(const CCharString& text)
{
    CScriptThing* imp = PImp.operator->();
    if (imp)
        imp->SetDataString(text);
}
#include "engine/fable_script_distance.h"
#include "engine/fable_script_text.h"


inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
#define FABLE_RETAIL_NECROPOLIS_GHOST_MAIN_PASS33
#define FABLE_RETAIL_ORCHARD_FARMER_MAIN_PASS33
#include "engine/CQ_HobbeToothContestScript.h"
#include "engine/CQ_AwakeningTheOracleScript.h"
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_MAIN_PASS32
#define FABLE_RETAIL_ASSASSIN_GUARD_REGISTRATION_PASS33
#include "engine/C3DVector.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CV_MurderTwistFinalScript.h"


namespace {
// Fidelity: scaffolding, not retail. The original factory at 00cfbce0.
typedef NScript::CQ_AwakeningTheOracleScript Parent;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Parent&, CScriptDataBase*, const CScriptThing&);
Factory ReferenceCNecropolisGhost() { return &Parent::CNecropolisGhost::Alloc; }
}
// Fidelity: scaffolding, not retail. Retain the registered Hobbe Tooth quest factory.
namespace {
typedef NScript::CQ_HobbeToothContestScript Quest;
typedef CScriptBase* (FABLE_FASTCALL *QuestFactory)(CScriptDataBase*, CGameScriptInterfaceBase&);
QuestFactory QuestFactoryAddress()
{
    return &Quest::Alloc;
}
}

// Fidelity: scaffolding, not retail. Keep the registration factory.
namespace {
typedef NScript::CV_MurderTwistFinalScript TwistScript;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *TwistFactory)(TwistScript&, CScriptDataBase*, const CScriptThing&);
TwistFactory ReferenceTwistFactory() { return &TwistScript::CMurderTwistAssassinGuard::Alloc; }
}
