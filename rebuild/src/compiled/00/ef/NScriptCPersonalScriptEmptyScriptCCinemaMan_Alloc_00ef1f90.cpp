// NScript::CPersonalScript_EmptyScript::CCinemaMan::Alloc(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "CinemaMan" binding: new CCinemaMan(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CCinemaMan@CPersonalScript_EmptyScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF1F90, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CCinemaMan@CPersonalScript_EmptyScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CPersonalScript_EmptyScript::Main 0x00EF0090 (slot 2 of the script vtable 0x012F5D7C, which the "PersonalScript_Empty" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CPersonalScript_EmptyScript> record named "CinemaMan" (site 0x00EF0981).
//   Was landed as _global::Create_CVtable_012f6188 (named by the entity vtable address); same shape as the family-pass F014 Alloc rows.
// Callees: scalar operator new 0x00BFEA1A (0x1C = sizeof(CCinemaMan), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), and the count block's deleter
//   0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CCinemaMan 0x012F6188.
// Layout: Ego_r.pdb CPersonalScript_EmptyScript::CCinemaMan (28 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
// Shape: the PDB ctor (parent, data, me) inlined: base and ParentClass in the init list, PMasterData assigned in the body;
//   STLport-free counted pointer ctor: Data first, the null test on the argument, the 12-byte {1, deleter, Data} block
//   read back from Data, three exits (block, failed new, null object).
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x00EF1F90; EXTRA_RULES 2026-11-27 R2): Alloc and the ctor are the shared in-class bodies of
//   engine/CPersonalScript_EmptyScript.h (opt-in FABLE_RETAIL_CINEMA_ORIGINAL_FACTORY_PASS31, the body Codex pass 31 row 0x00EF5FF0 includes), so
//   this object emits Alloc as a pick-any COMDAT like every includer, not a strong copy (the local CPersonalScript_EmptyScript model is gone).
//   The opt-in set is the one 0x00EF5FF0 compiles Alloc under, without the Main body (FABLE_RETAIL_CINEMA_ORIGINAL_BODY_PASS31).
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
#define FABLE_RETAIL_CINEMA_ORIGINAL_FACTORY_PASS31
#include "engine/CPersonalScript_EmptyScript.h"

namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf88): takes the address of the header's inline Alloc so this object emits it as a pick-any
//   COMDAT. Internal to this TU (hashed name), never called.
typedef NScript::CPersonalScript_EmptyScript TEmptyScript;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL* TEntityFactory)(TEmptyScript&, CScriptDataBase*, const CScriptThing&);
TEntityFactory ReferenceCinemaFactory() { return &TEmptyScript::CCinemaMan::Alloc; }
}
