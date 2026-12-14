// Leaf: ?Alloc@CStartGravekeeperCutsceneMarker@CQ_OpeningGraveyardSecretPassageScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Flags: /O2 /Oy /W3
// FableWin register_scripts records the four embedded registrations as inline.
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGCONSCIOUS_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/fable_script_distance.h"
inline CScriptThing::~CScriptThing() { }
#include "engine/CIsThingConscious.h"
#include "engine/TRetVoid.h"

inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }

inline bool NScript::CIsThingConscious::operator()() const
{
    return Thing.IsAlive() && !Thing.IsUnconscious();
}

inline NScript::CPredicateBase* NScript::CIsThingConscious::Clone() const
{
    return new CIsThingConscious(*this);
}
inline NScript::CIsThingConscious::~CIsThingConscious() { }

#include "engine/CQ_SunnyvaleMasterData.h"
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_PREDICATE_AND_PRIVATE_PASS25
#include "engine/CIsThingAlive.h"
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#include "engine/CPredicate_And.h"
namespace NScript {

template<class A, class B>
inline CPredicate_And<A, B>::CPredicate_And(const A& first, const B& second)
    : Predicate1(first), Predicate2(second) {}

template<class A, class B>
inline bool CPredicate_And<A, B>::operator()() const
{
    return Predicate1() && Predicate2();
}

template<class A, class B>
inline CPredicateBase* CPredicate_And<A, B>::Clone() const
{
    return new CPredicate_And(Predicate1, Predicate2);
}
}

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& actor) : Thing(actor) {}

inline bool NScript::CIsThingAlive::operator()() const { return Thing.IsAlive(); }
inline NScript::CPredicateBase* NScript::CIsThingAlive::Clone() const { return new CIsThingAlive(Thing); }
inline NScript::CIsThingAlive::~CIsThingAlive() {}

#define FABLE_RETAIL_DRAGON_GATE_MAIN_PASS33
#include "engine/CPersonalScript_GlobalThingsScript.h"
namespace {
// Fidelity: scaffolding, not retail. Registered CDragonGate factory.
typedef NScript::CPersonalScript_GlobalThingsScript GlobalThings;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *GateFactory)(GlobalThings&, CScriptDataBase*, const CScriptThing&);
GateFactory ReferenceDragonGate() { return &GlobalThings::CDragonGate::Alloc; }
}
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_MAIN_PASS32
#define FABLE_RETAIL_ASSASSIN_GUARD_REGISTRATION_PASS33
#include "engine/CV_MurderTwistFinalScript.h"

// Fidelity: scaffolding, not retail. Keep the registration factory.
namespace {
typedef NScript::CV_MurderTwistFinalScript TwistScript;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *TwistFactory)(TwistScript&, CScriptDataBase*, const CScriptThing&);
TwistFactory ReferenceTwistFactory() { return &TwistScript::CMurderTwistAssassinGuard::Alloc; }
}
#define FABLE_RETAIL_GRAVEKEEPER_MARKER_PASS33
#include "engine/CQ_OpeningGraveyardSecretPassageScript.h"

namespace {
// Fidelity: scaffolding, not retail. The original factory at 00dc7020.
typedef NScript::CQ_OpeningGraveyardSecretPassageScript Parent;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Parent&, CScriptDataBase*, const CScriptThing&);
Factory ReferenceCStartGravekeeperCutsceneMarker() { return &Parent::CStartGravekeeperCutsceneMarker::Alloc; }
}
#define FABLE_RETAIL_OPINION_MAN_PASS33
#include "engine/CPersonalScript_EmptyScript.h"

// Fidelity: scaffolding, not retail. The registered 00ef3660 factory.
namespace {
typedef NScript::CPersonalScript_EmptyScript Personal;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *OpinionFactory)(Personal&, CScriptDataBase*, const CScriptThing&);
OpinionFactory ReferenceOpinionMan() { return &Personal::COpinionMan::Alloc; }
}

