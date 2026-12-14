// Leaf: ?Alloc@CArenaEnemy@CQ_ArenaScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: the ArenaEnemy scope calls 00ef7ab0 at +34. Its
// creature-name comparison expands CCharString equality at +be.
// The AffairWoman resource constructor expands at +5d.
// FableWin module 23 has the inline flag for the factory, constructor and Main.
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE
#include <string.h>
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGCONSCIOUS_ORIGINAL_ACCESS
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_BARRELMAN_THERESA
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES3
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EScriptEntityMoveType.h"
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#include "engine/fable_script_distance.h"
#undef FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#include "engine/fable_script_animation_defaults.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR

#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CCountedPointer.h"
#undef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/C3DVector.h"

#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CScriptThing.h"
inline CScriptThing::~CScriptThing() { }
#include "engine/CIsThingConscious.h"
#include "engine/TRetVoid.h"

inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }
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
#define FABLE_RETAIL_NOVI_AFFAIR_WOMAN_MAIN_PASS33
#include "engine/CQ_NewOakValeIntroScript.h"

namespace {
// Fidelity: scaffolding, not retail. The original factory at 00db1db0.
typedef NScript::CQ_NewOakValeIntroScript Parent;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Parent&, CScriptDataBase*, const CScriptThing&);
Factory ReferenceCNOVI_AffairWoman() { return &Parent::CNOVI_AffairWoman::Alloc; }
}
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CArenaRoundDef.h"
#include "engine/CArenaWaveDef.h"
#include "engine/CRGBColour.h"
#include "engine/CTimer.h"
extern CGameScriptInterfaceBase* pDSTGame;
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
inline CTimer& CTimer::operator=(long ticks) { pDSTGame->SetTimer(TimerIndex,ticks); return *this; }
#define FABLE_RETAIL_ARENA_ENEMY_MAIN_PASS33
#include "engine/CQ_ArenaScript.h"

// Fidelity: scaffolding, not retail. ArenaEnemy registration.
namespace {
typedef NScript::CQ_ArenaScript Arena;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *ArenaFactory)(Arena&, CScriptDataBase*, const CScriptThing&);
ArenaFactory ReferenceArenaEnemy() { return &Arena::CArenaEnemy::Alloc; }
}
