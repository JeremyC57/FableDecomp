// NScript::CPersonalScript_alextestScript::CSignpost::Main() -- CSignpost::Main. Native alive predicate VT12C32F0, operators0/4/dtor8.
// Naming wave 35: identity reg 00eed40e "Signpost" in 00eed360; Alloc 00eed5d0; vtable 012f5890 slot 1; PDB ?Main@CSignpost@CPersonalScript_alextestScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was CVtable_012f5890::vfunc_1 (wave3/labels_alloc.tsv); PDB ?Main@CSignpost@CPersonalScript_alextestScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CExitWardensOffice@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own); class CExitWardensOffice renamed CSignpost); same bytes.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00eed6b0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Main@CSignpost@CPersonalScript_alextestScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CalextestData.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/TRetVoid.h"

inline CScriptThing::~CScriptThing() { }   // 0x004AA840
inline NScript::CIsThingAlive::~CIsThingAlive() { }   // 0x00E241B0
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
#define FABLE_RETAIL_SIGNPOST_MAIN_PASS33
#include "engine/CPersonalScript_alextestScript.h"

namespace {
// Fidelity: reference the original inline factory so the compiler emits the class table.
typedef NScript::CPersonalScript_alextestScript Parent;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Parent&, CScriptDataBase*, const CScriptThing&);
Factory ReferenceCSignpost() { return &Parent::CSignpost::Alloc; }
}
