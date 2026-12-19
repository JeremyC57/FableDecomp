// NScript::CQR_EscortTraderScript::CQR_EscortTraderScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script constructor: script base, owner/interface pair, vtable 0x012E12E0, empty bonus-object string, four registered timers, fifteen empty speech strings, two arrays of three empty route vectors and two empty region strings
// Leaf: ??0CQR_EscortTraderScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Inline-budget: depth(0) keeps MovieBase calls on later starts and cold exits after the release at +2ab2.
// Flags: /O2 /Oy /W3
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Naming wave 18: landed with the (void*, CGameScriptInterface*) parameter pair (unnested; the members m_pGame / m_pOwner); respelled on the PDB constructor
//   (CScriptDataBase*, CGameScriptInterfaceBase&) -- name-only (one pushed pointer each, Game = Ego_r CLevelScriptBase<T>::Game).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E1DB00, length 291 bytes, `ret 8`.
// Callees: CScriptBase::CScriptBase @ 0x00CB8110, CCharString::CCharString() @ 0x0099E4B0 (BonusObject, the two
// counted array loops of 10 and 5, the two region strings), CGameScriptInterface::RegisterTimer (slot 87, +0x15c)
// through the interface global @ 0x0143E8F8 (four CTimer members).
// Layout: Ego_r.pdb CQR_EscortTraderScript - 0x14, retail STLport vectors 12 bytes: BonusObject +0x74, the four timers
// +0x78..+0x84, RandomSpeechFollow[10] +0x88, RandomSpeechWait[5] +0xb0, TradeRoute +0xc4, RouteDynamic[3] +0xc8,
// RouteStatic[3] +0xec, PreviousLoadedRegion +0x110, CurrentLoadedRegion +0x114, RegionChangeDetected +0x118,
// QuestStage +0x11c.
// Shape: the in-class PDB constructor of engine/NScript_CQR_EscortTraderScript.h (FABLE_RETAIL_ESCORT_SPEECH_PASS33), the landed CQ_ArenaScript ctor model (0x00CFA660) -- (pass33 respell, 2026-12-19)
// in its inline ctor, the STLport _Vector_base/_STLP_alloc_proxy vector (the two vector arrays unroll inline).
// Registration unit (pass33 respell, 2026-12-19): the shared class model engine/NScript_CQR_EscortTraderScript.h with Codex pass 33 escort-nav63 opt-ins defines this member in the class (FableWin register_scripts.obj module 23 marks the escort factories, constructors, getters, callbacks and Mains inline), so this row emits the selected pick-any copy instead of a NODUPLICATES out-of-line definition; the same text as row 0x00E20600, with its leaf. 
//   Inferred: separate termination exits for script checks. The original macro form is unknown.  Source: Codex pass 33 owner-checks/escort-nav63/work/standard/00e20600.cpp.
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

namespace {
// Fidelity: scaffolding, not retail. Retain the actual entity factory.
typedef NScript::CQR_EscortTraderScript Parent;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Parent&, CScriptDataBase*, const CScriptThing&);
typedef CScriptBase* (FABLE_FASTCALL *ParentFactory)(CScriptDataBase*,CGameScriptInterfaceBase&);
ParentFactory ReferenceEscort() { return &Parent::Alloc; }
Factory ReferenceTrader() {return &Parent::CTraderToEscort::Alloc;}
Factory ReferenceBandit() { return &Parent::CAttackingBandit::Alloc; }
}
#undef TE_RELEASE
#undef TE_START
#undef TE_PAUSED_SAY
#undef TE_PAUSED_START
#undef TE_CANCEL_TASK
#undef TE_CONV
#undef TE_ADD
#undef TE_LINE
#undef SCRIPT_DEF_VARIABLE

