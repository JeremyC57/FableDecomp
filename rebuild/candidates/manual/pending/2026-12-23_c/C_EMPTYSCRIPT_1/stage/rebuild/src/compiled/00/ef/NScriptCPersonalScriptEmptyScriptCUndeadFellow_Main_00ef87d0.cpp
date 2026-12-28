// NScript::CPersonalScript_EmptyScript::CUndeadFellow::Main() -- the empty personal script's "UndeadFellow": run while Me, Marker4 and Marker5 are alive, start the parent script's ChangeAlpha on Me, take Me under scripted control (priority 4) and walk between the two markers until the thread ends
// Leaf: ?Main@CUndeadFellow@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF87D0, 1003 bytes, plain `ret`; entity-script vtable 0x012F64FC slot 1.
// Identity: the landed CUndeadFellow::Alloc 0x00EF47C0 stores that table into the 0x1C-byte object it news; Ego_r.pdb has the name.
// Callees: CCharString 0x0099EBF0 / ~ 0x0099EAE0, operator+ 0x0099F570, CScriptThing copy 0x004ABE90 / ~ 0x004AA840, operator new 0x00BFEA1A,
//   CSpawnedFuncBase 0x00CDD450, CScriptBase::AddSpawnedFunction 0x00CB7E50, CPredicate_And of two 0x00E24760 and of three 0x00EF5BC0,
//   ~CIsThingAlive 0x00E241B0, SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CBaseObject 0x0099A380, the scripted thing's
//   IsValid 0x00CD23B9 / Release 0x00CD2770 / MoveToThing 0x007E7300 / ~ 0x007E74D0; ChangeAlpha 0x00EF8BC0 (its address);
//   CGameScriptInterfaceBase slots 7 NewScriptFrame, 8 StartScriptingEntity, 72 GetThingWithScriptName.
// Data: tables CIsThingAlive 0x012C32F0, CPredicate_And of two 0x012E1B70 and of three 0x012F6628, CSpawnedFunc1 0x012F6888,
//   CScriptGameResourceObjectScriptedThingBase 0x0127094C.
// Unit: this Main, CTraderToEscort::Main 0x00E20600, CAttackingBandit, CBanditWalker, CCinemaMan and CLookAtMe1 are parts of register_scripts.obj (FableWin.pdb). VC7.1 writes the
//   shared predicate functions by who comes first, and each of the classes is needed for their bytes. Thin row of this file: 0x00EF5CB0.
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_ESCORT_SPEECH_PASS33
#define FABLE_RETAIL_STLP_MAP_CLEAR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY

#define FABLE_RETAIL_PREDICATE_AND_PRIVATE_PASS25
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISOPENDOOR   // slot 64 IsOpenDoor in the class (engine/CScriptThing.h): the pick-any copy the home 0x004AB000 emits (rule 3 pilot home 1 of 20)
#define FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTRESOURCE_ORIGINAL_ACCESS
#define FABLE_RETAIL_NSCRIPT

#include "fable_assert.h"
// Header binding correction: NScript expands the conversion and calls GetString at 0x00415D70.
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_GETSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_ESCORT_TRADER_INIT_PASS29
#define FABLE_RETAIL_CQR_ESCORTTRADERSCRIPT_TRADERTOESCORT
#include "fable_string.h"
// Inline-budget: the shared scripted handle releases its counted member inline.
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CCountedPointer.h"
#undef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CTimer.h"
#include "engine/TRetVoid.h"

#include "engine/CScriptDef.h"
#define FABLE_RETAIL_SCRIPT_GETDISTANCEBETWEENTHINGS
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#include "stlport/fable_map.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EScriptEntityMoveType.h"
#include <stdlib.h> // rand, MSVCR71 0x00BFEB16

extern CGameScriptInterfaceBase* pDSTGame;                                               // 0x0143E8F8
#include "engine/fable_script_def_global.h"
#define SCRIPT_DEF_VARIABLE(member) (pGlobalScriptDef->member)
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing):Thing(thing) {}
inline NScript::CIsThingAlive::~CIsThingAlive() {}
namespace NScript {
template<class P1,class P2>
inline CPredicate_And<P1,P2>::CPredicate_And(const P1& first, const P2& second)
    : Predicate1(first), Predicate2(second) { }

template<class P1,class P2>
inline bool CPredicate_And<P1,P2>::operator()() const
{
    return Predicate1() && Predicate2();
}

template<class P1,class P2>
inline CPredicateBase* CPredicate_And<P1,P2>::Clone() const
{
    return new CPredicate_And(Predicate1, Predicate2);
}
}

