// NScript::CPersonalScript_GlobalThingsScript::CDragonGate::Main() -- register an alive-filter over the summoner's handle (+8) with the world map, tell the thing at +4 (virtual slot 7), and unless the summoner is already done start the fade on the thing (virtual slot 447 with the handle and 0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDF430, length 96 bytes.
// Callees: CScriptThing::CScriptThing @ 0x004ABE90 (on the filter's member at +4; the filter's vtable 0x012C32F0 stored first), the registration @ 0x00F35B10 (on `this`,
// the filter by address; the manifest label "CWorldMap::AllocateMapThingUID" is propagated), CScriptThing::~CScriptThing @ 0x004AA840 (the filter's inline destructor stores its vtable first), virtual slot 7 (+0x1c) of the thing, IsDone @ 0x00F35B30
// (on `this`; a bool in al; the label "CCreatureAction_TrollWhackGroundBase::Initialise" is propagated), the thing's virtual slot 447 (+0x6fc). Shape: a 0x10-byte frame for the
// filter (vptr + the 12-byte CScriptThing, built at the frame's top), the handle address kept in edi.
// Naming wave 35: identity reg 00cde6c1 "DragonGate" in 00cde420; Alloc 00cdf360; vtable 012c3340 slot 1; PDB ?Main@CDragonGate@CPersonalScript_GlobalThingsScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); replaces CFadeinSummoner::Init: CFadeinSummoner::Init is at 00d9f660 (its own vtable slot) (wave3/labels_alloc.tsv); PDB ?Main@CDragonGate@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Init@CFadeinSummoner@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); class CFadeinSummoner renamed CDragonGate); same bytes.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00cdf430 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Main@CDragonGate@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ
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
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/TRetVoid.h"

inline NScript::CIsThingAlive::~CIsThingAlive() {}

#define FABLE_RETAIL_DRAGON_GATE_MAIN_PASS33
#include "engine/CPersonalScript_GlobalThingsScript.h"

namespace {
// Fidelity: reference the original inline factory so the compiler emits the class table.
typedef NScript::CPersonalScript_GlobalThingsScript Parent;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Parent&, CScriptDataBase*, const CScriptThing&);
Factory ReferenceCDragonGate() { return &Parent::CDragonGate::Alloc; }
}
