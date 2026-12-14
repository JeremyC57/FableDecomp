// CScriptGameResourceObjectScriptedThingBase::operator=(const CScriptGameResourceObjectScriptedThingBase& other) -- memberwise assignment: the leading part through its out-of-line operator=, then the counted pointer (release the old block, adopt, add-ref)
// Leaf: ??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008abd10, 80 bytes, thiscall, `ret 4`.
// Identity (proven): Ego_r.pdb ??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z (bound in reloc_bindings); RTTI bases CScriptGameResourceObjectBase : CBaseObject : CBaseClass, Ego_r.pdb PImp (CCountedPointer<CScriptGameResourceObjectScriptedThingBase>) at +8; callers CGameScriptInterface::StartScriptingEntity 0x0089B5B0 and the cutscene macro runner 0x00CBFB7D.
// Callees: CBaseObject::operator=(const CBaseObject&) 0x0099A3B0 (Ego_r.pdb IAE), operator delete 0x00BFE9BC (the old count block); CCountedPointer's operator= inline.
// Shape (family L088): the compiler-generated copy assignment, written out (same body) so the translation unit emits it.
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00E19560, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (17 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00E19560, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (49 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00E19560, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (52 lines).
#ifdef _MSC_VER
#pragma optimize("g",on)
#endif
#define FABLE_RETAIL_WHITE_BALVERINE_SPAWN_PASS33
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#include "fable_assert.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_EXPAND_ASSIGN_PASS33
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#include "fable_compiler.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "stlport/fable_containers.h"
#include "fable_string.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/C3DVector.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"
#include "stlport/fable_map.h"
#include "engine/fable_script_animation_defaults.h"   // NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations 0x01375748
#include "engine/CQ_WhiteBalverineWWScript.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x008ABD10 is that out-of-line copy). Internal to this TU; never called.
typedef CScriptGameResourceObjectScriptedThingBase& (CScriptGameResourceObjectScriptedThingBase::*OwnerFn)(const CScriptGameResourceObjectScriptedThingBase&);
OwnerFn ReferenceOwner() { return &CScriptGameResourceObjectScriptedThingBase::operator=; }
}