template<class P1,class P2> inline NScript::CPredicate_And<P1,P2>::~CPredicate_And() {}
template<> inline NScript::CPredicate_And<NScript::CIsThingAlive,NScript::CIsThingAlive>::~CPredicate_And() {}
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
FABLE_FORCEINLINE const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }

FABLE_FORCEINLINE bool CTimer::operator==(long seconds) const { return GetTime() == seconds; }
#include "engine/CLevelScriptBase.h"
#define T IsActiveThreadTerminating()
#define TT                                                                                                   \
    if (T)                                                                                                   \
    return _Fail_Val.Return()
#define NSF Game.NewScriptFrame()
#define TE_RELEASE                                                                                           \
    if (seh_me.IsValid())                                                                                    \
        seh_me.Release();
#define TE_START(PRIORITY)                                                                                   \
    TE_RELEASE                                                                                               \
    while (!Game.StartScriptingEntity(Me, seh_me, PRIORITY)) {                                               \
        NSF;                                                                                                 \
        TT;                                                                                                  \
    }                                                                                                        \
    TT;
// Each suspended task can be interrupted both while waiting and on completion.
// The pause is released before the movie handle at every exit.
#define TE_PAUSED_SAY(stage, text)                                                  \
    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {                           \
        seh_me.Speak(Game.GetHero(), text, GROUP_SELECT_NONE, false, true, false);   \
        while (seh_me.IsPerformingScriptTask()) {                                    \
            NSF;                                                                      \
            if (T) goto stage##Interrupted;                                            \
        }                                                                             \
        if (T) goto stage##Terminated;                                                 \
    }
#define TE_PAUSED_START(stage, priority)                                             \
    TE_RELEASE                                                                       \
    while (!Game.StartScriptingEntity(Me, seh_me, priority)) {                       \
        NSF;                                                                          \
        if (T) goto stage##Interrupted;                                                \
    }                                                                                 \
    if (T) goto stage##Terminated;
#define TE_CANCEL_TASK(stage)                                                        \
    stage##Interrupted: return;                                                       \
    stage##Terminated: return;
#define TE_CONV                                                                                              \
    long HLStyleConversationIndex = Game.AddNewConversation(Me, false, false);                               \
    Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
#define TE_ADD(TEXT) Game.AddLineToConversation(HLStyleConversationIndex, TEXT, false, Me, Game.GetHero());
#define TE_LINE(TEXT) {TE_CONV TE_ADD(TEXT)}
// Both procedure records mark this member inline in register_scripts.obj.
// Inferred: FableWin module 23 inline flag on Main, ctor, Alloc and GetParentScript.
#define FABLE_RETAIL_ESCORT_TRADER_MAIN_PASS33
#include "engine/fable_script_text.h"
#define FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33
#include "engine/NScript_CQR_EscortTraderScript.h"
#undef T
#undef NSF
#undef TT

#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_BANDITWALKER_FACTORY_PASS31
#define FABLE_RETAIL_BANDITWALKER_MAIN_PASS31
#define FABLE_RETAIL_CINEMA_ORIGINAL_FACTORY_PASS31
#define FABLE_RETAIL_CINEMA_ORIGINAL_BODY_PASS31
#define FABLE_RETAIL_UNDEADFELLOW_ORIGINAL_BODY
#define FABLE_RETAIL_LOOKATME1_ORIGINAL_BODY
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/CEmptyData.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0){}else for
#endif
#include "engine/CPersonalScript_EmptyScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif

// Fidelity: scaffolding, not retail: one helper per class constructs it, so that the compiler writes its table and its Main here; the Alloc of each entity stays in its own row.
namespace {
CScriptBase* CreateEscortTrader(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new NScript::CQR_EscortTraderScript(data, game);
}
CEntityScriptBase* CreateTraderToEscort(NScript::CQR_EscortTraderScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return new NScript::CQR_EscortTraderScript::CTraderToEscort(parent, data, me);
}
CEntityScriptBase* CreateAttackingBandit(NScript::CQR_EscortTraderScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return new NScript::CQR_EscortTraderScript::CAttackingBandit(parent, data, me);
}
CEntityScriptBase* CreateBanditWalker(NScript::CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return new NScript::CPersonalScript_EmptyScript::CBanditWalker(parent, data, me);
}
CEntityScriptBase* CreateCinemaMan(NScript::CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return new NScript::CPersonalScript_EmptyScript::CCinemaMan(parent, data, me);
}
CEntityScriptBase* CreateUndeadFellow(NScript::CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return new NScript::CPersonalScript_EmptyScript::CUndeadFellow(parent, data, me);
}
CEntityScriptBase* CreateLookAtMe1(NScript::CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return new NScript::CPersonalScript_EmptyScript::CLookAtMe1(parent, data, me);
}
}
