// NScript::CQR_EscortTraderScript::CTraderToEscort::Alloc(CQR_EscortTraderScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "TraderToEscort" binding: new CTraderToEscort(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CTraderToEscort@CQR_EscortTraderScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Inline-budget: depth(0) keeps MovieBase calls on later starts and cold exits after the release at +2ab2.
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E1E7A0, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CTraderToEscort@CQR_EscortTraderScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQR_EscortTraderScript::Main 0x00E1E110 (slot 2 of the script vtable 0x012E12E0, which the "QR_EscortTrader" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQR_EscortTraderScript> record named "TraderToEscort" (site 0x00E1E22B).
//   Was landed as _global::Create_CVtable_012e151c (named by the entity vtable address); same shape as the family-pass F014 Alloc rows.
// Callees: scalar operator new 0x00BFEA1A (0x2C = sizeof(CTraderToEscort), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), and the count block's deleter
//   0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CTraderToEscort 0x012E151C.
// Layout: Ego_r.pdb CQR_EscortTraderScript::CTraderToEscort (44 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18, lastRandomSpeechFollowIdx1 +0x1C, lastRandomSpeechFollowIdx2 +0x20, lastRandomSpeechWaitIdx1 +0x24, lastRandomSpeechWaitIdx2 +0x28.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
// Shape: the PDB ctor (parent, data, me) inlined: base and ParentClass in the init list, PMasterData assigned in the body;
//   STLport-free counted pointer ctor: Data first, the null test on the argument, the 12-byte {1, deleter, Data} block
//   read back from Data, three exits (block, failed new, null object).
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

