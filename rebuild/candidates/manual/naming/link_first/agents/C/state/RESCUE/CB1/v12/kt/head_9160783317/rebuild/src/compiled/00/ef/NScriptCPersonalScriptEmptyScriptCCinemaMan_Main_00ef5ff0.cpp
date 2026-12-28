// NScript::CPersonalScript_EmptyScript::CCinemaMan::Main() -- the cinema test man: guard the thread with "Me and the three cinema markers and both look-at targets are alive", take scripted control, then while the thread runs answer an aggressive / non-aggressive hero special ability with a screen message, or, when the hero talks to him, play the father-intro speech lines under a paused movie
// Leaf: ?Main@CCinemaMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Flags: none
// Inline-budget: the original register_scripts.obj emitted the in-class Main through the entity factory.
// The forced resource-base constructor puts the protected CBaseObject constructor at its physical retail call site.
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTRESOURCE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0){}else for
#endif
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"

#include "engine/CEmptyData.h"
#define FABLE_RETAIL_CINEMA_ORIGINAL_BODY_PASS31
#define FABLE_RETAIL_CINEMA_ORIGINAL_FACTORY_PASS31
#include "engine/CPersonalScript_EmptyScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif

// Fidelity: scaffolding, not retail. AUTH30 R2 / nf88 materializes the original inline factory and entity vtable.
namespace {
typedef NScript::CPersonalScript_EmptyScript CinemaScript;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *CinemaAllocator)(CinemaScript&, CScriptDataBase*, const CScriptThing&);
CinemaAllocator GetCinemaManAllocator() { return &CinemaScript::CCinemaMan::Alloc; }
}