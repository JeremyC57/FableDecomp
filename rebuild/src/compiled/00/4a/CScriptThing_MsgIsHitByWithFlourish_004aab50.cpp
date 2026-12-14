// CScriptThing::MsgIsHitByWithFlourish -- forwards to the implementation object through the private PImp (null -> false)
// Leaf: ?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z
// Header port (HP5, 2026-11-29; package 3 self_madeup, the made-up class S): defined on the real class of engine/CScriptThing.h
//   (FABLE_RETAIL_NSCRIPT: vtable 0x01238C8C slot 22, `// 22 0x004AAB50`, the FableWin.pdb / Ego_r.pdb spelling), in the NF320
//   form of the landed 0x004AAF40 (CCountedPointer before the NScript class model). Was ?M@S@@QAEDH@Z (a local P / S model:
//   the pointee at +4, null -> 0, else its own slot-22 virtual). Leaf raw-equal HEAD v new.
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00EF9280, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (12 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00EF9280, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (37 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00EF9280, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (37 lines).
#define FABLE_RETAIL_JOSS_HERO_ENTITY_PASS33
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_JOSS_HIT_MESSAGE_WRAPPERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/Cjoss_test_scriptsData.h"
#include "engine/Cjoss_test_scriptsScript.h"
#define FABLE_RETAIL_CENTITYSCRIPTBINDING_CTOR_DECL_PASS33
#include "engine/CEntityScriptBinding.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"
#include "stlport/fable_containers.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x004AAB50 is that out-of-line copy). Internal to this TU; never called.
#pragma inline_depth(0)
bool ReferenceOwner(const CScriptThing* thing, const CCharString& name) { return thing->CScriptThing::MsgIsHitByWithFlourish(name); }
#pragma inline_depth()
}
